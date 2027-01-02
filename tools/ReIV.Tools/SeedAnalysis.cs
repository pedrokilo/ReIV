// Analisis por semillas: parte de las funciones ya reconstruidas (hooks.csv, reversed=1) y recorre sus
// llamadas, llamadores, this en miembros y objetos globales para atribuir clases, corroborar candidatas,
// localizar externas con convencion por registro y proponer las siguientes clases. Solo estatico.
// Reutiliza el desensamblado y el seguimiento de this de ClassAnalysis (por reflexion, sin modificarlo).
//
//   csc /platform:x64 /main:ReIV.Tools.SeedAnalysis /r:System.Web.Extensions.dll SeedAnalysis.cs SeedSignals.cs ClassAnalysis.cs Csv.cs Repo.cs
//   SeedAnalysis.exe <raiz ReIV> <GTAIV.exe> <capstone.dll x64>
using System;
using System.Collections;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Text;

namespace ReIV.Tools
{
    public static partial class SeedAnalysis
    {
        const BindingFlags All = BindingFlags.NonPublic | BindingFlags.Public | BindingFlags.Static | BindingFlags.Instance;
        static readonly Type Core = typeof(ClassAnalysis);
        static object F(object o, string n) { return o.GetType().GetField(n, All).GetValue(o); }
        static object S(string n) { return Core.GetField(n, All).GetValue(null); }
        static object Call(string n, params object[] a) { return Core.GetMethod(n, All).Invoke(null, a); }

        sealed class Site { public long Caller, Target; public string Kind; public long Value; } // this | campo | objeto | puntero
        sealed class Func { public long Va; public int Bytes, X87; public bool Ecx; public int Live; public List<long> Direct = new List<long>(); public List<Site> Sites = new List<Site>(); public List<long> Taken = new List<long>(); public HashSet<long> Data = new HashSet<long>(); public SortedSet<int> Offsets; }
        sealed class Asg { public string Owner, Evidence; public int Conf; }

        static readonly Dictionary<long, Func> funcs = new Dictionary<long, Func>();
        static readonly Dictionary<string, List<string>> bases = new Dictionary<string, List<string>>();
        static List<string> Anc(string c) { List<string> l; return bases.TryGetValue(c, out l) ? l : new List<string>(); }
        static bool IsA(string c, string b) { return c == b || Anc(c).Contains(b); }
        static string H(long v) { return "0x" + v.ToString("x8"); }
        static readonly string[] Regs = { "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi" };
        static readonly string[][] Parts = { new[] { "eax", "ax", "al", "ah" }, new[] { "ecx", "cx", "cl", "ch" }, new[] { "edx", "dx", "dl", "dh" }, new[] { "ebx", "bx", "bl", "bh" },
            new[] { "esp", "sp" }, new[] { "ebp", "bp" }, new[] { "esi", "si" }, new[] { "edi", "di" } };
        static int Reg(string s) { for (int i = 0; i < 8; i++) if (Parts[i].Contains(s)) return i; return -1; }
        const long CookieCheck = 0x00d0cdb8; // __security_check_cookie
        const int NonStd = 1 | 4 | 8 | 64 | 128; // eax, edx, ebx, esi, edi
        static string RegNames(int m) { return string.Join("/", Enumerable.Range(0, 8).Where(i => (m & (1 << i)) != 0).Select(i => Regs[i].ToUpperInvariant())); }

        static object Decode(long va) { return Call("Decode", va); }

        static int Mentions(string op)
        {
            int m = 0;
            foreach (var t in op.Split(new[] { ' ', '[', ']', '*', '+', '-', ':' }, StringSplitOptions.RemoveEmptyEntries)) { int r = Reg(t); if (r >= 0) m |= 1 << r; }
            return m;
        }

        // Registros leidos antes de escribirse desde la entrada (convencion real). callee: resultado de la pasada anterior.
        static int LiveIn(long entry, Dictionary<long, int> callee)
        {
            int live = 0, budget = 20000;
            var seen = new Dictionary<long, int>(); var work = new Stack<KeyValuePair<long, int>>();
            work.Push(new KeyValuePair<long, int>(entry, 16 | 32));
            while (work.Count > 0 && budget > 0)
            {
                var item = work.Pop(); long a = item.Key; int w = item.Value;
                while (budget-- > 0)
                {
                    int old;
                    if (seen.TryGetValue(a, out old)) { if ((old & w) == old) break; w &= old; }
                    seen[a] = w;
                    var i = Decode(a); if (i == null) break;
                    string m = (string)F(i, "M"); var ops = (string[])F(i, "Ops"); long t;
                    if (m == "ret" || m == "int3") break;
                    if (m == "call" || (m == "jmp" && ops.Length == 1 && Imm(ops[0], out t) && callee.ContainsKey(t) && t != entry))
                    {
                        if (ops.Length == 1 && Imm(ops[0], out t)) { int c; if (callee.TryGetValue(t, out c)) live |= c & ~w; }
                        else foreach (var o in ops) live |= Mentions(o) & ~w;
                        if (m == "jmp") break;
                        w |= 1 | 2 | 4; a += (int)F(i, "Size"); continue;
                    }
                    // rellenos de alineacion (lea ebx,[ebx] / mov edi,edi): no leen nada
                    if (ops.Length == 2 && ((m == "mov" && ops[0] == ops[1]) || (m == "lea" && (ops[1] == "[" + ops[0] + "]")))) { a += (int)F(i, "Size"); continue; }
                    bool push = m == "push" && ops.Length == 1 && Reg(ops[0]) >= 0;
                    bool zero = (m == "xor" || m == "sub" || m == "sbb") && ops.Length == 2 && ops[0] == ops[1];
                    bool pure = m.StartsWith("mov") || m == "lea" || m == "pop" || m.StartsWith("set") || m.StartsWith("cvt");
                    bool orAll = m == "or" && ops.Length == 2 && (ops[1] == "0xffffffff" || ops[1] == "-1");
                    int reads = 0, writes = 0;
                    for (int k = 0; k < ops.Length; k++)
                    {
                        if (ops[k].Contains("[")) { reads |= Mentions(ops[k]); continue; }
                        int r = Reg(ops[k]); if (r < 0) continue;
                        if (k == 0 && (pure || zero || orAll)) writes |= 1 << r;
                        else if (!zero && !push) { reads |= 1 << r; if (k == 0 && m != "cmp" && m != "test") writes |= 1 << r; }
                    }
                    if (m == "cdq") { reads |= 1; writes |= 4; }
                    if (m == "mul" || m == "div" || m == "idiv" || (m == "imul" && ops.Length == 1)) { reads |= 1; writes |= 1 | 4; }
                    if (m.StartsWith("rep")) reads |= (m.Contains("movs") ? 64 | 128 | 2 : 128 | 2 | 1);
                    live |= reads & ~w; w |= writes;
                    if (m == "jmp") { if (ops.Length == 1 && Imm(ops[0], out t)) { a = t; continue; } break; }
                    if (m[0] == 'j' && Imm(ops[0], out t)) work.Push(new KeyValuePair<long, int>(t, w));
                    a += (int)F(i, "Size");
                }
            }
            return live & ~(16 | 32);
        }

        static bool Imm(string s, out long v)
        {
            if (s.StartsWith("0x")) return long.TryParse(s.Substring(2), System.Globalization.NumberStyles.HexNumber, null, out v);
            return long.TryParse(s, out v);
        }
        static bool AbsMem(string op, out long addr)
        {
            addr = 0; int a = op.IndexOf('['), b = op.IndexOf(']');
            return op.StartsWith("dword") && !op.Contains("fs:") && a >= 0 && b > a && Imm(op.Substring(a + 1, b - a - 1), out addr);
        }

        /// <summary>Reglas de la primera version, conservadas como linea base de la medicion.</summary>
        static Dictionary<long, Asg> OldRules(HashSet<long> hidden, Dictionary<long, Func> funcs, Dictionary<long, Asg> known, Dictionary<long, string> allSeeds,
            Dictionary<long, HashSet<string>> globalVt, Dictionary<long, HashSet<string>> slotOwners, Func<long, bool> usable)
        {
            var asg = known.Where(k => !hidden.Contains(k.Key)).ToDictionary(k => k.Key, k => k.Value);
            var seeds = allSeeds.Where(k => !hidden.Contains(k.Key)).ToDictionary(k => k.Key, k => k.Value);
            var proposals = new Dictionary<long, List<Asg>>();
            Action<long, string, int, string> propose = (f, o, conf, ev) =>
            {
                if (o == null || !bases.ContainsKey(o) || !usable(f) || (slotOwners.ContainsKey(f) && !hidden.Contains(f))) return;
                var sz = funcs[f]; if (sz.Bytes < 1) return;
                List<Asg> l; if (!proposals.TryGetValue(f, out l)) proposals[f] = l = new List<Asg>();
                l.Add(new Asg { Owner = o, Conf = conf, Evidence = ev });
            };
            var allSites = funcs.Values.SelectMany(f => f.Sites).Where(s => funcs.ContainsKey(s.Target)).ToList();
            var callsTo = funcs.Values.SelectMany(f => f.Direct.Distinct()).GroupBy(t => t).ToDictionary(g => g.Key, g => g.Count());

            // 1. llamadas con this desde semillas
            foreach (var g in allSites.Where(s => s.Kind == "this" && seeds.ContainsKey(s.Caller) && bases.ContainsKey(seeds[s.Caller]) && !seeds.ContainsKey(s.Target)).GroupBy(s => s.Target))
            {
                if (!funcs[g.Key].Ecx) continue;
                var callers = g.Select(s => s.Caller).Distinct().ToList();
                var classes = callers.Select(c => seeds[c]).Distinct().ToList();
                var common = new[] { classes[0] }.Concat(Anc(classes[0])).Where(b => classes.All(c => IsA(c, b))).OrderByDescending(b => Anc(b).Count).FirstOrDefault();
                int conf = callers.Count >= 2 && classes.Contains(common) ? 3 : classes.Count == 1 ? 2 : 1;
                propose(g.Key, common, conf, "semilla_this(" + string.Join(" ", callers.Take(3).Select(H)) + ")");
            }
            // 2. miembros: ECX = [this+off] dentro de una misma clase
            Func<long, string> ownerOfCaller = c => seeds.ContainsKey(c) && bases.ContainsKey(seeds[c]) ? seeds[c] : asg.ContainsKey(c) && asg[c].Conf == 3 ? asg[c].Owner : null;
            Action<string, IEnumerable<Site>, Func<Site, string>> cluster = (label, sites, key) =>
            {
                foreach (var g in sites.Where(s => key(s) != null).GroupBy(key))
                {
                    var targets = g.Select(s => s.Target).Distinct().ToList();
                    var anchors = targets.Where(t => asg.ContainsKey(t) && asg[t].Conf == 3).Select(t => asg[t].Owner).Distinct().ToList();
                    HashSet<string> exact = null; Site first = g.First();
                    if (first.Kind == "objeto") globalVt.TryGetValue(first.Value, out exact);
                    string owner = null; int conf = 0;
                    if (exact != null && exact.Count > 0)
                    {
                        owner = exact.FirstOrDefault(c => exact.All(b => IsA(c, b)));
                        conf = 2;
                        if (owner != null && anchors.Any(a => !IsA(owner, a))) owner = null;
                    }
                    else if (anchors.Count > 0)
                    {
                        // sin clase exacta: todas las anclas en una misma linea; se asigna la mas base
                        owner = anchors.FirstOrDefault(b => anchors.All(c => IsA(c, b)));
                        conf = targets.Count(t => asg.ContainsKey(t) && asg[t].Conf == 3) >= 2 ? 2 : 1;
                    }
                    if (owner == null) continue;
                    foreach (var t in targets)
                    {
                        if (asg.ContainsKey(t) && asg[t].Conf == 3) continue;
                        if (!funcs[t].Ecx) continue;
                        bool fromSeed = g.Any(s => s.Target == t && seeds.ContainsKey(s.Caller));
                        propose(t, owner, conf, label + "(" + g.Key + (fromSeed ? " semilla" : "") + ")");
                    }
                }
            };
            cluster("miembro", allSites.Where(s => s.Kind == "campo"), s => ownerOfCaller(s.Caller) == null ? null : ownerOfCaller(s.Caller) + "+0x" + s.Value.ToString("x"));
            cluster("objeto_global", allSites.Where(s => s.Kind == "objeto"), s => H(s.Value));
            cluster("puntero_global", allSites.Where(s => s.Kind == "puntero"), s => "[" + H(s.Value) + "]");
            // 3. llamadores que reenvian su this a un metodo reconstruido
            var kids = new Dictionary<string, int>(); foreach (var c in bases) foreach (var b in c.Value) { int k; kids.TryGetValue(b, out k); kids[b] = k + 1; }
            foreach (var g in allSites.Where(s => s.Kind == "this" && seeds.ContainsKey(s.Target) && bases.ContainsKey(seeds[s.Target]) && !seeds.ContainsKey(s.Caller) && !asg.ContainsKey(s.Caller)).GroupBy(s => s.Caller))
            {
                if (!funcs[g.Key].Ecx) continue;
                var classes = g.Select(s => seeds[s.Target]).Distinct().ToList();
                var derived = classes.FirstOrDefault(c => classes.All(b => IsA(c, b)));
                int k; if (derived == null || (kids.TryGetValue(derived, out k) && k > 3)) continue;
                propose(g.Key, derived, g.Select(s => s.Target).Distinct().Count() >= 2 ? 2 : 1, "llama_semilla(" + string.Join(" ", g.Select(s => H(s.Target)).Distinct().Take(3)) + ")");
            }

            var result = new Dictionary<long, Asg>();
            foreach (var kv in proposals)
            {
                var best = kv.Value.Max(p => p.Conf);
                var owners = kv.Value.Select(p => p.Owner).Distinct().ToList();
                var owner = owners.FirstOrDefault(b => owners.All(c => IsA(c, b)));
                if (owner == null) continue;
                if (kv.Value.Select(p => p.Evidence.Substring(0, p.Evidence.IndexOf('('))).Distinct().Count() >= 2 && best < 3) best++;
                result[kv.Key] = new Asg { Owner = owner, Conf = best };
            }
            return result;
        }

        // ---------------- flujo de datos propio ----------------
        enum K : byte { None, Param, Field, Global, Deref, New, Local }
        struct V : IEquatable<V>
        {
            public K Kind; public long Id; public int Off;
            public V(K k, long id, int off = 0) { Kind = k; Id = id; Off = off; }
            public bool Equals(V o) { return Kind == o.Kind && Id == o.Id && Off == o.Off; }
        }
        sealed class St
        {
            public V[] R = new V[8]; public Dictionary<int, V> S = new Dictionary<int, V>(); public int Sp, Pending;
            public St Clone() { return new St { R = (V[])R.Clone(), S = new Dictionary<int, V>(S), Sp = Sp, Pending = Pending }; }
            public bool Meet(St o)
            {
                bool ch = false;
                for (int i = 0; i < 8; i++) if (R[i].Kind != K.None && !R[i].Equals(o.R[i])) { R[i] = new V(); ch = true; }
                foreach (var k in S.Keys.ToList()) { V v; if (!o.S.TryGetValue(k, out v) || !v.Equals(S[k])) { S.Remove(k); ch = true; } }
                return ch;
            }
        }
        sealed class CallSite { public long Target; public V[] R; }
        sealed class Write { public V Base; public int Disp; public string Vt; public V Value; } // Vt != null: escritura de vtable
        sealed class Body
        {
            public Dictionary<long, CallSite> Calls = new Dictionary<long, CallSite>(); public Dictionary<long, Write> Writes = new Dictionary<long, Write>();
            public int[] MaxOff = new int[8];
        }
        sealed class Found { public string Owner, Key, Evidence; public int Conf; }
        sealed class Result { public Dictionary<long, Found> Found = new Dictionary<long, Found>(); public int Rounds; }

        sealed class Flow
        {
            internal readonly Dictionary<long, Body> bodies = new Dictionary<long, Body>();
            readonly Dictionary<long, Func> funcs; readonly Dictionary<long, string> vt;
            readonly long textStart, textEnd;
            // funcion -> (registro, clase) si escribe una vtable primaria en [registro de entrada+0]
            readonly Dictionary<long, Tuple<int, string>> ctors = new Dictionary<long, Tuple<int, string>>();

            public Flow(Dictionary<long, string> vt, Dictionary<long, Func> funcs, List<long> starters, Dictionary<string, List<string>> bases, long textStart, long textEnd)
            {
                this.vt = vt; this.funcs = funcs; this.textStart = textStart; this.textEnd = textEnd;
                int n = 0;
                foreach (var va in starters) { bodies[va] = Walk(va); if (++n % 10000 == 0) Console.WriteLine("flujo " + n); }
                foreach (var b in bodies)
                    foreach (var g in b.Value.Writes.Values.Where(w => w.Vt != null && w.Base.Kind == K.Param && w.Base.Id < 8 && w.Base.Off + w.Disp == 0).GroupBy(w => (int)w.Base.Id))
                    {
                        var classes = g.Select(w => w.Vt).Distinct().ToList();
                        var d = classes.FirstOrDefault(x => classes.All(y => IsA(x, y)));
                        if (d != null && (!ctors.ContainsKey(b.Key) || g.Key == 1)) ctors[b.Key] = Tuple.Create(g.Key, d);
                    }
            }

            Body Walk(long entry)
            {
                var body = new Body(); var states = new Dictionary<long, St>(); var work = new Queue<long>();
                var first = new St(); for (int i = 0; i < 8; i++) if (i != 4) first.R[i] = new V(K.Param, i);
                first.R[4] = new V(K.Local, 0);
                for (int i = 0; i < 8; i++) first.S[4 + 4 * i] = new V(K.Param, 8 + i);
                states[entry] = first; work.Enqueue(entry);
                int budget = 40000;
                while (work.Count > 0 && budget > 0)
                {
                    long a = work.Dequeue(); var st = states[a].Clone();
                    while (budget-- > 0)
                    {
                        var i = Decode(a); if (i == null) break;
                        var next = new List<long>();
                        bool stop = Step(body, entry, a, (string)F(i, "M"), (string[])F(i, "Ops"), st, next);
                        foreach (var t in next) Go(states, work, t, st);
                        if (stop) break;
                        a += (int)F(i, "Size");
                        if (states.ContainsKey(a)) { Go(states, work, a, st); break; }
                    }
                }
                return body;
            }
            static void Go(Dictionary<long, St> states, Queue<long> work, long t, St st)
            {
                St old;
                if (!states.TryGetValue(t, out old)) { states[t] = st.Clone(); work.Enqueue(t); }
                else if (old.Meet(st)) work.Enqueue(t);
            }

            // direccion de un operando de memoria: base simbolica + desplazamiento
            bool Address(string op, St st, Body body, out V b, out int disp)
            {
                b = new V(); disp = 0; int l = op.IndexOf('['), r = op.IndexOf(']');
                if (l < 0 || r < l || op.Contains("fs:") || op.Contains("gs:")) return false;
                int sign = 1, reg = -1; bool index = false; long v;
                foreach (var part in op.Substring(l + 1, r - l - 1).Split(' '))
                {
                    if (part == "+") sign = 1;
                    else if (part == "-") sign = -1;
                    else if (part.Contains("*")) index = true;
                    else if (Reg(part) >= 0) { if (reg < 0) reg = Reg(part); else index = true; }
                    else if (Imm(part, out v)) disp += sign * (int)v;
                }
                if (reg < 0) { if (index) return false; long g = (uint)disp; disp = 0; b = new V(K.Global, g); return true; }
                b = st.R[reg];
                if (index) { b = new V(); return false; }
                if (b.Kind == K.Param && b.Id < 8) { int o = b.Off + disp; if (o > body.MaxOff[b.Id] && o < 0x100000) body.MaxOff[b.Id] = o; }
                return b.Kind != K.None;
            }
            V ValueOf(string op, St st, Body body)
            {
                int r = Reg(op); if (r >= 0 && op.Length == 3) return st.R[r];
                long t;
                if (Imm(op, out t)) return t >= textEnd && !vt.ContainsKey(t) && t < 0x7FFFFFFF ? new V(K.Global, t) : new V();
                V b; int d;
                if (!op.StartsWith("dword") || !Address(op, st, body, out b, out d)) return new V();
                if (b.Kind == K.Local) { V v; st.S.TryGetValue((int)b.Id + d, out v); return v; }
                if (b.Kind == K.Global) return new V(K.Deref, b.Id + d);
                if (b.Kind == K.Param && b.Id < 8 && b.Off + d > 0) return new V(K.Field, b.Id, b.Off + d);
                return new V();
            }

            bool Step(Body body, long entry, long a, string m, string[] ops, St st, List<long> next)
            {
                long t;
                if (m == "ret" || m == "int3") return true;
                if (m == "call" || m == "jmp")
                {
                    t = 0; bool direct = ops.Length == 1 && Imm(ops[0], out t);
                    if (direct && (m == "call" || (t != entry && funcs.ContainsKey(t))))
                    {
                        Imm(ops[0], out t);
                        var regs = (V[])st.R.Clone(); regs[4] = new V();
                        body.Calls[a] = new CallSite { Target = t, R = regs };
                    }
                    if (m == "jmp")
                    {
                        if (direct) { Imm(ops[0], out t); if (t == entry || !funcs.ContainsKey(t)) next.Add(t); }
                        else
                        {
                            V b; int d; var op = ops[0];
                            int l = op.IndexOf('*');
                            if (l > 0 && op.Contains("+ 0x"))
                            {
                                long table; if (Imm(op.Substring(op.LastIndexOf("+ ") + 2).TrimEnd(']'), out table))
                                    for (int k = 0; k < 512; k++)
                                    {
                                        long e = (long)Core.GetMethod("U32", All).Invoke(null, new object[] { table + k * 4 });
                                        if (e < textStart || e >= textEnd || Math.Abs(e - entry) > 0x8000) break;
                                        next.Add(e);
                                    }
                            }
                        }
                        return true;
                    }
                    int pop = st.Pending * 4;
                    if (direct) { Imm(ops[0], out t); pop = (int)Call("RetOf", t); }
                    if (pop > 0) st.Sp += pop;
                    st.Pending = 0; st.R[4] = new V(K.Local, st.Sp);
                    st.R[0] = new V(K.New, a); st.R[1] = new V(); st.R[2] = new V();
                    return false;
                }
                if (m[0] == 'j' || m.StartsWith("loop")) { if (Imm(ops[0], out t)) next.Add(t); return false; }
                if (m == "push") { var v = ValueOf(ops[0], st, body); st.Sp -= 4; st.S[st.Sp] = v; st.Pending++; st.R[4] = new V(K.Local, st.Sp); return false; }
                if (m == "pop") { V v; st.S.TryGetValue(st.Sp, out v); st.Sp += 4; if (st.Pending > 0) st.Pending--; int r = Reg(ops[0]); if (r >= 0) st.R[r] = v; st.R[4] = new V(K.Local, st.Sp); return false; }
                if (m == "leave") { if (st.R[5].Kind == K.Local) st.Sp = (int)st.R[5].Id; V v; st.S.TryGetValue(st.Sp, out v); st.Sp += 4; st.R[5] = v; st.R[4] = new V(K.Local, st.Sp); return false; }
                if (ops.Length == 0) { if (m == "cdq") st.R[2] = new V(); return false; }
                int dst = Reg(ops[0]);
                if (dst >= 0 && ops[0].Length != 3) { if (m != "cmp" && m != "test") st.R[dst] = new V(); return false; }
                // los accesos a memoria actualizan el desplazamiento maximo visto por registro de entrada
                foreach (var op in ops) if (op.Contains("[") && m != "lea") { V b0; int d0; Address(op, st, body, out b0, out d0); }
                if (m == "cmp" || m == "test") return false;
                if (dst == 4)
                {
                    if ((m == "sub" || m == "add") && Imm(ops[1], out t)) st.Sp += (int)(m == "sub" ? -t : t);
                    else if (m == "mov" && Reg(ops[1]) >= 0 && st.R[Reg(ops[1])].Kind == K.Local) st.Sp = (int)st.R[Reg(ops[1])].Id;
                    else if (m == "and") { st.Sp -= 0x100000; }
                    st.R[4] = new V(K.Local, st.Sp); return false;
                }
                V src = new V();
                if (m == "mov" && ops.Length == 2) src = ValueOf(ops[1], st, body);
                else if (m == "lea" && ops.Length == 2)
                {
                    V b; int d;
                    if (Address(ops[1], st, body, out b, out d))
                        src = b.Kind == K.Local ? new V(K.Local, b.Id + d) : b.Kind == K.Global ? new V(K.Global, b.Id + d) : b.Kind == K.Param || b.Kind == K.New ? new V(b.Kind, b.Id, b.Off + d) : new V();
                }
                else if ((m == "add" || m == "sub") && dst >= 0 && Imm(ops[1], out t) && (st.R[dst].Kind == K.Param || st.R[dst].Kind == K.New))
                { src = st.R[dst]; src.Off += (int)(m == "add" ? t : -t); }
                if (ops[0].Contains("["))
                {
                    V b; int d;
                    if (!Address(ops[0], st, body, out b, out d)) return false;
                    bool dword = ops[0].StartsWith("dword");
                    if (b.Kind == K.Local) { st.S[(int)b.Id + d] = m == "mov" && dword ? src : new V(); }
                    if (m == "mov" && dword)
                    {
                        string c = null; if (Imm(ops[1], out t)) vt.TryGetValue(t, out c);
                        if (c != null || src.Kind == K.New) body.Writes[a] = new Write { Base = b, Disp = d, Vt = c, Value = src };
                    }
                    return false;
                }
                if (m == "xchg" && ops.Length == 2) { int r = Reg(ops[1]); if (dst >= 0 && r >= 0) { var x = st.R[dst]; st.R[dst] = st.R[r]; st.R[r] = x; } return false; }
                if (m == "cpuid" || m == "rdtsc") { st.R[0] = st.R[2] = new V(); return false; }
                if (dst >= 0) st.R[dst] = src;
                return false;
            }

            // ---- propagacion de tipos entre funciones ----
            sealed class Ev { public string Rule, Class; public long From; }

            public Result Run(Dictionary<long, string> anchors, Dictionary<string, long> sizes, Func<long, bool> usable, Dictionary<string, int> level)
            {
                var result = new Result();
                var owner = new Dictionary<long, string>(anchors);
                var thisReg = funcs.Keys.ToDictionary(k => k, k => (funcs[k].Live & 2) != 0 ? 1 : -1);
                foreach (var c in ctors) { thisReg[c.Key] = c.Value.Item1; if (!owner.ContainsKey(c.Key)) owner[c.Key] = c.Value.Item2; }
                for (int round = 1; round <= 8; round++)
                {
                    result.Rounds = round;
                    // tipos de miembros, globales y objetos nuevos a partir de vtables y constructores
                    var field = new Dictionary<string, HashSet<string>>(); var glob = new Dictionary<long, HashSet<string>>(); var ptr = new Dictionary<long, HashSet<string>>();
                    var temp = new Dictionary<string, HashSet<string>>(); // funcion:sitio -> clase del objeto creado
                    Action<long, V, string> typed = (f, v, c) =>
                    {
                        string o;
                        if (v.Kind == K.Global) Add(glob, v.Id, c);
                        else if (v.Kind == K.New && v.Off == 0) Add(temp, f + ":n" + v.Id, c);
                        else if (v.Kind == K.Local) Add(temp, f + ":l" + v.Id, c);
                        else if (v.Kind == K.Param && v.Off > 0 && v.Id == thisReg[f] && owner.TryGetValue(f, out o)) Add(field, o + "+" + v.Off, c);
                    };
                    foreach (var b in bodies)
                    {
                        foreach (var w in b.Value.Writes.Values)
                            if (w.Vt != null) { var at = w.Base; if (at.Kind == K.Global) at.Id += w.Disp; else if (at.Kind == K.Local) at.Id += w.Disp; else at.Off += w.Disp; typed(b.Key, at, w.Vt); }
                        foreach (var c in b.Value.Calls.Values)
                        {
                            Tuple<int, string> k; if (ctors.TryGetValue(c.Target, out k)) typed(b.Key, c.R[k.Item1], k.Item2);
                        }
                    }
                    foreach (var b in bodies)
                        foreach (var w in b.Value.Writes.Values.Where(w => w.Vt == null && w.Value.Off == 0))
                        {
                            HashSet<string> s; if (!temp.TryGetValue(b.Key + ":n" + w.Value.Id, out s)) continue;
                            string o;
                            foreach (var c in s)
                                if (w.Base.Kind == K.Global) Add(ptr, w.Base.Id + w.Disp, c);
                                else if (w.Base.Kind == K.Param && w.Base.Id == thisReg[b.Key] && owner.TryGetValue(b.Key, out o)) Add(field, o + "*" + (w.Base.Off + w.Disp), c);
                        }

                    var evidence = new Dictionary<long, List<Ev>>(); var untyped = new Dictionary<long, int>(); var typedSites = new Dictionary<long, int>();
                    foreach (var b in bodies)
                    {
                        string self; owner.TryGetValue(b.Key, out self);
                        foreach (var c in b.Value.Calls.Values)
                        {
                            Func callee; if (!funcs.TryGetValue(c.Target, out callee)) continue;
                            // receptor: ECX; si no, el primer registro de entrada no estandar que llegue tipado
                            int[] order = (callee.Live & 2) != 0 ? new[] { 1 } : new[] { 6, 7, 0, 3, 2 }.Where(r => (callee.Live & (1 << r)) != 0).ToArray();
                            foreach (var r in order)
                            {
                                var v = c.R[r]; string cls = null, rule = null;
                                if (v.Kind == K.Param && v.Id == thisReg[b.Key] && v.Off == 0) { cls = self; rule = "this"; }
                                else if (v.Kind == K.Param && v.Id == thisReg[b.Key] && v.Off > 0) { cls = Lookup(field, self, "+", v.Off); rule = "miembro_embebido"; }
                                else if (v.Kind == K.Field && v.Id == thisReg[b.Key]) { cls = Lookup(field, self, "*", v.Off); rule = "miembro_puntero"; }
                                else if (v.Kind == K.Global) { cls = One(glob, v.Id); rule = "objeto_global"; }
                                else if (v.Kind == K.Deref) { cls = One(ptr, v.Id); rule = "puntero_global"; }
                                else if (v.Kind == K.New && v.Off == 0) { cls = One(temp, b.Key + ":n" + v.Id); rule = "objeto_nuevo"; }
                                else if (v.Kind == K.Local) { cls = One(temp, b.Key + ":l" + v.Id); rule = "objeto_local"; }
                                if (cls == null) continue;
                                if (r != 1) rule += "_reg";
                                List<Ev> l; if (!evidence.TryGetValue(c.Target, out l)) evidence[c.Target] = l = new List<Ev>();
                                l.Add(new Ev { Rule = rule, Class = cls, From = b.Key });
                                break;
                            }
                            if (c.R[1].Kind == K.None) { int x; untyped.TryGetValue(c.Target, out x); untyped[c.Target] = x + 1; }
                            else { int x; typedSites.TryGetValue(c.Target, out x); typedSites[c.Target] = x + 1; }
                        }
                        // la funcion reenvia su this a metodos de clase conocida
                        if (self == null && thisReg[b.Key] == 1)
                        {
                            var own = b.Value.Calls.Values.Where(c => c.R[1].Kind == K.Param && c.R[1].Id == 1 && c.R[1].Off == 0 && anchors.ContainsKey(c.Target)).Select(c => c.Target).Distinct().ToList();
                            if (own.Count > 0)
                            {
                                var cl = own.Select(x => anchors[x]).Distinct().ToList();
                                var d = cl.FirstOrDefault(x => cl.All(y => IsA(x, y)));
                                if (d != null) { List<Ev> l; if (!evidence.TryGetValue(b.Key, out l)) evidence[b.Key] = l = new List<Ev>(); l.Add(new Ev { Rule = own.Count >= 2 ? "reenvia2" : "reenvia1", Class = d, From = own[0] }); }
                            }
                        }
                    }

                    var found = new Dictionary<long, Found>();
                    foreach (var k in ctors.Where(k => usable(k.Key))) found[k.Key] = new Found { Owner = k.Value.Item2, Key = "constructor" + (k.Value.Item1 == 1 ? "" : "_reg"), Evidence = "escribe vtable en [" + Regs[k.Value.Item1] + "]" };
                    foreach (var kv in evidence)
                    {
                        long f = kv.Key; if (found.ContainsKey(f) || !usable(f)) continue;
                        var classes = kv.Value.Select(e => e.Class).Distinct().ToList();
                        string o = classes.FirstOrDefault(x => classes.All(y => IsA(y, x))); string shape = classes.Count == 1 ? "" : "_linea";
                        if (o == null)
                        {
                            o = new[] { classes[0] }.Concat(Anc(classes[0])).Where(x => classes.All(y => IsA(y, x))).OrderByDescending(x => Anc(x).Count).FirstOrDefault();
                            shape = "_hermanas";
                        }
                        if (o == null) continue;
                        // la funcion no puede acceder mas alla del tamano de la clase
                        var rule = kv.Value.GroupBy(e => e.Rule).OrderByDescending(g => g.Count()).ThenBy(g => g.Key, StringComparer.Ordinal).First().Key;
                        int reg = rule.EndsWith("_reg") ? Enumerable.Range(0, 8).Where(r => r != 1 && (funcs[f].Live & (1 << r)) != 0).DefaultIfEmpty(1).Max() : 1;
                        long size; if (sizes.TryGetValue(o, out size) && bodies[f].MaxOff[reg] >= size) continue;
                        int callers = kv.Value.Select(e => e.From).Distinct().Count(), rules = kv.Value.Select(e => e.Rule).Distinct().Count();
                        int un, ty; untyped.TryGetValue(f, out un); typedSites.TryGetValue(f, out ty);
                        var key = rule + shape + (callers >= 3 ? "_3" : callers == 2 ? "_2" : "_1") + (rules > 1 ? "_mixta" : "") + (un > ty ? "_generica" : "");
                        found[f] = new Found { Owner = o, Key = key, Evidence = string.Join(" ", kv.Value.Select(e => H(e.From)).Distinct().Take(4)) };
                    }
                    int l3 = 0;
                    foreach (var p in found)
                    {
                        int c = 1;
                        if (level != null) { if (!level.TryGetValue(p.Value.Key, out c)) c = 1; }
                        else c = p.Value.Key.Contains("generica") || p.Value.Key.Contains("hermanas") ? 1 : 2;
                        p.Value.Conf = c;
                        string had;
                        if (c >= 2 && !owner.ContainsKey(p.Key)) { owner[p.Key] = p.Value.Owner; l3++; }
                    }
                    // se conserva la primera atribucion de cada funcion: no cambia entre rondas
                    foreach (var p in found) if (!result.Found.ContainsKey(p.Key) || result.Found[p.Key].Conf < p.Value.Conf) result.Found[p.Key] = p.Value;
                    if (l3 == 0) break;
                }
                return result;
            }
            static void Add<T>(Dictionary<T, HashSet<string>> d, T k, string c) { HashSet<string> s; if (!d.TryGetValue(k, out s)) d[k] = s = new HashSet<string>(); s.Add(c); }
            // la clase mas derivada si todas estan en una linea; si no, ninguna
            static string One<T>(Dictionary<T, HashSet<string>> d, T k)
            {
                HashSet<string> s; return d.TryGetValue(k, out s) ? s.FirstOrDefault(x => s.All(y => IsA(x, y))) : null;
            }
            static string Lookup(Dictionary<string, HashSet<string>> d, string cls, string sep, int off)
            {
                if (cls == null) return null;
                foreach (var c in new[] { cls }.Concat(Anc(cls))) { var r = One(d, c + sep + off); if (r != null) return r; }
                return null;
            }
        }

        public static int Main(string[] args)
        {
            if (args.Length < 3) { Console.Error.WriteLine("uso: SeedAnalysis <raiz ReIV> <GTAIV.exe> <capstone.dll x64>"); return 2; }
            string root = args[0], map = Path.Combine(root, "docs", "MemoryMap");
            var lib = Core.GetMethod("LoadLibrary", All); if ((IntPtr)lib.Invoke(null, new object[] { args[2] }) == IntPtr.Zero) throw new InvalidOperationException("capstone");
            Call("LoadImage", args[1]); // comprueba el SHA-256
            var open = new object[] { 3, 1 << 2, IntPtr.Zero }; Core.GetMethod("cs_open", All).Invoke(null, open);
            Core.GetField("cs", All).SetValue(null, open[2]);
            Core.GetField("codeBuffer", All).SetValue(null, Marshal.AllocHGlobal(16));
            long textStart = (long)S("textStart"), textEnd = (long)S("textEnd");

            // ---- datos previos ----
            foreach (var r in Csv.Read(Path.Combine(map, "classes.csv"))) bases[r.Get("name")] = r.Get("bases").Split(new[] { ';' }, StringSplitOptions.RemoveEmptyEntries).ToList();
            var vtOwner = new Dictionary<long, string>(); var vtSet = (HashSet<long>)S("vtableVas");
            foreach (var r in Csv.Read(Path.Combine(map, "vtables.csv"))) { long v = Csv.Hex(r.Get("va")); vtSet.Add(v); if (r.Get("object_offset") == "0") vtOwner[v] = r.Get("owner"); }
            var slotOwners = new Dictionary<long, HashSet<string>>();
            foreach (var r in Csv.Read(Path.Combine(map, "virtual_slots.csv")))
            { long f = Csv.Hex(r.Get("function_va")); HashSet<string> s; if (!slotOwners.TryGetValue(f, out s)) slotOwners[f] = s = new HashSet<string>(); s.Add(r.Get("owner")); }
            var rejected = new HashSet<long>(); var probable = new HashSet<long>();
            foreach (var r in Csv.Read(Path.Combine(map, "catalog_validation.csv"))) { long v = Csv.Hex(r.Get("va")); if (r.Get("verdict") == "rechazada") rejected.Add(v); else if (r.Get("verdict") == "probable") probable.Add(v); }
            foreach (var r in Csv.Read(Path.Combine(map, "catalog_review.csv")))
            { long v = Csv.Hex(r.Get("va")); var x = r.Get("verdict"); if (x == "rechazada") rejected.Add(v); else rejected.Remove(v); if (x == "probable") probable.Add(v); else probable.Remove(v); }
            var starts = (HashSet<long>)S("starts"); var classOwners = new Dictionary<long, string>();
            foreach (var r in Csv.Read(Path.Combine(map, "function_classification.csv")))
            {
                long va = Csv.Hex(r.Get("va"));
                if (r.Get("section") != ".text" || r.Get("counted") != "1" || rejected.Contains(va)) continue;
                starts.Add(va); classOwners[va] = r.Get("owners");
            }
            var prov = new Dictionary<long, string>();
            foreach (var r in Csv.Read(Path.Combine(map, "ProvenanceClasses.csv"))) prov[Csv.Hex(r.Get("va"))] = r.Get("group");
            var third = new HashSet<long>(Csv.Read(Path.Combine(map, "thirdparty_ranges.csv")).Select(r => Csv.Hex(r.Get("va"))));
            Func<long, bool> usable = f => starts.Contains(f) && !third.Contains(f) && !(prov.ContainsKey(f) && (prov[f] == "crt" || prov[f] == "generado"));

            var asg = new Dictionary<long, Asg>();
            var rows = Csv.Read(Path.Combine(map, "class_analysis.csv"));
            foreach (var r in rows)
                foreach (var item in r.Get("functions").Split(new[] { ' ' }, StringSplitOptions.RemoveEmptyEntries))
                {
                    var p = item.Split(':'); // 0x........:A|M|B:evidencia[:v] (la clase puede llevar ::, la evidencia no)
                    asg[Csv.Hex(p[0])] = new Asg { Owner = r.Get("class"), Conf = "?BMA".IndexOf(p[1]), Evidence = p[2] };
                }

            var seeds = new Dictionary<long, string>();
            foreach (var r in Csv.Read(Path.Combine(root, "docs", "hooks.csv")))
            {
                if (r.Get("reversed") != "1") continue;
                long va = Csv.Hex(r.Get("address")); string c = r.Get("class");
                if (!bases.ContainsKey(c))
                {
                    var m = bases.Keys.Where(k => k.EndsWith("::" + c)).ToList();
                    if (m.Count == 1) c = m[0];
                }
                if (!seeds.ContainsKey(va) || !bases.ContainsKey(seeds[va])) seeds[va] = c;
            }

            long imageEnd = ((List<long[]>)S("sections")).Max(s => s[0] + Math.Max(s[1], s[3]));

            // ---- desensamblado ----
            var starters = starts.OrderBy(v => v).ToList(); var globalVt = new Dictionary<long, HashSet<string>>();
            int n = 0;
            foreach (var va in starters)
            {
                var fn = Call("Analyze", va);
                var x = new Func { Va = va, Bytes = (int)F(fn, "Bytes"), Ecx = (bool)F(fn, "UsesEcx") };
                funcs[va] = x;
                x.Offsets = (SortedSet<int>)F(fn, "Offsets"); // desplazamientos respecto a this
                var code = ((List<long>)F(fn, "Code")).OrderBy(v => v).ToList();
                var calls = (IDictionary)F(fn, "Calls");
                string ecxKind = null; long ecxVal = 0; long next = -1;
                foreach (var a in code)
                {
                    var i = Decode(a); string m = (string)F(i, "M"); var ops = (string[])F(i, "Ops"); long t, g;
                    if (a != next) ecxKind = null;
                    next = a + (int)F(i, "Size");
                    if (m[0] == 'f') x.X87++;
                    if ((m == "call" || m == "jmp") && calls.Contains(a))
                    {
                        var c = calls[a]; var ecx = F(c, "Ecx"); string k = F(ecx, "Kind").ToString(); int off = (int)F(ecx, "Off"); long target = (long)F(c, "Target");
                        x.Direct.Add(target);
                        if (k == "This" && off == 0) x.Sites.Add(new Site { Caller = va, Target = target, Kind = "this" });
                        else if (k == "Field") x.Sites.Add(new Site { Caller = va, Target = target, Kind = "campo", Value = off });
                        else if (ecxKind != null) x.Sites.Add(new Site { Caller = va, Target = target, Kind = ecxKind, Value = ecxVal });
                    }
                    // direcciones de funciones y de datos (globales y cadenas) que usa; las vtables no cuentan
                    if (m != "call" && m[0] != 'j')
                        foreach (var op in ops)
                        {
                            long v;
                            int lb = op.IndexOf('['), rb = op.IndexOf(']');
                            var text = lb < 0 ? op : rb > lb ? op.Substring(lb + 1, rb - lb - 1).Split(' ').Last() : "";
                            if (!text.StartsWith("0x") || !Imm(text, out v)) continue;
                            if (v >= textStart && v < textEnd) { if (lb < 0 && starts.Contains(v)) x.Taken.Add(v); }
                            else if (v >= textEnd && v < imageEnd && !vtSet.Contains(v)) x.Data.Add(v);
                        }
                    if (m == "call") { ecxKind = null; continue; }
                    // objeto estatico: mov dword [G], vtable
                    if (m == "mov" && ops.Length == 2 && Imm(ops[1], out t) && vtOwner.ContainsKey(t) && AbsMem(ops[0], out g))
                    { HashSet<string> s; if (!globalVt.TryGetValue(g, out s)) globalVt[g] = s = new HashSet<string>(); s.Add(vtOwner[t]); }
                    if (ops.Length >= 1 && ops[0] == "ecx" && m != "cmp" && m != "test" && m != "push")
                    {
                        ecxKind = null;
                        if (m == "mov" && Imm(ops[1], out t) && t >= textEnd) { ecxKind = "objeto"; ecxVal = t; }
                        else if (m == "mov" && AbsMem(ops[1], out g)) { ecxKind = "puntero"; ecxVal = g; }
                    }
                    // constructor con this = objeto estatico
                    if (ecxKind == "objeto" && m == "mov" && ops.Length == 2 && ops[0] == "dword ptr [ecx]" && Imm(ops[1], out t) && vtOwner.ContainsKey(t))
                    { HashSet<string> s; if (!globalVt.TryGetValue(ecxVal, out s)) globalVt[ecxVal] = s = new HashSet<string>(); s.Add(vtOwner[t]); }
                }
                if (++n % 10000 == 0) Console.WriteLine(n);
            }
            var live = funcs.Keys.ToDictionary(k => k, k => 0);
            for (int pass = 0; pass < 3; pass++)
            {
                var nextLive = new Dictionary<long, int>();
                foreach (var va in starters) nextLive[va] = LiveIn(va, live);
                if (nextLive.ContainsKey(CookieCheck)) nextLive[CookieCheck] = 2; // su ruta de fallo guarda todos los registros
                live = nextLive; Console.WriteLine("registros, pasada " + pass);
            }
            foreach (var f in funcs.Values) f.Live = live[f.Va];

            var flow = new Flow(vtOwner, funcs, starters, bases, textStart, textEnd);
            var sizes = new Dictionary<string, long>();
            foreach (var r in Csv.Read(Path.Combine(map, "layouts.csv")))
                if (r.Get("kind") == "size") { long v = Csv.Hex(r.Get("exe")); if (v > 0) sizes[r.Get("class")] = v; }

            // verdad conocida: ranuras de vtable primaria (confianza alta en class_analysis)
            var truth = asg.Where(k => k.Value.Conf == 3 && k.Value.Evidence == "vtable" && funcs.ContainsKey(k.Key) && usable(k.Key)).ToDictionary(k => k.Key, k => k.Value.Owner);

            Func<HashSet<long>, Dictionary<string, int>, Dictionary<long, string>, Result> engineWith = (hidden, level, extra) =>
            {
                var anchors = new Dictionary<long, string>();
                foreach (var k in asg) if (k.Value.Conf == 3 && k.Value.Evidence != "ctor_dtor" && funcs.ContainsKey(k.Key) && !hidden.Contains(k.Key)) anchors[k.Key] = k.Value.Owner;
                foreach (var k in seeds) if (bases.ContainsKey(k.Value) && funcs.ContainsKey(k.Key) && !hidden.Contains(k.Key)) anchors[k.Key] = k.Value;
                if (extra != null) foreach (var k in extra) if (!anchors.ContainsKey(k.Key)) anchors[k.Key] = k.Value;
                return flow.Run(anchors, sizes, usable, level);
            };
            Func<HashSet<long>, Dictionary<string, int>, Result> engine = (hidden, level) => engineWith(hidden, level, null);

            // calibracion en los pliegues 0-2 y medicion en 3-4 (no usados para calibrar)
            var folds = Enumerable.Range(0, 5).Select(i => new HashSet<long>(truth.Keys.Where(v => (int)((v >> 4) * 2654435761L % 997 % 5) == i))).ToList();
            var stats = new Dictionary<string, int[]>();
            for (int i = 0; i < 3; i++)
                foreach (var p in engine(folds[i], null).Found.Where(p => folds[i].Contains(p.Key)))
                {
                    int[] c; if (!stats.TryGetValue(p.Value.Key, out c)) stats[p.Value.Key] = c = new int[3];
                    c[0]++; if (p.Value.Owner == truth[p.Key]) c[2]++; if (IsA(p.Value.Owner, truth[p.Key]) || IsA(truth[p.Key], p.Value.Owner)) c[1]++;
                }
            var levels = stats.ToDictionary(k => k.Key, k => k.Value[0] >= 20 && k.Value[1] >= 0.92 * k.Value[0] && k.Value[2] >= 0.75 * k.Value[0] ? 3 : k.Value[0] >= 8 && k.Value[1] >= 0.75 * k.Value[0] ? 2 : 1);

            // constructor con this en otro registro: la misma prueba que `constructor`, sin casos propios (las ranuras usan ECX); tope media
            levels["constructor_reg"] = 2;
            var before = new int[4, 3]; var after = new int[4, 3]; int hiddenTotal = 0; // [nivel][total, exacta, misma linea]
            Action<int[,], int, string, string> tally = (m, conf, got, want) =>
            {
                foreach (var l in new[] { 0, conf }) { m[l, 0]++; if (got == want) m[l, 1]++; if (IsA(got, want) || IsA(want, got)) m[l, 2]++; }
            };
            for (int i = 3; i < 5; i++)
            {
                hiddenTotal += folds[i].Count;
                foreach (var p in OldRules(folds[i], funcs, asg, seeds, globalVt, slotOwners, usable)) if (folds[i].Contains(p.Key)) tally(before, p.Value.Conf, p.Value.Owner, truth[p.Key]);
                foreach (var p in engine(folds[i], levels).Found) if (folds[i].Contains(p.Key)) tally(after, p.Value.Conf, p.Value.Owner, truth[p.Key]);
            }

            // ---- resolucion ----
            var result = engine(new HashSet<long>(), levels);
            // ---- senales combinadas ----
            var known = asg.Where(k => k.Value.Conf == 3 && funcs.ContainsKey(k.Key)).ToDictionary(k => k.Key, k => k.Value.Owner);
            foreach (var k in seeds) if (bases.ContainsKey(k.Value) && funcs.ContainsKey(k.Key)) known[k.Key] = k.Value;
            var truthSignals = known.Where(k => usable(k.Key) && (seeds.ContainsKey(k.Key) || (asg.ContainsKey(k.Key) && (asg[k.Key].Evidence == "vtable" || asg[k.Key].Evidence == "ctor_dtor")))).ToDictionary(k => k.Key, k => k.Value);
            var pending = funcs.Keys.Where(f => usable(f) && !slotOwners.ContainsKey(f) && !asg.ContainsKey(f) && !seeds.ContainsKey(f) && classOwners[f].Length == 0).OrderBy(v => v).ToList();
            var signalSet = new Signals(funcs, flow, sizes);
            // candidatas de class_analysis (media o baja): las senales tambien pueden confirmarlas
            var candidates = asg.Keys.Where(f => asg[f].Conf < 3 && funcs.ContainsKey(f) && usable(f) && !slotOwners.ContainsKey(f) && !seeds.ContainsKey(f)).OrderBy(v => v).ToList();
            var combined = RunSignals(signalSet, truthSignals, known, new HashSet<long>(slotOwners.Keys),
                hidden => engine(hidden, levels), result, pending.Concat(candidates).OrderBy(v => v).ToList());
            var output = new List<IList<string>>(); var merged = new Dictionary<long, Asg>(asg);
            var added = new int[4]; var promoted = new int[4]; int contradictions = 0;
            var names = new[] { "", "baja", "media", "alta" };
            foreach (var kv in result.Found.OrderBy(k => k.Key))
            {
                if (!usable(kv.Key) || slotOwners.ContainsKey(kv.Key)) continue;
                var p = kv.Value; Asg old; asg.TryGetValue(kv.Key, out old);
                string kind; int conf = p.Conf; string owner = p.Owner;
                if (old == null) { if (classOwners[kv.Key].Length > 0) continue; kind = "nuevo"; added[conf]++; }
                else if (!IsA(old.Owner, owner) && !IsA(owner, old.Owner)) { kind = "contradice"; contradictions++; }
                else if (old.Conf < 3 && conf > old.Conf) { kind = "promovido"; promoted[conf]++; owner = old.Owner; }
                else continue;
                if (kind != "contradice") merged[kv.Key] = new Asg { Owner = owner, Conf = conf, Evidence = "flujo" };
                output.Add(new[] { H(kv.Key), kind, owner, names[conf], old == null ? "" : old.Owner + ":" + "?BMA"[old.Conf], funcs[kv.Key].Bytes.ToString(), RegNames(funcs[kv.Key].Live), p.Key, p.Evidence });
            }
            // las senales solo completan lo que el flujo dejo sin alta
            int signalHigh = 0, signalOther = 0, signalPromoted = 0, signalAgree = 0;
            foreach (var kv in combined.Predictions.OrderBy(k => k.Key))
            {
                var p = kv.Value; int row = output.FindIndex(o => o[0] == H(kv.Key));
                Asg prior; asg.TryGetValue(kv.Key, out prior);
                if (prior != null)
                {
                    // candidata previa: solo interesa el alta; una clase de otra linea se anota y no se aplica
                    if (p.Conf < 3 || (row >= 0 && output[row][3] == "alta")) continue;
                    bool same = IsA(prior.Owner, p.Owner) || IsA(p.Owner, prior.Owner);
                    if (row >= 0) { if (output[row][1] == "promovido") promoted[Array.IndexOf(names, output[row][3])]--; else contradictions--; output.RemoveAt(row); }
                    if (same) { promoted[3]++; signalPromoted++; if (prior.Owner == p.Owner) signalAgree++; merged[kv.Key] = new Asg { Owner = p.Owner, Conf = 3, Evidence = "senales" }; }
                    else contradictions++;
                    output.Add(new[] { H(kv.Key), same ? "promovido" : "contradice", p.Owner, "alta", prior.Owner + ":" + "?BMA"[prior.Conf], funcs[kv.Key].Bytes.ToString(), RegNames(funcs[kv.Key].Live), "senales:" + p.Key, p.Evidence });
                    continue;
                }
                if (row >= 0 && (output[row][3] == "alta" || p.Conf <= Array.IndexOf(names, output[row][3]))) continue;
                if (row >= 0) { added[Array.IndexOf(names, output[row][3])]--; output.RemoveAt(row); }
                if (p.Conf == 3) { signalHigh++; merged[kv.Key] = new Asg { Owner = p.Owner, Conf = 3, Evidence = "senales" }; } else signalOther++;
                output.Add(new[] { H(kv.Key), "nuevo", p.Owner, names[p.Conf], "", funcs[kv.Key].Bytes.ToString(), RegNames(funcs[kv.Key].Live), "senales:" + p.Key, p.Evidence });
                added[p.Conf]++;
            }
            output = output.OrderBy(o => o[0], StringComparer.Ordinal).ToList();
            // clases con funciones de clase confirmada (alta) que aun no estan reconstruidas
            Func<IEnumerable<KeyValuePair<long, Asg>>, HashSet<string>> openClasses = set => new HashSet<string>(set.Where(k => k.Value.Conf == 3 && funcs.ContainsKey(k.Key) && usable(k.Key) && !seeds.ContainsKey(k.Key)).Select(k => k.Value.Owner));
            var openBase = openClasses(asg); var openNow = openClasses(merged);
            Func<HashSet<string>, int> untouched = set => set.Count(c => !seeds.Values.Contains(c));
            var classLine = "Clases con funciones confirmadas por reconstruir: " + openNow.Count + " (" + untouched(openNow) + " sin ninguna reconstruida); solo con `class_analysis.csv`: " + openBase.Count + " (" + untouched(openBase) + ").";
            Console.WriteLine(classLine);
            Console.WriteLine("senales alta " + signalHigh + " otras " + signalOther + "; candidatas promovidas " + signalPromoted + " misma clase " + signalAgree);
            var confirmed = probable.Where(p => funcs.Values.Any(f => seeds.ContainsKey(f.Va) && f.Direct.Contains(p))).ToList();
            foreach (var p in confirmed) output.Add(new[] { H(p), "entrada_confirmada", "", "alta", "probable", funcs.ContainsKey(p) ? funcs[p].Bytes.ToString() : "", "", "llamada", "llamada directa desde funcion reconstruida" });
            Csv.Write(Path.Combine(map, "seed_analysis.csv"), new[] { "va", "tipo", "clase", "confianza", "previo", "bytes", "registros_entrada", "regla", "evidencia" }, output);

            var callsTo = funcs.Values.SelectMany(f => f.Direct.Distinct()).GroupBy(t => t).ToDictionary(g => g.Key, g => g.Count());

            // ---- externas con registro ----
            var seedCallers = new Dictionary<long, List<long>>();
            foreach (var s in seeds.Keys.Where(funcs.ContainsKey)) foreach (var t in funcs[s].Direct.Distinct()) { List<long> l; if (!seedCallers.TryGetValue(t, out l)) seedCallers[t] = l = new List<long>(); l.Add(s); }
            var ownBy = merged.Where(k => funcs.ContainsKey(k.Key)).GroupBy(k => k.Value.Owner).ToDictionary(g => g.Key, g => g.Select(k => k.Key).ToList());
            var classCalls = new Dictionary<long, HashSet<string>>();
            foreach (var c in ownBy) foreach (var f in c.Value) foreach (var t in funcs[f].Direct) { HashSet<string> s; if (!classCalls.TryGetValue(t, out s)) classCalls[t] = s = new HashSet<string>(); s.Add(c.Key); }
            var blockers = funcs.Values.Where(f => (f.Live & NonStd) != 0 && usable(f.Va) && !seeds.ContainsKey(f.Va) && seedCallers.ContainsKey(f.Va))
                .OrderByDescending(f => seedCallers[f.Va].Count).ThenByDescending(f => classCalls.ContainsKey(f.Va) ? classCalls[f.Va].Count : 0).ToList();
            int blockedSeeds = blockers.SelectMany(f => seedCallers[f.Va]).Distinct().Count();

            // ---- siguientes objetivos ----
            var done = new HashSet<string>(seeds.Values);
            var exclude = new[] { "ART::", "NmRs", "CNet", "net", "rl", "snet", "Net", "aud", "Aud", "NMutils", "gamespy" };
            var targets2 = new List<Tuple<int, string, string[]>>();
            foreach (var c in bases.Keys)
            {
                var shortName = c.StartsWith("rage::") ? c.Substring(6) : c;
                if (c.Contains("<") || done.Contains(c) || exclude.Any(e => shortName.StartsWith(e) || c.StartsWith(e)) || c.Contains("::CNet") || Anc(c).Any(b => b.StartsWith("rage::aud") || b.StartsWith("rage::net") || b.StartsWith("CNet"))) continue;
                if (Directory.Exists(Path.Combine(root, "reversing", "Classes", shortName))) continue;
                List<long> l; if (!ownBy.TryGetValue(c, out l)) continue;
                l = l.Where(usable).ToList();
                int count = l.Count, bytes = l.Sum(f => funcs[f].Bytes), high = l.Count(f => merged[f].Conf == 3);
                int slots = slotOwners.Count(k => k.Value.Contains(c));
                if (count < 3 || count > 25 || bytes < 150 || bytes > 2500 || slots == 0 || high * 10 < count * 7 || l.Any(seeds.ContainsKey)) continue;
                int parent = Anc(c).Sum(b => ownBy.ContainsKey(b) ? ownBy[b].Where(f => !seeds.ContainsKey(f) && slotOwners.ContainsKey(f)).Sum(f => funcs[f].Bytes) : 0);
                if (parent > 400) continue;
                var ext = l.SelectMany(f => funcs[f].Direct).Distinct().Where(t => !l.Contains(t) && !seeds.ContainsKey(t) && funcs.ContainsKey(t)).ToList();
                int reg = ext.Count(t => (funcs[t].Live & NonStd) != 0) + l.Count(f => (funcs[f].Live & NonStd) != 0);
                int x87 = l.Sum(f => funcs[f].X87);
                int score = bytes + 25 * x87 + 20 * ext.Count + parent / 4 + 150 * reg;
                targets2.Add(Tuple.Create(score, c, new[] { count.ToString(), high.ToString(), bytes.ToString(), x87.ToString(), ext.Count.ToString(), reg.ToString(), parent.ToString() }));
            }
            var perBase = new Dictionary<string, int>(); var top = new List<Tuple<int, string, string[]>>();
            foreach (var t in targets2.OrderBy(t => t.Item1).ThenBy(t => t.Item2, StringComparer.Ordinal))
            {
                var b = Anc(t.Item2).FirstOrDefault() ?? t.Item2; int k; perBase.TryGetValue(b, out k);
                if (k >= 2) continue; perBase[b] = k + 1; top.Add(t); if (top.Count == 15) break;
            }

            var md = new StringBuilder();
            md.Append("# Analisis por semillas\n\n[Mapa de memoria](README.md)\n\n");
            md.Append("> Generado por `tools/ReIV.Tools/SeedAnalysis.cs` sobre el EXE `" + (string)S("ExeSha") + "`. Solo analisis estatico. No editar a mano.\n\n");
            md.Append("Semillas: " + seeds.Count + " direcciones reconstruidas. Datos en [seed_analysis.csv](seed_analysis.csv). Las atribuciones no se han fusionado en `class_analysis.csv`.\n\n");
            md.Append("| Resultado | Alta | Media | Baja |\n| --- | ---: | ---: | ---: |\n");
            md.Append("| Atribuidas por primera vez | " + added[3] + " | " + added[2] + " | " + added[1] + " |\n");
            md.Append("| Promovidas (a esta confianza) | " + promoted[3] + " | " + promoted[2] + " | " + promoted[1] + " |\n\n");
            md.Append("Contradicen una asignacion previa (marcadas `contradice`, no aplicadas): " + contradictions + ". Entradas «probable» confirmadas: " + confirmed.Count + ". Rondas hasta punto fijo: " + result.Rounds + ".\n\n");
            md.Append("## Precision medida\n\nSe ocultan funciones virtuales cuya clase es segura por RTTI (" + hiddenTotal + ", pliegues no usados para calibrar) y se vuelven a deducir. «Linea» = la clase deducida es la correcta, una base o una derivada. Un nivel media solo asegura la linea de herencia.\n\n");
            md.Append("| Metodo | Nivel | Deducidas | Exacta | Linea |\n| --- | --- | ---: | ---: | ---: |\n");
            Func<int, int, string> pct = (a2, t2) => t2 == 0 ? "-" : (100.0 * a2 / t2).ToString("0", System.Globalization.CultureInfo.InvariantCulture) + " %";
            foreach (var m in new[] { Tuple.Create("antes", before), Tuple.Create("despues", after) })
                foreach (var l in new[] { 3, 2, 1, 0 })
                    md.Append("| " + m.Item1 + " | " + (l == 0 ? "total" : names[l]) + " | " + m.Item2[l, 0] + " | " + pct(m.Item2[l, 1], m.Item2[l, 0]) + " | " + pct(m.Item2[l, 2], m.Item2[l, 0]) + " |\n");
            md.Append("\nLimite: las funciones virtuales casi nunca se llaman directamente, asi que la cobertura sobre ellas es baja y la precision puede no trasladarse igual a las no virtuales.\n\n");
            md.Append("## Reglas\n\nFlujo de datos propio sobre registros y pila (this, miembros, objetos globales, punteros globales, objetos recien construidos), tipos de miembro escritos por constructores, this en ECX u otro registro, y rondas hasta punto fijo. Se descarta la clase si la funcion accede mas alla de su tamano. El nivel de cada regla sale de la calibracion: alta >= 92 % en linea y >= 75 % exacta (20 casos o mas), media >= 75 % en linea (8 o mas).\n\n");
            md.Append("| Regla | Casos | Exacta | Linea | Nivel |\n| --- | ---: | ---: | ---: | --- |\n");
            foreach (var k in stats.OrderByDescending(k => k.Value[0])) md.Append("| `" + k.Key + "` | " + k.Value[0] + " | " + pct(k.Value[2], k.Value[0]) + " | " + pct(k.Value[1], k.Value[0]) + " | " + names[levels[k.Key]] + " |\n");
            md.Append("\nReglas sin casos de calibracion: baja, salvo `constructor_reg` (escribe la vtable en `[EAX/ESI/EDI]`): media, revisada por muestreo. No se asignan nombres. Los registros de entrada son una sobreaproximacion.\n\n");
            md.Append(combined.Report + "\n" + signalHigh + " funciones sin clase la reciben con confianza alta por senales; " + signalOther + " quedan como candidatas media o baja. " + signalPromoted + " candidatas de `class_analysis.csv` suben a alta por senales (" + signalAgree + " con la misma clase que ya tenian, el resto en la misma linea de herencia). " + classLine + "\n\n");
            md.Append("## Externas con registro llamadas por codigo reconstruido\n\n" + blockers.Count + " externas, llamadas por " + blockedSeeds + " funciones reconstruidas.\n\n");
            md.Append("| VA | Clase | Registros | Bytes | Reconstruidas que la llaman | Clases que la llaman |\n| --- | --- | --- | ---: | ---: | ---: |\n");
            foreach (var f in blockers.Take(20))
                md.Append("| `" + H(f.Va) + "` | " + (merged.ContainsKey(f.Va) ? merged[f.Va].Owner : "") + " | " + RegNames(f.Live & ~2) + " | " + f.Bytes + " | " + seedCallers[f.Va].Count + " | " + (classCalls.ContainsKey(f.Va) ? classCalls[f.Va].Count : 0) + " |\n");
            md.Append("\n## Auxiliares compartidas sin reconstruir\n\n| VA | Clase | Registros | Bytes | Clases que la llaman | Funciones que la llaman |\n| --- | --- | --- | ---: | ---: | ---: |\n");
            foreach (var kv in classCalls.Where(k => funcs.ContainsKey(k.Key) && usable(k.Key) && !seeds.ContainsKey(k.Key) && seedCallers.ContainsKey(k.Key)).OrderByDescending(k => k.Value.Count).Take(15))
                md.Append("| `" + H(kv.Key) + "` | " + (merged.ContainsKey(kv.Key) ? merged[kv.Key].Owner : "") + " | " + RegNames(funcs[kv.Key].Live) + " | " + funcs[kv.Key].Bytes + " | " + kv.Value.Count + " | " + callsTo[kv.Key] + " |\n");
            md.Append("\n## Siguientes objetivos\n\nSin red, terceros ni audio; base pendiente <= 400 B; maximo 2 por base. Puntos = bytes + 25*x87 + 20*externas + bases/4 + 150*registros.\n\n");
            md.Append("| # | Clase | Funciones | Alta | Bytes | x87 | Externas | Con registro | Bases pend. (B) | Puntos |\n| ---: | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |\n");
            for (int i = 0; i < top.Count; i++) md.Append("| " + (i + 1) + " | " + top[i].Item2 + " | " + string.Join(" | ", top[i].Item3) + " | " + top[i].Item1 + " |\n");
            Repo.WriteText(Path.Combine(map, "SeedAnalysis.md"), md.ToString());
            Console.WriteLine("nuevas A/M/B " + added[3] + "/" + added[2] + "/" + added[1] + "; promovidas " + promoted[3] + "/" + promoted[2] + "/" + promoted[1] + "; contradice " + contradictions + "; probables " + confirmed.Count + "; externas " + blockers.Count + " semillas " + blockedSeeds);
            return 0;
        }
    }
}
