// Campos de CEntity, CDynamicEntity, CPhysical, CPed y CPlayerPed a partir de los accesos a
// [this+off] del EXE, con propagacion interprocedural de `this` (registros, pila y subobjetos).
// Solo lee. Genera fields_cped.csv (un campo por fila) y fields_cped_gaps.csv no: los huecos van
// como filas status=hueco. Compilacion independiente (capstone.dll x64, /platform:x64):
//   csc /platform:x64 /r:System.Web.Extensions.dll ClassFields.cs Csv.cs
//   ClassFields.exe <raiz ReIV> <GTAIV.exe> <capstone.dll> <carpeta de salida> [--dump clase off]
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
    static class ClassFields
    {
        const string ExeSha = "ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c";
        static readonly string[] Five = { "CPlayerPed", "CPed", "CPhysical", "CDynamicEntity", "CEntity" };
        static readonly Dictionary<string, long> Limit = new Dictionary<string, long> { { "CEntity", 0x70 }, { "CDynamicEntity", 0x110 }, { "CPhysical", 0x210 }, { "CPed", 0xF00 }, { "CPlayerPed", 0xF00 } };
        static long BaseOf(string c) { return c == "CEntity" ? 0 : c == "CDynamicEntity" ? 0x70 : c == "CPhysical" ? 0x110 : c == "CPed" ? 0x210 : 0xF00; }
        static string ClassAt(long off) { return off < 0x70 ? "CEntity" : off < 0x110 ? "CDynamicEntity" : off < 0x210 ? "CPhysical" : "CPed"; }

        // ---------------- EXE ----------------
        [DllImport("kernel32", CharSet = CharSet.Unicode)] static extern IntPtr LoadLibrary(string path);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern int cs_open(int arch, int mode, out IntPtr handle);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern IntPtr cs_disasm(IntPtr handle, IntPtr code, IntPtr size, ulong address, IntPtr count, out IntPtr insn);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern void cs_free(IntPtr insn, IntPtr count);

        sealed class Ins { public long Va; public int Size; public string M; public string[] Ops; }
        static byte[] image; static long textStart, textEnd;
        static readonly List<long[]> sections = new List<long[]>();
        static IntPtr cs, buffer;
        static readonly Dictionary<long, Ins> cache = new Dictionary<long, Ins>();

        static int Offset(long va) { foreach (var s in sections) if (va >= s[0] && va < s[0] + s[3]) return (int)(va - s[0] + s[2]); return -1; }

        static void LoadImage(string exe)
        {
            image = File.ReadAllBytes(exe);
            string sha; using (var h = SHA256.Create()) sha = BitConverter.ToString(h.ComputeHash(image)).Replace("-", "").ToLowerInvariant();
            if (sha != ExeSha) throw new InvalidOperationException("SHA-256 distinto del binario de referencia: " + sha);
            int pe = BitConverter.ToInt32(image, 0x3C), count = BitConverter.ToUInt16(image, pe + 6), optional = BitConverter.ToUInt16(image, pe + 20);
            long imageBase = BitConverter.ToUInt32(image, pe + 52);
            for (int i = 0; i < count; i++)
            {
                int h = pe + 24 + optional + i * 40;
                long vsize = BitConverter.ToUInt32(image, h + 8), va = imageBase + BitConverter.ToUInt32(image, h + 12), raw = BitConverter.ToUInt32(image, h + 16), ptr = BitConverter.ToUInt32(image, h + 20);
                sections.Add(new[] { va, vsize, ptr, raw });
                if (Encoding.ASCII.GetString(image, h, 8).TrimEnd('\0') == ".text") { textStart = va; textEnd = va + Math.Min(vsize, raw); }
            }
        }

        static Ins Decode(long va)
        {
            Ins ins;
            if (cache.TryGetValue(va, out ins)) return ins;
            if (va >= textStart && va < textEnd)
            {
                int off = Offset(va);
                Marshal.Copy(image, off, buffer, Math.Min(16, image.Length - off));
                IntPtr p;
                if ((long)cs_disasm(cs, buffer, (IntPtr)16, (ulong)va, (IntPtr)1, out p) == 1)
                {
                    string m = Marshal.PtrToStringAnsi(p + 42), o = Marshal.PtrToStringAnsi(p + 74);
                    ins = new Ins { Va = va, Size = (ushort)Marshal.ReadInt16(p, 16), M = m, Ops = o.Length == 0 ? new string[0] : o.Split(new[] { ", " }, StringSplitOptions.None) };
                    cs_free(p, (IntPtr)1);
                }
            }
            cache[va] = ins;
            return ins;
        }

        static long Num(string s)
        {
            bool neg = s.StartsWith("-"); if (neg) s = s.Substring(1);
            long v;
            bool ok = s.StartsWith("0x", StringComparison.OrdinalIgnoreCase) ? long.TryParse(s.Substring(2), NumberStyles.HexNumber, null, out v) : long.TryParse(s, out v);
            return !ok ? long.MinValue : neg ? -v : v;
        }

        static readonly string[] Regs = { "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi" };
        static int Reg(string s) { return Array.IndexOf(Regs, s); }
        static int AnyReg(string s)
        {
            int r = Reg(s); if (r >= 0) return r;
            switch (s) { case "al": case "ah": case "ax": return 0; case "cl": case "ch": case "cx": return 1; case "dl": case "dh": case "dx": return 2; case "bl": case "bh": case "bx": return 3; case "si": return 6; case "di": return 7; case "bp": return 5; case "sp": return 4; default: return -1; }
        }
        sealed class Mem { public int Base = -1, Index = -1, Scale = 1, Width; public long Disp; public bool Seg; }
        static readonly Regex MemRx = new Regex(@"^(?:(byte|word|dword|qword|xword|tbyte|xmmword) ptr )?(?:([a-z]s):)?\[(.*)\]$", RegexOptions.Compiled);
        static Mem ParseMem(string op)
        {
            if (op.IndexOf('[') < 0) return null;
            var m = MemRx.Match(op); if (!m.Success) return null;
            var w = m.Groups[1].Value;
            var mem = new Mem { Seg = m.Groups[2].Value == "fs" || m.Groups[2].Value == "gs", Width = w == "byte" ? 1 : w == "word" ? 2 : w == "dword" ? 4 : w == "qword" ? 8 : w == "xmmword" ? 16 : 0 };
            long sign = 1;
            foreach (var part in m.Groups[3].Value.Split(' '))
            {
                if (part == "+") sign = 1; else if (part == "-") sign = -1;
                else if (part.Contains("*")) { var x = part.Split('*'); mem.Index = Reg(x[0]); mem.Scale = (int)Num(x[1]); }
                else if (Reg(part) >= 0) { if (mem.Base < 0) mem.Base = Reg(part); else mem.Index = Reg(part); }
                else { long v = Num(part); if (v != long.MinValue) mem.Disp += sign * v; }
            }
            return mem;
        }

        // ---------------- valores ----------------
        enum K : byte { None, This, Sp, Asp, Vt, Vfn, Fld, Const, Obj }
        struct V
        {
            public K Kind; public long N; public int Aux;
            public V(K k, long n) { Kind = k; N = n; Aux = 0; }
            public bool Same(V o) { return Kind == o.Kind && N == o.N && Aux == o.Aux; }
        }
        static bool IsStack(V v) { return v.Kind == K.Sp || v.Kind == K.Asp; }
        static long Key(V v) { return ((long)(v.Kind == K.Asp ? 1 : 0) << 40) + v.N + 0x100000; }

        sealed class State
        {
            public V[] R = new V[8]; public Dictionary<long, V> S = new Dictionary<long, V>(); public int Pushed;
            public State Clone() { return new State { R = (V[])R.Clone(), S = new Dictionary<long, V>(S), Pushed = Pushed }; }
            public bool Meet(State o)
            {
                bool changed = false;
                for (int i = 0; i < 8; i++) if (R[i].Kind != K.None && !R[i].Same(o.R[i])) { R[i] = new V(); changed = true; }
                foreach (var k in S.Keys.ToList()) { V v; if (!o.S.TryGetValue(k, out v) || !v.Same(S[k])) { S.Remove(k); changed = true; } }
                return changed;
            }
            public bool HasThis() { return R.Any(v => v.Kind == K.This) || S.Values.Any(v => v.Kind == K.This); }
        }

        // ---------------- evidencia ----------------
        sealed class Acc
        {
            public long Off, Va, Fn; public int Width; public bool Read, Write, Float, Signed, Unsigned, Int, Addr, Indexed, Direct, Bulk;
            public string Root, How; public long Mask;
        }
        static readonly Dictionary<string, Acc> accesses = new Dictionary<string, Acc>();
        static readonly Dictionary<long, SortedSet<string>> types = new Dictionary<long, SortedSet<string>>();   // off -> evidencia de tipo
        static int outOfBounds;

        static void Type(Ctx c, long off, string t) { if (off < 0 || off >= Limit[c.Root]) return; SortedSet<string> s; if (!types.TryGetValue(off, out s)) types[off] = s = new SortedSet<string>(); s.Add(t); }

        sealed class Ctx { public string Root, Vt; public int Depth; public long Fn; }

        // Clase mas baja que alcanza cada funcion (1a pasada): una funcion compartida con un vehiculo o un
        // edificio no puede aportar campos por encima de esa clase.
        static readonly Dictionary<long, string> reach = new Dictionary<long, string>();
        static Dictionary<long, string> lowest;
        static string Lower(string a, string b) { return Limit[a] <= Limit[b] ? a : b; }
        static void Reach(long f, string c) { string o; reach[f] = reach.TryGetValue(f, out o) ? Lower(o, c) : c; }

        // Metodo generico que bifurca por el tipo de entidad (bits 6..9 de +0x28): sus ramas son de otras clases.
        static readonly Dictionary<long, bool> typeSwitch = new Dictionary<long, bool>();
        static bool TypeSwitch(long f)
        {
            bool v; if (typeSwitch.TryGetValue(f, out v)) return v;
            long a = f; bool load = false, shift = false;
            for (int n = 0; n < 60; n++)
            {
                var i = Decode(a); if (i == null || i.M == "int3") break;
                if (i.M == "mov" && i.Ops.Length == 2 && i.Ops[1].EndsWith("+ 0x28]")) load = true;
                if (load && i.M == "shr" && i.Ops.Length == 2 && i.Ops[1] == "6") shift = true;
                if (shift && i.M == "and" && i.Ops.Length == 2 && i.Ops[1] == "0xf") { v = true; break; }
                a += i.Size;
            }
            return typeSwitch[f] = v;
        }

        static Acc Record(Ctx c, long off, long va, int width)
        {
            if (off < 0) return null;
            if (off >= Limit[c.Root]) { outOfBounds++; return null; }
            var key = c.Root + "|" + off + "|" + va + "|" + width;
            Acc a;
            if (!accesses.TryGetValue(key, out a)) accesses[key] = a = new Acc { Off = off, Va = va, Fn = c.Fn, Width = width, Root = c.Root };
            if (c.Depth == 0) a.Direct = true;
            return a;
        }

        static readonly Dictionary<long, string> vtableOwner = new Dictionary<long, string>();
        static readonly Dictionary<string, Dictionary<int, long>> vslots = new Dictionary<string, Dictionary<int, long>>();
        static readonly Dictionary<long, string> ctorClass = new Dictionary<long, string>();     // funcion que escribe la vtable de X
        static readonly Dictionary<long, string> uniqueMethod = new Dictionary<long, string>();  // metodo virtual de una sola jerarquia ajena
        static HashSet<string> family;
        static readonly Dictionary<long, int> retn = new Dictionary<long, int>();
        static readonly HashSet<string> visited = new HashSet<string>();

        // La funcion lee ecx como this antes de pisarlo.
        static bool UsesEcx(long a)
        {
            for (int n = 0; n < 40; n++)
            {
                var i = Decode(a); if (i == null || i.M == "ret" || i.M == "int3" || i.M == "call" || i.M[0] == 'j') return false;
                foreach (var op in i.Ops) { var m = ParseMem(op); if (m != null && m.Base == 1) return true; }
                if (i.Ops.Length == 2 && i.Ops[1] == "ecx" && i.M == "mov" && Reg(i.Ops[0]) >= 0) return true;
                if (i.Ops.Length >= 1 && AnyReg(i.Ops[0]) == 1 && i.M != "push" && i.M != "cmp" && i.M != "test") return false;
                a += i.Size;
            }
            return false;
        }

        // Bytes de argumentos que limpia la funcion (ret N); -1 si no se sabe.
        static int RetN(long entry, int depth)
        {
            int v; if (retn.TryGetValue(entry, out v)) return v;
            retn[entry] = -1;
            var work = new Stack<long>(); var seen = new HashSet<long>(); work.Push(entry); int budget = 6000, result = -1;
            while (work.Count > 0 && budget > 0 && result < 0)
            {
                long a = work.Pop();
                while (budget-- > 0 && seen.Add(a))
                {
                    var i = Decode(a); if (i == null || i.M == "int3") break;
                    if (i.M == "ret") { result = i.Ops.Length == 1 ? (int)Num(i.Ops[0]) : 0; break; }
                    if (i.M[0] == 'j')
                    {
                        long t = i.Ops.Length == 1 ? Num(i.Ops[0]) : long.MinValue;
                        if (i.M == "jmp") { if (t == long.MinValue) break; a = t; continue; }
                        if (t != long.MinValue) work.Push(t);
                    }
                    a += i.Size;
                }
            }
            return retn[entry] = result;
        }

        static void Analyze(long entry, State init, Ctx ctx)
        {
            var states = new Dictionary<long, State> { { entry, init } };
            var work = new Stack<long>(); work.Push(entry); int budget = ctx.Depth == 0 ? 60000 : 20000;
            while (work.Count > 0 && budget > 0)
            {
                long a = work.Pop(); var st = states[a].Clone();
                while (budget-- > 0)
                {
                    var i = Decode(a); if (i == null || i.M == "int3" || i.M == "ret") break;
                    long next = a + i.Size;
                    if (!Step(i, st, ctx, states, work)) break;
                    a = next;
                    State old;
                    if (states.TryGetValue(a, out old)) { if (old.Meet(st)) work.Push(a); break; }
                }
            }
        }

        static void Flow(Dictionary<long, State> states, Stack<long> work, long target, State st)
        {
            State old;
            if (!states.TryGetValue(target, out old)) { states[target] = st.Clone(); work.Push(target); }
            else if (old.Meet(st)) work.Push(target);
        }

        static readonly List<long> starts = new List<long>();
        static bool IsStart(long va) { return starts.BinarySearch(va) >= 0; }

        static V Value(State st, string op)
        {
            int r = Reg(op); if (r >= 0) return st.R[r];
            long n = Num(op); if (n != long.MinValue) return new V(K.Const, n);
            var m = ParseMem(op);
            if (m == null || m.Seg || m.Base < 0 || m.Index >= 0) return new V();
            var b = st.R[m.Base];
            if (IsStack(b)) { V v; return st.S.TryGetValue(Key(new V(b.Kind, b.N + m.Disp)), out v) ? v : new V(); }
            if (m.Width != 4) return new V();
            if (b.Kind == K.This) { long off = b.N + m.Disp; return off == 0 ? new V(K.Vt, 0) : new V(K.Fld, off); }
            if (b.Kind == K.Vt) return new V(K.Vfn, m.Disp);
            return new V();
        }

        static void Push(State st, V v)
        {
            st.Pushed += 4;
            if (IsStack(st.R[4])) { st.R[4] = new V(st.R[4].Kind, st.R[4].N - 4); st.S[Key(st.R[4])] = v; }
        }

        static void Call(Ins i, State st, Ctx ctx, long target, bool tail)
        {
            var ecx = st.R[1];
            int clean = -1; V result = new V();
            if (target == long.MinValue)
            {
                var v = Value(st, i.Ops[0]);
                if (v.Kind == K.Vfn) { Dictionary<int, long> t; long f; if (vslots.TryGetValue(ctx.Vt, out t) && t.TryGetValue((int)v.N / 4, out f) && ecx.Kind == K.This && ecx.N == 0) target = f; }
                var mem = ParseMem(i.Ops[0]);
                if (mem != null && mem.Base >= 0 && st.R[mem.Base].Kind == K.Fld && st.R[mem.Base].Aux == 0) Type(ctx, st.R[mem.Base].N, "objeto_polimorfico(llamada virtual)");
            }
            if (ecx.Kind == K.Fld && ecx.Aux == 0 && target != long.MinValue && UsesEcx(target))
            {
                Type(ctx, ecx.N, "puntero(this de llamada)");
                string cls; if (target != long.MinValue && (uniqueMethod.TryGetValue(target, out cls))) Type(ctx, ecx.N, "puntero a " + cls + "? (metodo en su vtable)");
            }
            if (target != long.MinValue && target >= textStart && target < textEnd)
            {
                clean = RetN(target, 0);
                string cls;
                if (ctorClass.TryGetValue(target, out cls))
                {
                    result = new V(K.Obj, 0); result.Aux = ClassId(cls);
                    if (ecx.Kind == K.This && ecx.N > 0  && !family.Contains(cls)) Type(ctx, ecx.N, "subobjeto " + cls + " (constructor/destructor)");
                }
                else if (ecx.Kind == K.This && ecx.N > 0 && uniqueMethod.TryGetValue(target, out cls) ) Type(ctx, ecx.N, "subobjeto " + cls + "? (metodo en su vtable)");
                if (st.HasThis() && ctx.Depth < 7 )
                {
                    var child = new State(); bool any = false;
                    child.R[4] = new V(K.Sp, 0);
                    for (int r = 0; r < 8; r++) if (r != 4 && r != 5 && (st.R[r].Kind == K.This)) { child.R[r] = st.R[r]; any = true; }
                    if (IsStack(st.R[4]))
                        for (int k = 0; k < 10; k++)
                        {
                            V v;
                            if (st.S.TryGetValue(Key(new V(st.R[4].Kind, st.R[4].N + k * 4)), out v) && v.Kind == K.This && (tail ? k > 0 : k * 4 < st.Pushed))
                            { child.S[Key(new V(K.Sp, tail ? k * 4 : k * 4 + 4))] = v; any = true; }
                        }
                    if (any && ecx.Kind == K.This && ecx.N == 0) Reach(target, ctx.Root);
                    if (any)
                    {
                        var child_root = ctx.Root; string low; if (lowest != null && lowest.TryGetValue(target, out low)) child_root = Lower(child_root, low);
                        if (TypeSwitch(target)) child_root = Lower(child_root, "CPhysical");
                        var sig = target + "|" + child_root + "|" + ctx.Vt + "|" + string.Join(",", Enumerable.Range(0, 8).Where(r => child.R[r].Kind == K.This).Select(r => r + ":" + child.R[r].N)) + "|" + string.Join(",", child.S.OrderBy(x => x.Key).Select(x => x.Key + ":" + x.Value.N));
                        if (visited.Add(sig)) Analyze(target, child, new Ctx { Root = child_root, Vt = ctx.Vt, Depth = ctx.Depth + 1, Fn = target });
                    }
                }
            }
            if (tail) return;
            // limpieza de argumentos
            if (clean < 0)
            {
                var n = Decode(i.Va + i.Size);
                clean = n != null && n.M == "add" && n.Ops.Length == 2 && n.Ops[0] == "esp" ? 0 : st.Pushed;
            }
            if (IsStack(st.R[4])) st.R[4] = new V(st.R[4].Kind, st.R[4].N + clean);
            st.Pushed = 0;
            st.R[0] = result; st.R[1] = new V(); st.R[2] = new V();
        }

        static readonly List<string> classNames = new List<string>();
        static int ClassId(string c) { int i = classNames.IndexOf(c); if (i < 0) { classNames.Add(c); i = classNames.Count - 1; } return i; }

        static bool IsFloatOp(string m) { return (m[0] == 'f' && !m.StartsWith("fi")) || m.EndsWith("ss") || m.EndsWith("sd") || m.EndsWith("ps") || m.EndsWith("pd") || m == "comiss" || m == "ucomiss"; }

        static bool Step(Ins i, State st, Ctx ctx, Dictionary<long, State> states, Stack<long> work)
        {
            string m = i.M;
            if (m == "call") { Call(i, st, ctx, Num(i.Ops[0]) == long.MinValue ? long.MinValue : Num(i.Ops[0]), false); return true; }
            if (m[0] == 'j')
            {
                long t = Num(i.Ops[0]);
                if (m == "jmp")
                {
                    if (t == long.MinValue)
                    {
                        var mem = ParseMem(i.Ops[0]);
                        if (mem != null && mem.Base < 0 && mem.Index >= 0 && mem.Scale == 4)   // tabla de saltos
                            for (int k = 0; k < 512; k++) { int o = Offset(mem.Disp + k * 4); if (o < 0) break; long d = BitConverter.ToUInt32(image, o); if (d < textStart || d >= textEnd || Math.Abs(d - i.Va) > 0x4000) break; Flow(states, work, d, st); }
                        else Call(i, st, ctx, long.MinValue, true);
                    }
                    else if (IsStart(t)) Call(i, st, ctx, t, true);
                    else Flow(states, work, t, st);
                    return false;
                }
                if (t != long.MinValue) Flow(states, work, t, st);
                return true;
            }

            bool lea = m == "lea";
            bool fl = IsFloatOp(m);
            // ---- accesos a memoria ----
            for (int k = 0; k < i.Ops.Length; k++)
            {
                var mem = ParseMem(i.Ops[k]); if (mem == null || mem.Seg || mem.Base < 0) continue;
                var b = st.R[mem.Base]; long extra = 0; bool indexed = mem.Index >= 0;
                if (b.Kind != K.This && mem.Index >= 0 && mem.Scale == 1 && st.R[mem.Index].Kind == K.This) { b = st.R[mem.Index]; }
                if (b.Kind == K.Fld && b.Aux == 0)
                {
                    if (Environment.GetEnvironmentVariable("CF_DEBUG") == b.N.ToString("X")) Console.Error.WriteLine("deref " + i.Va.ToString("X8") + " fn " + ctx.Fn.ToString("X8") + " " + ctx.Root + " d" + ctx.Depth);
                    if (!lea && mem.Disp >= 0) Type(ctx, b.N, mem.Index >= 0 ? "puntero(indexado)" : "puntero(desreferenciado +0x" + mem.Disp.ToString("X") + ")");
                    continue;
                }
                if (b.Kind == K.Fld) continue;
                if (b.Kind != K.This) continue;
                long off = b.N + mem.Disp + extra;
                var acc = Record(ctx, off, i.Va, lea ? 0 : mem.Width);
                if (acc == null) continue;
                bool write = k == 0 && !lea && m != "cmp" && m != "test" && m != "push" && m[0] != 'f' && m != "comiss" && m != "ucomiss" && m != "bt";
                if (m.StartsWith("fst") || m.StartsWith("fist")) write = true;
                bool readToo = !write || !(m.StartsWith("mov") || m.StartsWith("set") || m.StartsWith("fst") || m.StartsWith("fist") || m == "pop");
                acc.Write |= write; acc.Read |= readToo && !lea; acc.Float |= fl && !lea; acc.Addr |= lea; acc.Indexed |= indexed;
                acc.Signed |= m.StartsWith("movsx"); acc.Unsigned |= m.StartsWith("movzx"); acc.Int |= m.StartsWith("fi");
                string other = i.Ops.Length == 2 ? i.Ops[1 - k] : null;
                if (other != null && !lea)
                {
                    long imm = Num(other);
                    if (imm != long.MinValue && mem.Width > 0)
                    {
                        long full = mem.Width >= 4 ? 0xFFFFFFFFL : (1L << (mem.Width * 8)) - 1;
                        if (m == "test" || m == "or" || m == "xor") acc.Mask |= imm & full;
                        if (m == "and") acc.Mask |= ~imm & full;
                        if (m == "mov" && write && mem.Width == 4)
                        {
                            string cls;
                            if (vtableOwner.TryGetValue(imm, out cls)) { if (off > 0 && !family.Contains(cls)) Type(ctx, off, "subobjeto " + cls + " (escritura de vtable)"); }
                            else if (imm >= 0x3A000000 && imm <= 0x4B000000 || imm >= 0xBA000000L && imm <= 0xCB000000L) Type(ctx, off, "float(constante " + BitConverter.ToSingle(BitConverter.GetBytes((uint)imm), 0).ToString(CultureInfo.InvariantCulture) + ")");
                        }
                    }
                    else if (m == "mov" && write && Reg(other) >= 0 && st.R[Reg(other)].Kind == K.Obj) Type(ctx, off, "puntero a " + classNames[st.R[Reg(other)].Aux] + " (guarda objeto construido)");
                    else if (m == "mov" && write && Reg(other) >= 0 && st.R[Reg(other)].Kind == K.This) Type(ctx, off, "puntero a this" + (st.R[Reg(other)].N == 0 ? "" : "+0x" + st.R[Reg(other)].N.ToString("X")));
                }
            }
            // bits probados despues de cargar el campo en un registro
            if ((m == "test" || m == "and") && i.Ops.Length == 2)
            {
                int r = AnyReg(i.Ops[0]); long imm = Num(i.Ops[1]);
                if (r >= 0 && imm != long.MinValue && st.R[r].Kind == K.Fld  && st.R[r].N < Limit[ctx.Root])
                {
                    if (i.M == "and" && Enumerable.Range(0, 32).Count(x => (imm >> x & 1) != 0) > 16) imm = ~imm & 0xFFFFFFFFL;
                    long mask = imm << Math.Max(0, st.R[r].Aux); if (i.Ops[0].EndsWith("h")) mask <<= 8;
                    var a = Record(ctx, st.R[r].N, i.Va, 4); if (a != null) { a.Read = true; a.Mask |= mask & 0xFFFFFFFFL; }
                }
            }
            if (m == "rep stosd" || m == "rep stosb" || m == "rep movsd")
            {
                var d = st.R[7]; var n = st.R[1];
                if (d.Kind == K.This && n.Kind == K.Const && n.N > 0 && n.N < 0x1000) { var x = Record(ctx, d.N, i.Va, 0); if (x != null) { x.Write = true; x.Bulk = true; Type(ctx, d.N, "bloque copiado/rellenado de 0x" + (n.N * (m.EndsWith("d") ? 4 : 1)).ToString("X") + " bytes"); } }
                st.R[1] = new V(); st.R[7] = new V(); st.R[6] = new V(); return true;
            }

            // ---- efecto sobre registros y pila ----
            if (m == "push") { Push(st, Value(st, i.Ops[0])); return true; }
            if (m == "pop")
            {
                V v = new V();
                if (IsStack(st.R[4])) { st.S.TryGetValue(Key(st.R[4]), out v); st.R[4] = new V(st.R[4].Kind, st.R[4].N + 4); }
                st.Pushed = Math.Max(0, st.Pushed - 4);
                int r = Reg(i.Ops[0]); if (r >= 0 && r != 4) st.R[r] = v; return true;
            }
            if (m == "leave") { var bp = st.R[5]; if (IsStack(bp)) { V v; st.S.TryGetValue(Key(bp), out v); st.R[4] = new V(bp.Kind, bp.N + 4); st.R[5] = v; } return true; }
            if (i.Ops.Length >= 1 && ParseMem(i.Ops[0]) != null)
            {
                var mem = ParseMem(i.Ops[0]);
                if (!mem.Seg && mem.Base >= 0 && mem.Index < 0 && IsStack(st.R[mem.Base]) && m != "cmp" && m != "test" && m[0] != 'f')
                {
                    var key = Key(new V(st.R[mem.Base].Kind, st.R[mem.Base].N + mem.Disp));
                    if (m == "mov" && i.Ops.Length == 2) st.S[key] = Value(st, i.Ops[1]); else st.S.Remove(key);
                }
                else if (!mem.Seg && mem.Base >= 0 && IsStack(st.R[mem.Base]) && m[0] == 'f' && (m.StartsWith("fst") || m.StartsWith("fist"))) st.S.Remove(Key(new V(st.R[mem.Base].Kind, st.R[mem.Base].N + mem.Disp)));
                return true;
            }
            if (m == "cmp" || m == "test" || m[0] == 'f') { if (m == "fnstsw" && i.Ops.Length == 1) st.R[0] = new V(); return true; }
            if (i.Ops.Length == 0)
            {
                if (m == "cdq") st.R[2] = new V(); else if (m == "cwde" || m == "lahf" || m == "cpuid" || m == "rdtsc") { st.R[0] = new V(); st.R[2] = new V(); }
                return true;
            }
            if (m == "mul" || m == "div" || m == "idiv" || (m == "imul" && i.Ops.Length == 1)) { st.R[0] = new V(); st.R[2] = new V(); return true; }
            int dst = AnyReg(i.Ops[0]); if (dst < 0) return true;
            bool full32 = Reg(i.Ops[0]) >= 0;
            var val = new V();
            if (full32 && m == "mov") val = Value(st, i.Ops[1]);
            else if (full32 && lea)
            {
                var mem = ParseMem(i.Ops[1]);
                if (mem.Base >= 0)
                {
                    var b = st.R[mem.Base];
                    if ((b.Kind == K.This || IsStack(b)) && mem.Index < 0) val = new V(b.Kind, b.N + mem.Disp);
                }
            }
            else if (full32 && (m == "add" || m == "sub" || m == "inc" || m == "dec"))
            {
                var b = st.R[dst]; long n = i.Ops.Length == 2 ? Num(i.Ops[1]) : 1;
                if (n != long.MinValue && (b.Kind == K.This || IsStack(b)))
                {
                    val = new V(b.Kind, b.N + (m == "sub" || m == "dec" ? -n : n));
                    if (b.Kind == K.This) { var a = Record(ctx, val.N, i.Va, 0); if (a != null) a.Addr = true; }
                }
            }
            else if (full32 && m == "and" && dst == 4) val = new V(K.Asp, 0);
            else if (full32 && m == "and") { var b = st.R[dst]; if (b.Kind == K.Fld) val = b; }
            else if (full32 && (m == "shr" || m == "sar")) { var b = st.R[dst]; long n = i.Ops.Length == 2 ? Num(i.Ops[1]) : 1; if (b.Kind == K.Fld && n > 0 && n < 32) { val = b; val.Aux = Math.Max(0, val.Aux) + (int)n; } }
            else if (m == "xor" && i.Ops[0] == i.Ops[1]) val = new V(K.Const, 0);
            else if (m.StartsWith("cmov")) { var s = Value(st, i.Ops[1]); if (st.R[dst].Same(s)) val = s; }
            else if (m == "xchg") { int s = Reg(i.Ops[1]); if (s >= 0 && full32) { val = st.R[s]; st.R[s] = st.R[dst]; } }
            else if ((m == "movzx" || m == "movsx") && i.Ops.Length == 2) { var mem = ParseMem(i.Ops[1]); if (mem != null && mem.Base >= 0 && st.R[mem.Base].Kind == K.This) { val = new V(K.Fld, st.R[mem.Base].N + mem.Disp); val.Aux = -1; } }
            else if (!full32 && m == "mov" && i.Ops.Length == 2) { var mem = ParseMem(i.Ops[1]); if (mem != null && mem.Base >= 0 && st.R[mem.Base].Kind == K.This) { val = new V(K.Fld, st.R[mem.Base].N + mem.Disp); val.Aux = -1; } }
            if (full32 && m == "mov" && i.Ops.Length == 2 && Reg(i.Ops[1]) < 0) { var mem = ParseMem(i.Ops[1]); if (mem != null && mem.Base >= 0 && st.R[mem.Base].Kind == K.This && mem.Width == 4 && mem.Index < 0) val = st.R[mem.Base].N + mem.Disp == 0 ? new V(K.Vt, 0) : new V(K.Fld, st.R[mem.Base].N + mem.Disp); }
            if (dst == 4 && (m == "add" || m == "sub")) st.Pushed = Math.Max(0, st.Pushed + (m == "sub" ? 1 : -1) * (int)Math.Max(0, Num(i.Ops[1])));
            st.R[dst] = val;
            return true;
        }

        // Funcion sin this de entrada que construye en linea un objeto de la familia: al escribir la
        // vtable en [reg], reg pasa a ser this.
        static bool Seeds(long entry)
        {
            long a = entry;
            for (int n = 0; n < 1500 && a < textEnd; n++)
            {
                var i = Decode(a); if (i == null) break;
                if (i.M == "mov" && i.Ops.Length == 2 && i.Ops[0] == "esi" && i.Ops[1] == "ecx") return true;
                if (i.M == "mov" && i.Ops.Length == 2 && i.Ops[0] == "edi" && i.Ops[1] == "ecx") return true;
                if (i.M == "ret" || i.M == "int3") break;
                var m = i.Ops.Length == 2 ? ParseMem(i.Ops[0]) : null;
                if (i.M == "mov" && m != null && m.Base == 1 && m.Disp == 0 && vtableOwner.ContainsKey(Num(i.Ops[1]))) return true;
                a += i.Size;
            }
            return false;
        }

        // ---------------- principal ----------------
        internal static int Main(string[] args)
        {
            CultureInfo.DefaultThreadCurrentCulture = CultureInfo.InvariantCulture;
            string root = args[0], outDir = args[3];
            LoadImage(args[1]);
            if (LoadLibrary(args[2]) == IntPtr.Zero || cs_open(3, 4, out cs) != 0) throw new InvalidOperationException("capstone");
            buffer = Marshal.AllocHGlobal(16);
            var map = Path.Combine(root, "docs", "MemoryMap");

            var bases = new Dictionary<string, string[]>();
            foreach (var r in Csv.Read(Path.Combine(map, "classes.csv"))) bases[r.Get("name")] = r.Get("bases").Split(new[] { ';' }, StringSplitOptions.RemoveEmptyEntries);
            Func<string, string, bool> isA = (d, b) => d == b || bases.ContainsKey(d) && bases[d].Contains(b) || d == "CPlayerPed" && b != "" && Array.IndexOf(Five, b) >= 0;
            family = new HashSet<string>(bases.Keys.Where(k => isA(k, "CEntity")));
            var primary = new HashSet<long>();
            foreach (var r in Csv.Read(Path.Combine(map, "vtables.csv"))) { long va = Csv.Hex(r.Get("va")); vtableOwner[va] = r.Get("owner"); if (r.Get("object_offset") == "0") primary.Add(va); }
            foreach (var file in new[] { "function_entries.csv", "discovered_functions.csv" })
                foreach (var r in Csv.Read(Path.Combine(map, file))) { long v = Csv.Hex(r.Get("va")); if (v > 0) starts.Add(v); }
            var slotRows = Csv.Read(Path.Combine(map, "virtual_slots.csv"));
            var holders = new Dictionary<long, HashSet<string>>();
            foreach (var r in slotRows)
            {
                long f = Csv.Hex(r.Get("function_va")); HashSet<string> h;
                if (!holders.TryGetValue(f, out h)) holders[f] = h = new HashSet<string>(); h.Add(r.Get("owner"));
                starts.Add(f);
                if (primary.Contains(Csv.Hex(r.Get("vtable_va"))))
                {
                    Dictionary<int, long> t; if (!vslots.TryGetValue(r.Get("owner"), out t)) vslots[r.Get("owner")] = t = new Dictionary<int, long>();
                    int n = int.Parse(r.Get("slot")); if (!t.ContainsKey(n)) t[n] = f;
                }
            }
            starts.Sort();
            foreach (var h in holders)
                if (h.Value.All(x => !family.Contains(x)))
                {
                    var top = h.Value.FirstOrDefault(c => h.Value.All(x => x == c || bases.ContainsKey(x) && bases[x].Contains(c)));
                    if (top != null && Decode(h.Key) != null && starts.Count > 0) uniqueMethod[h.Key] = top;
                }

            // constructores: funciones que escriben vtables
            var writers = new Dictionary<long, List<string>>();
            for (long a = textStart; a < textEnd - 6; a++)
            {
                int o = Offset(a);
                if (image[o] != 0xC7 || image[o + 1] > 7 || image[o + 1] == 4 || image[o + 1] == 5) continue;
                string cls; if (!vtableOwner.TryGetValue(BitConverter.ToUInt32(image, o + 2), out cls)) continue;
                int idx = starts.BinarySearch(a); if (idx < 0) idx = ~idx - 1; if (idx < 0) continue;
                long f = starts[idx]; List<string> l; if (!writers.TryGetValue(f, out l)) writers[f] = l = new List<string>(); l.Add(cls);
            }
            foreach (var w in writers) { var best = w.Value.FirstOrDefault(c => w.Value.All(x => isA(c, x))); if (best != null && w.Value.Distinct().Count() <= 6) ctorClass[w.Key] = best; }

            // ---- raices ----
            var roots = new SortedDictionary<long, Tuple<string, string>>();   // va -> clase, origen
            Func<IEnumerable<string>, string> five = set => Five.FirstOrDefault(c => set.All(x => isA(x, c)));
            foreach (var h in holders)
                if (h.Value.All(family.Contains)) { var c = five(h.Value); if (c != null) roots[h.Key] = Tuple.Create(c, "vtable"); }
            foreach (var w in ctorClass)
                if (family.Contains(w.Value) && !roots.ContainsKey(w.Key) && Seeds(w.Key)) roots[w.Key] = Tuple.Create(five(new[] { w.Value }), "ctor/dtor");
            foreach (var r in Csv.Read(Path.Combine(map, "inventory_cped.csv")))
                if (r.Get("status") == "confirmado") { long va = Csv.Hex(r.Get("va")); if (!roots.ContainsKey(va) && Five.Contains(r.Get("class"))) roots[va] = Tuple.Create(r.Get("class"), "inventory_cped"); }
            foreach (var r in Csv.Read(Path.Combine(map, "catalog_validation.csv")))
                if (r.Get("verdict") == "confirmada" && Five.Contains(r.Get("owner")) && r.Get("owner_confidence") == "alta")
                { long va = Csv.Hex(r.Get("va")); if (!roots.ContainsKey(va)) roots[va] = Tuple.Create(r.Get("owner"), "catalog"); }
            foreach (var r in Csv.Read(Path.Combine(map, "sdk_addresses.csv")))
            {
                var owner = r.Get("owner"); long va = Csv.Hex(r.Get("va")), line;
                if (r.Get("kind") != "function_reference" || !Five.Contains(owner) || roots.ContainsKey(va)) continue;
                var path = Path.Combine(root, r.Get("file").Replace('/', '\\'));
                if (long.TryParse(r.Get("line"), out line) && File.Exists(path) && File.ReadLines(path).Skip((int)line - 1).Take(1).Any(x => x.Contains("__thiscall*)(" + owner))) roots[va] = Tuple.Create(owner, "sdk_thiscall");
            }

            for (int pass = 0; pass < 2; pass++)
            {
                accesses.Clear(); types.Clear(); visited.Clear(); outOfBounds = 0;
                foreach (var kv in roots)
                {
                    if (kv.Key < textStart || kv.Key >= textEnd) continue;
                    var cls = kv.Value.Item1; Reach(kv.Key, cls);
                    var st = new State(); st.R[4] = new V(K.Sp, 0); st.R[1] = new V(K.This, 0);
                    Analyze(kv.Key, st, new Ctx { Root = TypeSwitch(kv.Key) ? Lower(cls, "CPhysical") : cls, Vt = cls, Fn = kv.Key });
                }
                lowest = new Dictionary<long, string>(reach);
            }

            // ---- salida cruda ----
            Csv.Write(Path.Combine(outDir, "raw_accesses.csv"), new[] { "root", "off", "width", "va", "fn", "read", "write", "float", "signed", "unsigned", "int", "addr", "indexed", "bulk", "mask", "direct" },
                accesses.Values.OrderBy(a => a.Off).ThenBy(a => a.Va).Select(a => (IList<string>)new[] { a.Root, "0x" + a.Off.ToString("X"), a.Width.ToString(), "0x" + a.Va.ToString("X8"), "0x" + a.Fn.ToString("X8"),
                    B(a.Read), B(a.Write), B(a.Float), B(a.Signed), B(a.Unsigned), B(a.Int), B(a.Addr), B(a.Indexed), B(a.Bulk), a.Mask == 0 ? "" : "0x" + a.Mask.ToString("X"), B(a.Direct) }));
            Csv.Write(Path.Combine(outDir, "raw_types.csv"), new[] { "off", "evidence" }, types.OrderBy(t => t.Key).Select(t => (IList<string>)new[] { "0x" + t.Key.ToString("X"), string.Join("; ", t.Value) }));
            Console.WriteLine("raices " + roots.Count + " (" + string.Join(", ", roots.Values.GroupBy(v => v.Item2).Select(g => g.Key + " " + g.Count())) + "); accesos " + accesses.Count + "; fuera de limite " + outOfBounds + "; offsets " + accesses.Values.Select(a => a.Off).Distinct().Count());
            Output.Write(map, outDir, accesses.Values.Select(a => new Output.A { Off = a.Off, Va = a.Va, Fn = a.Fn, Width = a.Width, Read = a.Read, Write = a.Write, Float = a.Float, Signed = a.Signed, Unsigned = a.Unsigned, Int = a.Int, Addr = a.Addr, Indexed = a.Indexed, Bulk = a.Bulk, Direct = a.Direct, Mask = a.Mask, Root = a.Root }).ToList(), types, roots.Count);
            return 0;
        }

        static string B(bool b) { return b ? "1" : ""; }
    }
}
