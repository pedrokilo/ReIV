// Analisis masivo estatico: asigna funciones a clases RTTI (ranuras de vtable, escrituras de vtable en
// ctor/dtor, llamadas directas con ECX=this y cadenas "Clase::") y puntua clases candidatas a reconstruir.
// Genera docs/MemoryMap/ClassAnalysis.md, class_analysis.csv, class_targets.csv y class_functions.csv.
// Solo lee el EXE y los CSV; no ejecuta ni modifica el juego. capstone.dll x64 por P/Invoke.
// El desensamblado y el seguimiento de this (bloque "capstone") proceden de ClassInventory.cs.
//
//   csc /platform:x64 /r:System.Web.Extensions.dll ClassAnalysis.cs Csv.cs Repo.cs
//   ClassAnalysis.exe <raiz ReIV> <GTAIV.exe> <capstone.dll> [carpeta de salida]
using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;

namespace ReIV.Tools
{
    public static class ClassAnalysis
    {
        const string ExeSha = "ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c";
        static readonly long[] LeafGetters = { 0x817F40 };
        const long PlayerInfoGetter = 0x817F20; const int PlayerInfoPed = 0x58C;

        // ---- capstone ----
        [DllImport("kernel32", CharSet = CharSet.Unicode)] static extern IntPtr LoadLibrary(string path);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern int cs_open(int arch, int mode, out IntPtr handle);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern IntPtr cs_disasm(IntPtr handle, IntPtr code, IntPtr size, ulong address, IntPtr count, out IntPtr insn);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern void cs_free(IntPtr insn, IntPtr count);

        sealed class Ins { public long Va; public int Size; public string M; public string[] Ops; }

        static byte[] image; static long textStart, textEnd;
        static readonly List<long[]> sections = new List<long[]>(); // va, vsize, rawoff, rawsize
        static IntPtr cs; static IntPtr codeBuffer;
        static readonly Dictionary<long, Ins> cache = new Dictionary<long, Ins>();

        static int Offset(long va)
        {
            foreach (var s in sections) if (va >= s[0] && va < s[0] + s[3]) return (int)(va - s[0] + s[2]);
            return -1;
        }
        static long U32(long va) { int o = Offset(va); return o < 0 || o + 4 > image.Length ? -1 : BitConverter.ToUInt32(image, o); }

        static Ins Decode(long va)
        {
            Ins ins;
            if (cache.TryGetValue(va, out ins)) return ins;
            int off = Offset(va);
            if (off >= 0 && va >= textStart && va < textEnd)
            {
                Marshal.Copy(image, off, codeBuffer, Math.Min(16, image.Length - off));
                IntPtr p;
                if ((long)cs_disasm(cs, codeBuffer, (IntPtr)16, (ulong)va, (IntPtr)1, out p) == 1)
                {
                    string m = Marshal.PtrToStringAnsi(p + 42), o = Marshal.PtrToStringAnsi(p + 74);
                    ins = new Ins { Va = va, Size = (ushort)Marshal.ReadInt16(p, 16), M = m, Ops = o.Length == 0 ? new string[0] : o.Split(new[] { ", " }, StringSplitOptions.None) };
                    cs_free(p, (IntPtr)1);
                }
            }
            cache[va] = ins;
            return ins;
        }

        static void LoadImage(string exe)
        {
            image = File.ReadAllBytes(exe);
            string sha;
            using (var h = SHA256.Create()) sha = BitConverter.ToString(h.ComputeHash(image)).Replace("-", "").ToLowerInvariant();
            if (sha != ExeSha) throw new InvalidOperationException("SHA-256 distinto del binario de referencia: " + sha);
            int pe = BitConverter.ToInt32(image, 0x3C);
            int count = BitConverter.ToUInt16(image, pe + 6), optional = BitConverter.ToUInt16(image, pe + 20);
            long imageBase = BitConverter.ToUInt32(image, pe + 24 + 28);
            for (int i = 0; i < count; i++)
            {
                int h = pe + 24 + optional + i * 40;
                long vsize = BitConverter.ToUInt32(image, h + 8), va = imageBase + BitConverter.ToUInt32(image, h + 12);
                long raw = BitConverter.ToUInt32(image, h + 16), ptr = BitConverter.ToUInt32(image, h + 20);
                sections.Add(new[] { va, vsize, ptr, raw });
                if (Encoding.ASCII.GetString(image, h, 8).TrimEnd('\0') == ".text") { textStart = va; textEnd = va + Math.Min(vsize, raw); }
            }
        }

        // ---- valores seguidos por el flujo de datos ----
        enum K { None, This, Leaf, Info, Stack, Field }
        struct V : IEquatable<V>
        {
            public K Kind; public int Off; public int Region;
            public V(K kind, int off = 0, int region = 0) { Kind = kind; Off = off; Region = region; }
            public bool Equals(V o) { return Kind == o.Kind && Off == o.Off && Region == o.Region; }
        }

        sealed class State
        {
            public V[] R = new V[8]; public Dictionary<long, V> S = new Dictionary<long, V>();
            public V Sp; public int Pending; public bool EntryEcx = true, Called;
            public State Clone() { return new State { R = (V[])R.Clone(), S = new Dictionary<long, V>(S), Sp = Sp, Pending = Pending, EntryEcx = EntryEcx, Called = Called }; }
            public bool Meet(State o)
            {
                bool changed = false;
                for (int i = 0; i < 8; i++) if (R[i].Kind != K.None && !R[i].Equals(o.R[i])) { R[i] = new V(); changed = true; }
                foreach (var key in S.Keys.ToList()) { V v; if (!o.S.TryGetValue(key, out v) || !v.Equals(S[key])) { S.Remove(key); changed = true; } }
                if (EntryEcx && !o.EntryEcx) { EntryEcx = false; changed = true; }
                return changed;
            }
        }

        sealed class Call { public long Site, Target; public V Ecx; public bool Implicit, Tail; }

        sealed class Fn
        {
            public long Va; public int Bytes; public bool UsesEcx, Indirect, HasRet; public int RetN = -1;
            public SortedSet<int> Offsets = new SortedSet<int>();
            public Dictionary<long, Call> Calls = new Dictionary<long, Call>();
            public SortedSet<int> VirtualOnThis = new SortedSet<int>();
            public Dictionary<long, long> VtableWrites = new Dictionary<long, long>(); // sitio -> vtable
            public HashSet<long> PedArgTargets = new HashSet<long>();
            public long MaxVa; public List<long> Code = new List<long>();
        }

        static readonly Dictionary<long, Fn> fns = new Dictionary<long, Fn>();
        static readonly HashSet<long> starts = new HashSet<long>();
        static readonly Dictionary<long, int> retCache = new Dictionary<long, int>();
        static readonly HashSet<long> vtableVas = new HashSet<long>();

        static readonly Regex MemRx = new Regex(@"^(?:(byte|word|dword|qword|xword|tbyte|xmmword) ptr )?(?:([a-z]s):)?\[(.*)\]$", RegexOptions.Compiled);
        static readonly string[] Regs = { "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi" };
        static int Reg(string s)
        {
            for (int i = 0; i < 8; i++) if (s == Regs[i]) return i;
            return -1;
        }
        static int SubReg(string s)
        {
            switch (s)
            {
                case "al": case "ah": case "ax": return 0;
                case "cl": case "ch": case "cx": return 1;
                case "dl": case "dh": case "dx": return 2;
                case "bl": case "bh": case "bx": return 3;
                case "si": return 6; case "di": return 7; case "bp": return 5;
                default: return -1;
            }
        }
        sealed class Mem { public int Base = -1, Index = -1; public long Disp; }
        static Mem ParseMem(string op)
        {
            var m = MemRx.Match(op);
            if (!m.Success || m.Groups[2].Value == "fs" || m.Groups[2].Value == "gs") return null;
            var mem = new Mem(); long sign = 1;
            foreach (var part in m.Groups[3].Value.Split(' '))
            {
                if (part == "+") sign = 1;
                else if (part == "-") sign = -1;
                else if (part.Contains("*")) mem.Index = Reg(part.Substring(0, part.IndexOf('*')));
                else if (Reg(part) >= 0) { if (mem.Base < 0) mem.Base = Reg(part); else mem.Index = Reg(part); }
                else { long v; if (Imm(part, out v)) mem.Disp += sign * v; }
            }
            return mem;
        }
        static bool Imm(string s, out long v)
        {
            bool neg = s.StartsWith("-"); if (neg) s = s.Substring(1);
            bool ok = s.StartsWith("0x") ? long.TryParse(s.Substring(2), NumberStyles.HexNumber, null, out v) : long.TryParse(s, out v);
            if (neg) v = -v;
            return ok;
        }

        // ret N de una funcion (para ajustar la pila tras una llamada directa). -1 = desconocido.
        static int RetOf(long va)
        {
            int n;
            if (retCache.TryGetValue(va, out n)) return n;
            retCache[va] = -1;
            var work = new Stack<long>(); var seen = new HashSet<long>(); work.Push(va); n = -1;
            while (work.Count > 0 && n < 0 && seen.Count < 6000)
            {
                long a = work.Pop();
                while (seen.Add(a))
                {
                    var i = Decode(a); if (i == null) break;
                    long t;
                    if (i.M == "ret") { long x = 0; if (i.Ops.Length == 1) Imm(i.Ops[0], out x); n = (int)x; break; }
                    if (i.M == "int3") break;
                    if (i.M == "jmp")
                    {
                        if (i.Ops.Length == 1 && Imm(i.Ops[0], out t)) { if (starts.Contains(t) && t != va) { int r = RetOf(t); if (r >= 0) n = r; } else work.Push(t); }
                        break;
                    }
                    if (i.M[0] == 'j' && Imm(i.Ops[0], out t)) work.Push(t);
                    a += i.Size;
                }
            }
            retCache[va] = n;
            return n;
        }

        static Fn Analyze(long entry)
        {
            var fn = new Fn { Va = entry, MaxVa = entry };
            var states = new Dictionary<long, State>();
            var first = new State(); first.R[1] = new V(K.This); first.R[4] = new V(K.Stack);
            first.Sp = new V(K.Stack);
            states[entry] = first;
            var work = new Queue<long>(); work.Enqueue(entry);
            var sizes = new Dictionary<long, int>(); int budget = 60000;
            while (work.Count > 0 && budget > 0)
            {
                long a = work.Dequeue();
                var st = states[a].Clone();
                while (budget-- > 0)
                {
                    var i = Decode(a); if (i == null) break;
                    if (!sizes.ContainsKey(a)) fn.Code.Add(a); sizes[a] = i.Size; if (a + i.Size > fn.MaxVa) fn.MaxVa = a + i.Size;
                    var next = new List<long>();
                    bool stop = Step(fn, i, st, next);
                    foreach (var t in next) Flow(states, work, t, st);
                    if (stop) break;
                    a += i.Size;
                    if (states.ContainsKey(a)) { Flow(states, work, a, st); break; }
                }
            }
            fn.Bytes = sizes.Values.Sum();
            return fn;
        }

        static void Flow(Dictionary<long, State> states, Queue<long> work, long target, State st)
        {
            State old;
            if (!states.TryGetValue(target, out old)) { states[target] = st.Clone(); work.Enqueue(target); }
            else if (old.Meet(st)) work.Enqueue(target);
        }

        static long Slot(V v, long disp) { return ((long)v.Region << 40) ^ (uint)(int)(v.Off + disp); }
        static bool IsPed(V v) { return (v.Kind == K.This || v.Kind == K.Leaf) && v.Off == 0; }

        static void Read(Fn fn, State st, int r)
        {
            if (r == 1 && st.EntryEcx) fn.UsesEcx = true;
            else if (r >= 0 && st.R[r].Kind == K.This) fn.UsesEcx = true;
        }
        static void Write(State st, int r, V v)
        {
            if (r < 0) return;
            st.R[r] = v; if (r == 1) st.EntryEcx = false;
        }
        static void Push(State st, V v) { st.Sp.Off -= 4; st.S[Slot(st.Sp, 0)] = v; st.Pending++; }

        static void AddCall(Fn fn, State st, long site, long target, bool tail)
        {
            // Las comprobaciones "implicitas" (ECX intacto desde la entrada) propagan thiscall en reenvios.
            fn.Calls[site] = new Call { Site = site, Target = target, Ecx = st.R[1], Implicit = st.EntryEcx, Tail = tail };
        }

        static bool Step(Fn fn, Ins i, State st, List<long> next)
        {
            string m = i.M; var ops = i.Ops; long t;
            // lecturas y accesos a memoria
            for (int k = 0; k < ops.Length; k++)
            {
                var mem = ParseMem(ops[k]);
                if (mem != null)
                {
                    Read(fn, st, mem.Base); Read(fn, st, mem.Index);
                    if (mem.Base >= 0 && mem.Base != 4 && st.R[mem.Base].Kind == K.This && m != "lea")
                    {
                        long o = st.R[mem.Base].Off + mem.Disp;
                        if (o >= 0 && o < 0x100000) fn.Offsets.Add((int)o);
                    }
                    continue;
                }
                int r = Reg(ops[k]); if (r < 0) r = SubReg(ops[k]);
                if (r < 0 || r == 4) continue;
                bool pureWrite = k == 0 && (m.StartsWith("mov") || m == "lea" || m == "pop" || m.StartsWith("set") || m.StartsWith("cvt"));
                bool zeroing = (m == "xor" || m == "sub") && ops.Length == 2 && ops[0] == ops[1];
                bool prologuePush = m == "push" && r == 1 && st.EntryEcx && !st.Called;
                if (!pureWrite && !zeroing && !prologuePush) Read(fn, st, r);
            }

            if (m == "ret") { long x = 0; if (ops.Length == 1) Imm(ops[0], out x); fn.HasRet = true; fn.RetN = (int)x; return true; }
            if (m == "int3") return true;
            if (m == "call")
            {
                int pop = -1;
                if (ops.Length == 1 && Imm(ops[0], out t))
                {
                    AddCall(fn, st, i.Va, t, false);
                    for (int k = 0; k < Math.Min(st.Pending, 8); k++) { V v; if (st.S.TryGetValue(Slot(st.Sp, k * 4), out v) && IsPed(v)) fn.PedArgTargets.Add(t); }
                    pop = RetOf(t);
                }
                else
                {
                    fn.Indirect = true;
                    var mem = ops.Length == 1 ? ParseMem(ops[0]) : null;
                    pop = st.Pending * 4; // thiscall virtual: limpia el llamado (aproximacion)
                }
                bool info = ops.Length == 1 && Imm(ops[0], out t) && t == PlayerInfoGetter;
                bool leaf = ops.Length == 1 && Imm(ops[0], out t) && LeafGetters.Contains(t);
                if (pop > 0) st.Sp.Off += pop;
                st.Pending = 0; st.Called = true;
                Write(st, 0, leaf ? new V(K.Leaf) : info ? new V(K.Info) : new V());
                Write(st, 1, new V()); Write(st, 2, new V());
                return false;
            }
            if (m == "jmp")
            {
                if (ops.Length == 1 && Imm(ops[0], out t))
                {
                    if (t != fn.Va && starts.Contains(t)) AddCall(fn, st, i.Va, t, true);
                    else next.Add(t);
                }
                else
                {
                    var mem = ops.Length == 1 ? ParseMem(ops[0]) : null;
                    if (mem != null && mem.Index >= 0 && mem.Base < 0)
                        for (int k = 0; k < 512; k++)
                        {
                            long e = U32(mem.Disp + k * 4);
                            if (e < textStart || e >= textEnd || Math.Abs(e - fn.Va) > 0x8000) break;
                            next.Add(e);
                        }
                    else fn.Indirect = true;
                }
                return true;
            }
            if (m[0] == 'j' || m.StartsWith("loop")) { if (Imm(ops[0], out t)) next.Add(t); return false; }

            if (m == "push")
            {
                V v = new V(); int r = Reg(ops[0]);
                if (r >= 0) v = r == 4 ? st.Sp : st.R[r];
                else { var mem = ParseMem(ops[0]); if (mem != null && mem.Base >= 0 && st.R[mem.Base].Kind == K.Stack) st.S.TryGetValue(Slot(st.R[mem.Base], mem.Disp), out v); }
                Push(st, v); return false;
            }
            if (m == "pop") { V v; st.S.TryGetValue(Slot(st.Sp, 0), out v); st.Sp.Off += 4; if (st.Pending > 0) st.Pending--; Write(st, Reg(ops[0]), v); st.R[4] = st.Sp; return false; }
            if (m == "leave") { if (st.R[5].Kind == K.Stack) st.Sp = st.R[5]; V v; st.S.TryGetValue(Slot(st.Sp, 0), out v); st.Sp.Off += 4; Write(st, 5, v); return false; }
            if (ops.Length == 0) { if (m == "cdq") Write(st, 2, new V()); return false; }
            if (m == "cmp" || m == "test") return false;

            int d = Reg(ops[0]);
            if (d < 0) d = SubReg(ops[0]);
            var dmem = d < 0 ? ParseMem(ops[0]) : null;
            if (d == 4)
            {
                if ((m == "sub" || m == "add") && Imm(ops[1], out t)) st.Sp.Off += (int)(m == "sub" ? -t : t);
                else if (m == "and") st.Sp = new V(K.Stack, 0, 1);
                else if (m == "mov" && Reg(ops[1]) >= 0 && st.R[Reg(ops[1])].Kind == K.Stack) st.Sp = st.R[Reg(ops[1])];
                st.R[4] = st.Sp; return false;
            }
            st.R[4] = st.Sp;

            // valor de la fuente para mov / lea
            V src = new V();
            if (m == "mov" && ops.Length == 2)
            {
                int r = Reg(ops[1]);
                if (r >= 0) src = st.R[r];
                else
                {
                    var mem = ParseMem(ops[1]);
                    if (mem != null && mem.Base >= 0 && mem.Index < 0)
                    {
                        var b = st.R[mem.Base];
                        if (b.Kind == K.Stack) st.S.TryGetValue(Slot(b, mem.Disp), out src);
                        else if (b.Kind == K.Info && mem.Disp == PlayerInfoPed) src = new V(K.Leaf);
                        else if (b.Kind == K.This && b.Off == 0 && mem.Disp > 0 && ops[1].StartsWith("dword")) src = new V(K.Field, (int)mem.Disp);
                    }
                }
            }
            else if (m == "lea" && ops.Length == 2)
            {
                var mem = ParseMem(ops[1]);
                if (mem != null && mem.Base >= 0 && mem.Index < 0 && st.R[mem.Base].Kind != K.None)
                { src = st.R[mem.Base]; src.Off += (int)mem.Disp; }
            }
            else if ((m == "add" || m == "sub") && d >= 0 && Imm(ops[1], out t) && st.R[d].Kind != K.None)
            { src = st.R[d]; src.Off += (int)(m == "add" ? t : -t); }

            if (dmem != null)
            {
                if (dmem.Base >= 0 && st.R[dmem.Base].Kind == K.Stack && dmem.Index < 0)
                    st.S[Slot(st.R[dmem.Base], dmem.Disp)] = m == "mov" ? src : new V();
                if (m == "mov" && dmem.Base >= 0 && dmem.Disp == 0 && dmem.Index < 0 && Imm(ops[1], out t) && vtableVas.Contains(t) && st.R[dmem.Base].Kind == K.This && st.R[dmem.Base].Off == 0)
                    fn.VtableWrites[i.Va] = t;
                return false;
            }
            if (m == "xchg" && ops.Length == 2) { int r = Reg(ops[1]); if (d >= 0 && r >= 0) { var a = st.R[d]; var b = st.R[r]; Write(st, d, b); Write(st, r, a); } return false; }
            if (m == "cpuid" || m == "rdtsc") { Write(st, 0, new V()); Write(st, 2, new V()); return false; }
            if (d >= 0) Write(st, d, src);
            return false;
        }

        // ================= analisis =================
        sealed class A { public string Owner, Evidence; public int Conf; }
        sealed class Info { public int Bytes, X87, Indirect, MaxOff; public bool Ecx; public List<long> Direct = new List<long>(); public SortedSet<int> Offs = new SortedSet<int>(); public List<string> Strings = new List<string>(); }

        static Dictionary<string, List<string>> bases = new Dictionary<string, List<string>>();
        static List<string> Anc(string c) { List<string> l; return bases.TryGetValue(c, out l) ? l : new List<string>(); }
        static bool IsA(string c, string b) { return c == b || Anc(c).Contains(b); }
        static string RootMost(ICollection<string> s) { return s.FirstOrDefault(x => s.All(y => IsA(y, x))); }
        static string Derived(ICollection<string> s) { return s.FirstOrDefault(x => s.All(y => IsA(x, y))); }
        static string H(long v) { return "0x" + v.ToString("x8"); }

        static string Str(long va)
        {
            int o = Offset(va); if (o < 0 || (va >= textStart && va < textEnd)) return null;
            int n = 0; while (o + n < image.Length && n < 200 && image[o + n] >= 0x20 && image[o + n] < 0x7F) n++;
            return n >= 5 && o + n < image.Length && image[o + n] == 0 ? Encoding.ASCII.GetString(image, o, n) : null;
        }

        public static int Main(string[] args)
        {
            if (args.Length < 3) { Console.Error.WriteLine("uso: ClassAnalysis <raiz ReIV> <GTAIV.exe> <capstone.dll> [salida]"); return 2; }
            string root = args[0], map = Path.Combine(root, "docs", "MemoryMap"), outDir = args.Length > 3 ? args[3] : map;
            if (LoadLibrary(args[2]) == IntPtr.Zero) throw new InvalidOperationException("No se pudo cargar capstone.dll (x64).");
            LoadImage(args[1]);
            if (cs_open(3, 1 << 2, out cs) != 0) throw new InvalidOperationException("cs_open");
            codeBuffer = Marshal.AllocHGlobal(16);

            // ---- clases, vtables, ranuras ----
            foreach (var r in Csv.Read(Path.Combine(map, "classes.csv")))
                bases[r.Get("name")] = r.Get("bases").Split(new[] { ';' }, StringSplitOptions.RemoveEmptyEntries).ToList();
            foreach (var r in Csv.Read(Path.Combine(map, "vtables.csv"))) vtableVas.Add(Csv.Hex(r.Get("va")));
            var vtOwner = new Dictionary<long, string>(); var primary = new HashSet<long>();
            foreach (var r in Csv.Read(Path.Combine(map, "vtables.csv")))
            { vtOwner[Csv.Hex(r.Get("va"))] = r.Get("owner"); if (r.Get("object_offset") == "0") primary.Add(Csv.Hex(r.Get("va"))); }
            var slotOwners = new Dictionary<long, HashSet<string>>(); var secondaryOnly = new Dictionary<long, bool>();
            var classSlots = new Dictionary<string, List<long>>();
            foreach (var r in Csv.Read(Path.Combine(map, "virtual_slots.csv")))
            {
                long f = Csv.Hex(r.Get("function_va")), vt = Csv.Hex(r.Get("vtable_va")); string c = r.Get("owner");
                HashSet<string> s; if (!slotOwners.TryGetValue(f, out s)) { slotOwners[f] = s = new HashSet<string>(); secondaryOnly[f] = true; }
                s.Add(c); if (primary.Contains(vt)) { secondaryOnly[f] = false; List<long> l; if (!classSlots.TryGetValue(c, out l)) classSlots[c] = l = new List<long>(); l.Add(f); }
            }

            // ---- universo de funciones ----
            var rejected = new HashSet<long>();
            foreach (var r in Csv.Read(Path.Combine(map, "catalog_validation.csv"))) if (r.Get("verdict") == "rechazada") rejected.Add(Csv.Hex(r.Get("va")));
            foreach (var r in Csv.Read(Path.Combine(map, "catalog_review.csv")))
                if (r.Get("verdict") == "rechazada") rejected.Add(Csv.Hex(r.Get("va"))); else rejected.Remove(Csv.Hex(r.Get("va")));
            var owners = new Dictionary<long, string>();
            foreach (var r in Csv.Read(Path.Combine(map, "function_classification.csv")))
            {
                long va = Csv.Hex(r.Get("va"));
                if (r.Get("section") != ".text" || r.Get("counted") != "1" || rejected.Contains(va)) continue;
                starts.Add(va); owners[va] = r.Get("owners");
            }
            var prov = new Dictionary<long, string>();
            foreach (var r in Csv.Read(Path.Combine(map, "ProvenanceClasses.csv"))) prov[Csv.Hex(r.Get("va"))] = r.Get("group");
            var unknown = new HashSet<long>(starts.Where(v => prov.ContainsKey(v) && prov[v] == "sin_identificar" && owners[v].Length == 0));
            Console.WriteLine("funciones " + starts.Count + " desconocidas " + unknown.Count);

            // ---- desensamblado y this ----
            var info = new Dictionary<long, Info>();
            int done = 0;
            foreach (var va in starts.OrderBy(v => v))
            {
                var fn = Analyze(va); fns[va] = fn;
                var x = new Info { Bytes = fn.Bytes, Offs = fn.Offsets, Ecx = fn.UsesEcx, MaxOff = fn.Offsets.Count > 0 ? fn.Offsets.Max : 0 };
                foreach (var a in fn.Code)
                {
                    var i = Decode(a); long t;
                    if (i.M[0] == 'f') x.X87++;
                    if (i.M == "call") { if (i.Ops.Length == 1 && Imm(i.Ops[0], out t)) x.Direct.Add(t); else x.Indirect++; }
                    if (i.M == "push" || i.M == "mov")
                        foreach (var op in i.Ops)
                            if (Imm(op, out t) && t > textEnd) { var s = Str(t); if (s != null && s.Contains("::")) x.Strings.Add(s); }
                }
                info[va] = x;
                if (++done % 10000 == 0) Console.WriteLine(done);
            }

            // ---- asignacion ----
            var asg = new Dictionary<long, A>(); var shared = new HashSet<long>();
            Func<long, bool> usable = f => starts.Contains(f) && !(prov.ContainsKey(f) && (prov[f] == "crt" || prov[f] == "generado"));
            foreach (var kv in slotOwners)
            {
                if (!starts.Contains(kv.Key) || (prov.ContainsKey(kv.Key) && prov[kv.Key] == "crt")) continue;
                var o = RootMost(kv.Value);
                if (o == null) { shared.Add(kv.Key); continue; }
                asg[kv.Key] = new A { Owner = o, Conf = secondaryOnly[kv.Key] ? 2 : 3, Evidence = "vtable" };
            }
            foreach (var kv in fns)
            {
                if (asg.ContainsKey(kv.Key) || shared.Contains(kv.Key) || !usable(kv.Key) || kv.Value.VtableWrites.Count == 0) continue;
                var written = kv.Value.VtableWrites.Values.Where(v => primary.Contains(v)).Select(v => vtOwner[v]).Distinct().ToList();
                var o = written.Count > 0 ? Derived(written) : null;
                if (o != null) asg[kv.Key] = new A { Owner = o, Conf = 3, Evidence = "ctor_dtor" };
            }
            var previous = new Dictionary<long, HashSet<string>>(); var reconstructed = new HashSet<long>();
            foreach (var r in Csv.Read(Path.Combine(root, "docs", "hooks.csv")))
            {
                long va = Csv.Hex(r.Get("address")); if (r.Get("reversed") == "1") reconstructed.Add(va);
                if (!bases.ContainsKey(r.Get("class"))) continue;
                HashSet<string> s; if (!previous.TryGetValue(va, out s)) previous[va] = s = new HashSet<string>(); s.Add(r.Get("class"));
            }
            foreach (var r in Csv.Read(Path.Combine(map, "inventory_cped.csv")))
                if (r.Get("status") == "confirmado") { long va = Csv.Hex(r.Get("va")); HashSet<string> s; if (!previous.TryGetValue(va, out s)) previous[va] = s = new HashSet<string>(); s.Add(r.Get("class")); }
            foreach (var kv in previous)
            {
                var o = RootMost(kv.Value);
                if (o != null && starts.Contains(kv.Key) && !asg.ContainsKey(kv.Key) && !shared.Contains(kv.Key)) asg[kv.Key] = new A { Owner = o, Conf = 3, Evidence = "registro_previo" };
            }
            foreach (var kv in info)
            {
                if (asg.ContainsKey(kv.Key) || shared.Contains(kv.Key) || !usable(kv.Key)) continue;
                var named = kv.Value.Strings.Select(s => Regex.Match(s, @"^([A-Za-z_][\w:]*?)::~?\w+(\(|$|:| -)")).Where(m => m.Success && bases.ContainsKey(m.Groups[1].Value)).Select(m => m.Groups[1].Value).Distinct().ToList();
                if (named.Count == 1) asg[kv.Key] = new A { Owner = named[0], Conf = 1, Evidence = "cadena" };
            }

            var size = new Dictionary<string, long>(); var named2 = new Dictionary<string, int>();
            foreach (var r in Csv.Read(Path.Combine(map, "layouts.csv")))
            {
                if (r.Get("kind") == "size") { long v = Csv.Hex(r.Get("exe")); if (v > 0) size[r.Get("class")] = v; }
                else if (r.Get("kind") != "base" && r.Get("member").Length > 0 && r.Get("status") != "solo_sdk" && r.Get("status") != "contradiccion")
                { int n; named2.TryGetValue(r.Get("class"), out n); named2[r.Get("class")] = n + 1; }
            }

            // propagacion de this por llamadas directas
            var thisCalls = new Dictionary<long, List<long>>(); var otherSites = new Dictionary<long, int>();
            foreach (var kv in fns)
                foreach (var c in kv.Value.Calls.Values)
                {
                    if (!starts.Contains(c.Target)) continue;
                    if (c.Ecx.Kind == K.This && c.Ecx.Off == 0) { List<long> l; if (!thisCalls.TryGetValue(c.Target, out l)) thisCalls[c.Target] = l = new List<long>(); l.Add(kv.Key); }
                    else { int n; otherSites.TryGetValue(c.Target, out n); otherSites[c.Target] = n + 1; }
                }
            bool grew = true; var forwards = new HashSet<long>(info.Where(k => k.Value.Ecx).Select(k => k.Key));
            while (grew)
            {
                grew = false;
                foreach (var kv in fns)
                    if (!forwards.Contains(kv.Key) && kv.Value.Calls.Values.Any(c => c.Implicit && c.Ecx.Kind == K.This && forwards.Contains(c.Target))) { forwards.Add(kv.Key); grew = true; }
            }
            var conflicts = new HashSet<long>();
            for (int round = 1; round <= 6; round++)
            {
                var add = new Dictionary<long, A>();
                foreach (var kv in thisCalls)
                {
                    long f = kv.Key;
                    if (asg.ContainsKey(f) || shared.Contains(f) || !usable(f) || !forwards.Contains(f)) continue;
                    var callers = kv.Value.Where(asg.ContainsKey).Distinct().ToList(); if (callers.Count == 0) continue;
                    var classes = callers.Select(c => asg[c].Owner).Distinct().ToList();
                    IEnumerable<string> common = new[] { classes[0] }.Concat(Anc(classes[0]));
                    foreach (var c in classes) common = common.Where(b => IsA(c, b)).ToList();
                    var o = common.OrderByDescending(b => Anc(b).Count).FirstOrDefault();
                    long sz;
                    if (o == null || (size.TryGetValue(o, out sz) && info[f].MaxOff >= sz)) { conflicts.Add(f); continue; }
                    int other; otherSites.TryGetValue(f, out other);
                    bool media = callers.Count >= 2 && callers.All(c => asg[c].Conf >= 2) && classes.Contains(o) && other <= kv.Value.Count && info[f].Bytes > 16;
                    add[f] = new A { Owner = o, Conf = media ? 2 : 1, Evidence = "this_llamada" + (round > 1 ? "_r" + round : "") };
                }
                if (add.Count == 0) break;
                foreach (var kv in add) asg[kv.Key] = kv.Value;
                Console.WriteLine("ronda " + round + " +" + add.Count);
            }

            // ---- metricas por clase ----
            var own = asg.GroupBy(k => k.Value.Owner).ToDictionary(g => g.Key, g => g.Select(k => k.Key).OrderBy(v => v).ToList());
            var children = new Dictionary<string, int>();
            foreach (var c in bases) foreach (var b in c.Value) { int n; children.TryGetValue(b, out n); children[b] = n + 1; }
            var cols = new[] { "class", "bases", "virtual_own", "nonvirtual_own", "high", "medium", "low", "reconstructed", "bytes", "x87", "external_calls", "indirect_calls", "this_offsets", "named_fields", "size", "slots", "slots_resolved", "pending_base_bytes", "derived", "functions" };
            var rows = new List<Dictionary<string, object>>();
            foreach (var c in bases.Keys)
            {
                List<long> l; if (!own.TryGetValue(c, out l)) l = new List<long>();
                List<long> sl; if (!classSlots.TryGetValue(c, out sl)) sl = new List<long>();
                var d = new Dictionary<string, object>();
                d["class"] = c; d["bases"] = string.Join(";", Anc(c));
                int virt = l.Count(slotOwners.ContainsKey);
                d["virtual_own"] = virt; d["nonvirtual_own"] = l.Count - virt;
                d["high"] = l.Count(f => asg[f].Conf == 3); d["medium"] = l.Count(f => asg[f].Conf == 2); d["low"] = l.Count(f => asg[f].Conf == 1);
                d["reconstructed"] = l.Count(reconstructed.Contains);
                d["bytes"] = l.Sum(f => info[f].Bytes); d["x87"] = l.Sum(f => info[f].X87);
                d["external_calls"] = l.Sum(f => info[f].Direct.Count(t => !asg.ContainsKey(t) || !IsA(c, asg[t].Owner)));
                d["indirect_calls"] = l.Sum(f => info[f].Indirect);
                var offs = new SortedSet<int>(); foreach (var f in l) if (asg[f].Conf >= 2) offs.UnionWith(info[f].Offs); offs.Remove(0);
                d["this_offsets"] = offs.Count;
                int nf; named2.TryGetValue(c, out nf); d["named_fields"] = nf;
                long sz; d["size"] = size.TryGetValue(c, out sz) ? "0x" + sz.ToString("X") : "";
                d["slots"] = sl.Count; d["slots_resolved"] = sl.Count(asg.ContainsKey);
                d["pending_base_bytes"] = Anc(c).Sum(b => own.ContainsKey(b) ? own[b].Where(f => !reconstructed.Contains(f) && slotOwners.ContainsKey(f)).Sum(f => info[f].Bytes) : 0);
                int ch; children.TryGetValue(c, out ch); d["derived"] = ch;
                d["functions"] = string.Join(" ", l.Select(f => H(f) + ":" + "?BMA"[asg[f].Conf] + ":" + asg[f].Evidence + (slotOwners.ContainsKey(f) ? ":v" : "")));
                rows.Add(d);
            }
            Func<Dictionary<string, object>, string, int> N = (d, k) => (int)d[k];
            Csv.Write(Path.Combine(outDir, "class_analysis.csv"), cols,
                rows.OrderBy(d => (string)d["class"], StringComparer.Ordinal).Select(d => (IList<string>)cols.Select(k => Convert.ToString(d[k])).ToList()));

            // ---- objetivos ----
            var cost = new Dictionary<string, int>(); var perBase = new Dictionary<string, int>(); var targets = new List<Dictionary<string, object>>();
            var candidates = rows.Where(d =>
            {
                var c = (string)d["class"]; int n = N(d, "virtual_own") + N(d, "nonvirtual_own");
                if (c.Contains("<") || n < 3 || n > 25 || N(d, "reconstructed") > 0 || N(d, "bytes") < 150 || N(d, "bytes") > 2500 || N(d, "slots") == 0) return false;
                if (N(d, "slots_resolved") < 0.9 * N(d, "slots") || N(d, "high") < 0.7 * n) return false;
                cost[c] = N(d, "bytes") + 25 * N(d, "x87") + 20 * (N(d, "external_calls") + N(d, "indirect_calls")) + N(d, "pending_base_bytes") / 4
                    - 10 * Math.Min(10, N(d, "named_fields")) - 15 * Math.Min(10, N(d, "derived"));
                return true;
            }).OrderBy(d => cost[(string)d["class"]]).ThenBy(d => (string)d["class"], StringComparer.Ordinal).ToList();
            foreach (var d in candidates)
            {
                var b = Anc((string)d["class"]).FirstOrDefault() ?? "(sin base)";
                int n; perBase.TryGetValue(b, out n); if (n >= 2) continue; perBase[b] = n + 1;
                targets.Add(d); if (targets.Count == 30) break;
            }
            var tcols = new[] { "rank", "class", "base", "virtual_own", "nonvirtual_own", "high", "bytes", "x87", "external_calls", "indirect_calls", "this_offsets", "named_fields", "slots", "slots_resolved", "pending_base_bytes", "derived", "siblings_candidates", "score" };
            var trows = targets.Select((d, i) =>
            {
                var b = Anc((string)d["class"]).FirstOrDefault() ?? "";
                d["rank"] = i + 1; d["base"] = b; d["score"] = cost[(string)d["class"]];
                d["siblings_candidates"] = candidates.Count(o => (Anc((string)o["class"]).FirstOrDefault() ?? "") == b) - 1;
                return (IList<string>)tcols.Select(k => Convert.ToString(d[k])).ToList();
            }).ToList();
            Csv.Write(Path.Combine(outDir, "class_targets.csv"), tcols, trows);

            // ---- informe ----
            var newly = unknown.Where(asg.ContainsKey).ToList();
            Func<int, int> conf = k => newly.Count(f => asg[f].Conf == k);
            var md = new StringBuilder();
            md.Append("# Analisis de funciones por clase\n\n[Mapa de memoria](README.md)\n\n> Generado por `tools/ReIV.Tools/ClassAnalysis.cs` sobre el EXE canonico `" + ExeSha + "`. Solo analisis estatico. No editar a mano.\n\n");
            md.Append("## Cuanto de lo desconocido se identifico\n\n\"Desconocida\" = `sin_identificar` en ProvenanceClasses.csv y sin propietario en function_classification.csv. Asignar clase no da nombre ni semantica.\n\n| Medida | Funciones |\n| --- | ---: |\n");
            md.Append("| Desconocidas de partida | " + unknown.Count + " |\n| Asignadas a una clase | " + newly.Count + " (" + (100.0 * newly.Count / unknown.Count).ToString("0.0", CultureInfo.InvariantCulture) + " %) |\n");
            md.Append("| - confianza alta | " + conf(3) + " |\n| - confianza media | " + conf(2) + " |\n| - confianza baja | " + conf(1) + " |\n| Siguen sin clase | " + (unknown.Count - newly.Count) + " |\n");
            md.Append("| Compartidas entre jerarquias sin base comun (no asignadas) | " + shared.Count + " |\n| Con llamadores incompatibles o mayores que la clase (no asignadas) | " + conflicts.Count(f => !asg.ContainsKey(f)) + " |\n\n");
            md.Append("Total asignadas (incluidas las que ya tenian propietario): " + asg.Count + " de " + starts.Count + "; clases con alguna funcion propia: " + own.Count + " de " + bases.Count + ".\n\n## Por evidencia\n\n| Evidencia | Alta | Media | Baja | De ellas desconocidas |\n| --- | ---: | ---: | ---: | ---: |\n");
            foreach (var g in asg.GroupBy(k => Regex.Replace(k.Value.Evidence, @"_r\d+$", "")).OrderByDescending(g => g.Count()))
                md.Append("| " + g.Key + " | " + g.Count(k => k.Value.Conf == 3) + " | " + g.Count(k => k.Value.Conf == 2) + " | " + g.Count(k => k.Value.Conf == 1) + " | " + g.Count(k => unknown.Contains(k.Key)) + " |\n");
            md.Append("\n## Criterios\n\n- **Alta**: ranura de vtable primaria (la clase mas base que la contiene segun RTTI); escritura de vtable en `[this+0]` (la mas derivada de las escritas); registro previo (hooks.csv, inventario CPed confirmado).\n- **Media**: ranura solo en vtable secundaria; o llamada directa con `ECX=this` desde 2 o mas funciones ya asignadas (alta/media) de la misma cadena, mayor de 16 bytes y sin predominio de otros llamadores.\n- **Baja**: un solo llamador, llamadores de clases hermanas (se asigna la base comun), propagacion desde baja o cadena `Clase::`. Puede ser un metodo de un miembro en el desplazamiento 0.\n- Una funcion plegada por el enlazador puede pertenecer a varias clases; se asigna solo si hay una base comun en las vtables.\n- Metodos estaticos y funciones que no reciben this no se detectan con este metodo.\n- Complejidad: bytes de instrucciones alcanzadas, instrucciones x87, llamadas directas fuera de la clase y sus bases, e indirectas.\n\n");
            md.Append("## Clases objetivo\n\nFiltro: sin plantillas, 3-25 funciones propias, 150-2500 bytes, ninguna reconstruida, 90 % de ranuras con clase y 70 % de funciones en alta; maximo 2 por base inmediata. Puntuacion (menor es mejor) = bytes + 25*x87 + 20*llamadas + bytes pendientes de bases/4 - campos - derivadas. Datos en [class_targets.csv](class_targets.csv); detalle de todas las clases (incluidas las direcciones) en [class_analysis.csv](class_analysis.csv).\n\n| # | Clase | Base | V / no V | Alta | Bytes | x87 | Llamadas | Campos this / nombrados | Bases pend. (B) | Derivadas | Hermanas aptas |\n| ---: | --- | --- | --- | ---: | ---: | ---: | ---: | --- | ---: | ---: | ---: |\n");
            foreach (var d in targets)
                md.Append("| " + d["rank"] + " | " + d["class"] + " | " + d["base"] + " | " + d["virtual_own"] + " / " + d["nonvirtual_own"] + " | " + d["high"] + " | " + d["bytes"] + " | " + d["x87"] + " | " + (N(d, "external_calls") + N(d, "indirect_calls")) + " | " + d["this_offsets"] + " / " + d["named_fields"] + " | " + d["pending_base_bytes"] + " | " + d["derived"] + " | " + d["siblings_candidates"] + " |\n");
            md.Append("\n## 30 clases con mas funciones propias\n\n| Clase | V / no V | Alta | Media | Baja | Reconstruidas | Bytes | x87 | Llamadas ext. | Campos this |\n| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |\n");
            foreach (var d in rows.OrderByDescending(d => N(d, "virtual_own") + N(d, "nonvirtual_own")).Take(30))
                md.Append("| " + ((string)d["class"]).Replace("|", "\\|") + " | " + d["virtual_own"] + " / " + d["nonvirtual_own"] + " | " + d["high"] + " | " + d["medium"] + " | " + d["low"] + " | " + d["reconstructed"] + " | " + d["bytes"] + " | " + d["x87"] + " | " + d["external_calls"] + " | " + d["this_offsets"] + " |\n");
            Repo.WriteText(Path.Combine(outDir, "ClassAnalysis.md"), md.ToString());
            Console.WriteLine(md.ToString().Substring(0, md.ToString().IndexOf("## Criterios")));
            foreach (var t in trows) Console.WriteLine(string.Join(" ", t));
            return 0;
        }
    }
}
