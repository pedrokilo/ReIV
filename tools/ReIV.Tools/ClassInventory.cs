// Inventario estatico de funciones de una cadena de clases (por defecto CPed y CPlayerPed).
// Solo lee el EXE y los CSV de docs/MemoryMap; no ejecuta ni modifica el juego.
// Desensambla con capstone.dll (x64) mediante P/Invoke: compilar con /platform:x64.
//
// Compilacion independiente:
//   csc /platform:x64 /define:CLASSINVENTORY_STANDALONE /r:System.Web.Extensions.dll ClassInventory.cs Csv.cs
// Desde la herramienta: ReIV.Tools inventory <capstone.dll> [GTAIV.exe] [carpeta de salida]
// Uso:
//   ClassInventory.exe <raiz ReIV> <GTAIV.exe> <capstone.dll> [carpeta de salida]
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
    public static class ClassInventory
    {
        const string ExeSha = "ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c";

        // ---- parametros de la clase analizada (cambiar aqui para reutilizarlo) ----
        static string Root = "CPed";                       // clase base del analisis
        static string Leaf = "CPlayerPed";                 // clase derivada
        static readonly long[] RootRange = { 0x89B000, 0x8AD000 };   // cercania de direcciones (solo indicio)
        static readonly long[] LeafRange = { 0x9BE000, 0x9C4000 };
        const int ObjectSize = 0xF00;                      // paso del pool de peds
        static readonly long[] LeafGetters = { 0x817F40 }; // devuelven Leaf* (FindPlayerPed, IV-SDK)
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
            public long MaxVa;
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
                    sizes[a] = i.Size; if (a + i.Size > fn.MaxVa) fn.MaxVa = a + i.Size;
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

        // ---- clasificacion ----
        sealed class Row
        {
            public string Class, Status, Category, Slots = "", DeclaredIn = "", Reason; public long Va;
        }

        public static int Run(string root, string exe, string capstone, string outDir)
        {
            var map = Path.Combine(root, "docs", "MemoryMap");
            if (LoadLibrary(capstone) == IntPtr.Zero) throw new InvalidOperationException("No se pudo cargar capstone.dll (proceso de 64 bits).");
            LoadImage(exe);
            if (cs_open(3 /*x86*/, 1 << 2 /*32 bits*/, out cs) != 0) throw new InvalidOperationException("cs_open");
            codeBuffer = Marshal.AllocHGlobal(16);

            // vtables y slots de todas las clases con RTTI
            foreach (var r in Csv.Read(Path.Combine(map, "vtables.csv"))) vtableVas.Add(Csv.Hex(r.Values.ElementAt(2)));
            var tables = new Dictionary<string, Dictionary<long, Dictionary<int, long>>>();
            foreach (var r in Csv.Read(Path.Combine(map, "virtual_slots.csv")))
            {
                Dictionary<long, Dictionary<int, long>> t; if (!tables.TryGetValue(r.Get("owner"), out t)) tables[r.Get("owner")] = t = new Dictionary<long, Dictionary<int, long>>();
                long vt = Csv.Hex(r.Get("vtable_va")); Dictionary<int, long> s; if (!t.TryGetValue(vt, out s)) t[vt] = s = new Dictionary<int, long>();
                s[int.Parse(r.Get("slot"))] = Csv.Hex(r.Get("function_va"));
            }
            var chain = new[] { "CEntity", "CDynamicEntity", "CPhysical", Root, Leaf };
            var chainSlots = chain.Select(c => tables[c].OrderBy(p => p.Key).First().Value).ToArray();
            var chainVtables = chain.Select(c => tables[c].Keys.Min()).ToArray();
            var descendants = new HashSet<string>(chain);
            foreach (var r in Csv.Read(Path.Combine(map, "classes.csv")))
                if (r.Values.Any(v => v.Split(';').Contains(Root))) descendants.Add(r.Values.First());

            // clase de la cadena que declara cada destino, y destinos en tablas ajenas
            var declaredLevel = new Dictionary<long, int>();
            for (int c = 0; c < chain.Length; c++)
                foreach (var p in chainSlots[c])
                    if ((c == 0 || !chainSlots[c - 1].ContainsKey(p.Key) || chainSlots[c - 1][p.Key] != p.Value) && !declaredLevel.ContainsKey(p.Value))
                        declaredLevel[p.Value] = c;
            var foreign = new Dictionary<long, SortedSet<string>>();
            foreach (var t in tables.Where(t => !descendants.Contains(t.Key)))
                foreach (var s in t.Value.Values)
                    foreach (var va in s.Values)
                    {
                        SortedSet<string> set; if (!foreign.TryGetValue(va, out set)) foreign[va] = set = new SortedSet<string>(StringComparer.Ordinal);
                        set.Add(t.Key);
                    }

            // entradas de funcion conocidas
            foreach (var r in Csv.Read(Path.Combine(map, "code_addresses.csv")))
            { long va = Csv.Hex(r.Get("va")); if (va >= textStart && va < textEnd) starts.Add(va); }
            foreach (var va in chainSlots.SelectMany(s => s.Values)) starts.Add(va);
            // funciones que escriben las vtables de la clase aunque nadie las llame directamente: se retrocede hasta el relleno int3
            for (int c = 3; c <= 4; c++)
                for (int o = Offset(textStart), end = o + (int)(textEnd - textStart) - 4; o < end; o++)
                    if (BitConverter.ToUInt32(image, o) == (uint)chainVtables[c])
                    {
                        long site = textStart + o - Offset(textStart);
                        if (starts.Any(v => v <= site && site - v < 0x80)) continue;
                        for (int b = o - 2; b > o - 0x400; b--)
                            if (image[b] == 0xCC && image[b - 1] == 0xCC) { starts.Add(textStart + b + 1 - Offset(textStart)); break; }
                    }
            var queue = new Queue<long>(starts.OrderBy(v => v));
            while (queue.Count > 0)
            {
                long va = queue.Dequeue(); if (fns.ContainsKey(va)) continue;
                var fn = fns[va] = Analyze(va);
                foreach (var c in fn.Calls.Values) if (c.Target >= textStart && c.Target < textEnd && starts.Add(c.Target)) queue.Enqueue(c.Target);
            }
            // reenvios: ECX intacto hacia un callee que usa ECX
            for (bool changed = true; changed;)
            {
                changed = false;
                foreach (var f in fns.Values) if (!f.UsesEcx && f.Calls.Values.Any(c => c.Implicit && fns.ContainsKey(c.Target) && fns[c.Target].UsesEcx)) { f.UsesEcx = true; changed = true; }
            }

            // nombres de SDK (solo referencia; no validados)
            var sdk = new Dictionary<long, SortedSet<string>>(); var sdkOwner = new Dictionary<long, string>();
            Action<long, string, string> addSdk = (va, owner, name) =>
            {
                if (va < textStart || va >= textEnd) return;
                SortedSet<string> set; if (!sdk.TryGetValue(va, out set)) sdk[va] = set = new SortedSet<string>(StringComparer.Ordinal);
                set.Add(name); if (owner == Root || owner == Leaf) sdkOwner[va] = owner;
            };
            foreach (var r in Csv.Read(Path.Combine(map, "sdk_addresses.csv")))
                if (r.Get("kind") == "function_reference") addSdk(Csv.Hex(r.Get("va")), r.Get("owner"), "IV-SDK:" + r.Get("name"));
            foreach (var r in Csv.Read(Path.Combine(map, "sdknet_addresses.csv")))
                if (r.Get("kind") == "function_or_code") addSdk(Csv.Hex(r.Get("va")), r.Get("owner"), "IV-SDK.Net:" + r.Get("owner") + "::" + r.Get("name"));
            foreach (var r in Csv.Read(Path.Combine(map, "plugin_iv_patterns.csv")))
                if (r.Get("kind") == "function_start" && r.Get("matches") == "1") addSdk(Csv.Hex(r.Get("target_va")), r.Get("owner"), "plugin_IV:" + r.Get("owner") + "::" + r.Get("name"));
            foreach (var va in sdk.Keys.ToList()) if (starts.Add(va)) fns[va] = Analyze(va);

            // constructores / destructores: escrituras de las vtables de Root y Leaf sobre this
            var writers = new Dictionary<long, List<long>>();
            foreach (var f in fns.Values)
                foreach (var w in f.VtableWrites)
                    if (w.Value == chainVtables[3] || w.Value == chainVtables[4])
                    { List<long> l; if (!writers.TryGetValue(f.Va, out l)) writers[f.Va] = l = new List<long>(); l.Add(w.Value); }
            // cualquier aparicion del puntero de vtable en .text (incluye escritores sin receptor this)
            var rawRefs = new List<string>();
            for (int c = 3; c <= 4; c++)
                for (int o = Offset(textStart), end = o + (int)(textEnd - textStart) - 4; o < end; o++)
                    if (BitConverter.ToUInt32(image, o) == (uint)chainVtables[c]) rawRefs.Add(chain[c] + " en 0x" + (textStart + o - Offset(textStart)).ToString("X"));

            // sizeof(CPhysical) segun IV-SDK (VALIDATE_SIZE); coincide con el primer campo que inicia el ctor de CPed 0x8ABF10.
            const int physEnd = 0x210;

            var callers = new Dictionary<long, List<Tuple<long, Call>>>();
            foreach (var f in fns.Values)
                foreach (var c in f.Calls.Values)
                { List<Tuple<long, Call>> l; if (!callers.TryGetValue(c.Target, out l)) callers[c.Target] = l = new List<Tuple<long, Call>>(); l.Add(Tuple.Create(f.Va, c)); }

            // etiquetas de receptor: 3 = Root, 4 = Leaf. "strength" 2 = desde metodo seguro, 1 = transitivo.
            var owner = new Dictionary<long, int>(); var strength = new Dictionary<long, int>();
            var seeds = new HashSet<long>();
            foreach (var p in declaredLevel) if (p.Value >= 3 && !foreign.ContainsKey(p.Key)) { owner[p.Key] = p.Value; seeds.Add(p.Key); }
            foreach (var w in writers) if (!foreign.ContainsKey(w.Key)) { owner[w.Key] = w.Value.Contains(chainVtables[4]) ? 4 : 3; seeds.Add(w.Key); }
            var blocked = new HashSet<long>(declaredLevel.Keys.Concat(foreign.Keys));

            // receptores de clases base o ajenas (evidencia en contra)
            var other = new Dictionary<long, string>();
            var oq = new Queue<long>();
            foreach (var va in foreign.Keys) if (fns.ContainsKey(va)) { other[va] = "tabla de " + foreign[va].First(); oq.Enqueue(va); }
            foreach (var p in declaredLevel) if (p.Value < 3 && fns.ContainsKey(p.Key) && !other.ContainsKey(p.Key)) { other[p.Key] = "virtual de " + chain[p.Value]; oq.Enqueue(p.Key); }
            while (oq.Count > 0)
            {
                long a = oq.Dequeue();
                foreach (var c in fns[a].Calls.Values)
                    if (c.Ecx.Kind == K.This && c.Ecx.Off == 0 && fns.ContainsKey(c.Target) && !other.ContainsKey(c.Target) && !seeds.Contains(c.Target) && fns[c.Target].UsesEcx)
                    { other[c.Target] = "recibe this de 0x" + a.ToString("X") + " (" + other[a] + ")"; oq.Enqueue(c.Target); }
            }

            var work = new Queue<long>(seeds.OrderBy(v => v));
            // llamadas con el puntero devuelto por los getters del jugador
            foreach (var f in fns.Values.OrderBy(f => f.Va))
                foreach (var c in f.Calls.Values)
                    if (c.Ecx.Kind == K.Leaf && c.Ecx.Off == 0 && fns.ContainsKey(c.Target) && fns[c.Target].UsesEcx && !blocked.Contains(c.Target) && !owner.ContainsKey(c.Target))
                    { owner[c.Target] = 4; strength[c.Target] = 2; work.Enqueue(c.Target); }
            while (work.Count > 0)
            {
                long a = work.Dequeue(); if (!fns.ContainsKey(a)) continue;
                foreach (var c in fns[a].Calls.Values)
                {
                    if (c.Ecx.Kind != K.This || c.Ecx.Off != 0 || !fns.ContainsKey(c.Target) || !fns[c.Target].UsesEcx || blocked.Contains(c.Target) || seeds.Contains(c.Target)) continue;
                    // desde un metodo con evidencia en contra no se propaga mas
                    if (other.ContainsKey(a)) continue;
                    int s = seeds.Contains(a) ? 2 : 1, level = owner[a], old; bool change = false;
                    if (!owner.TryGetValue(c.Target, out old)) { owner[c.Target] = level; change = true; }
                    else if (level < old) { owner[c.Target] = level; change = true; }
                    int os; if (!strength.TryGetValue(c.Target, out os) || s > os) { strength[c.Target] = s; change = true; }
                    if (change) work.Enqueue(c.Target);
                }
            }

            var rows = new List<Row>();
            Func<long, bool> inRoot = v => v >= RootRange[0] && v < RootRange[1];
            Func<long, bool> inLeaf = v => v >= LeafRange[0] && v < LeafRange[1];

            // 1. slots de vtable (exhaustivo)
            for (int c = 3; c <= 4; c++)
                foreach (var g in chainSlots[c].GroupBy(p => p.Value))
                {
                    long va = g.Key; var slots = g.Select(p => p.Key).OrderBy(x => x).ToList();
                    int level = chain.Length;
                    foreach (var s in slots) { int l = c; while (l > 0 && chainSlots[l - 1].ContainsKey(s) && chainSlots[l - 1][s] == va) l--; level = Math.Min(level, l); }
                    bool own = level == c;
                    bool isNew = own && slots.All(s => !chainSlots[c - 1].ContainsKey(s));
                    SortedSet<string> fo; foreign.TryGetValue(va, out fo);
                    var reason = "slot en la vtable RTTI 0x" + chainVtables[c].ToString("X") + (own ? (isNew ? "; slot nuevo" : "; difiere de " + chain[c - 1]) : "; mismo destino que " + chain[level]);
                    if (fo != null) reason += "; direccion compartida con " + fo.Count + " tablas ajenas (cuerpo plegado o heredado por otra rama: la pertenencia de la direccion no es exclusiva)";
                    rows.Add(new Row
                    {
                        Class = chain[c], Va = va, Slots = string.Join(" ", slots), DeclaredIn = chain[level],
                        Category = own ? (isNew ? "virtual_nuevo" : "virtual_redefinido") : "virtual_heredado",
                        Status = own && fo != null ? "probable" : "confirmado", Reason = reason
                    });
                }
            var listed = new HashSet<long>(rows.Select(r => r.Va));

            // 2. constructores / destructores
            foreach (var w in writers.OrderBy(p => p.Key))
            {
                var f = fns[w.Key];
                var cls = w.Value.Contains(chainVtables[4]) ? Leaf : Root;
                var slotCallers = callers.ContainsKey(w.Key) ? callers[w.Key].Where(x => declaredLevel.ContainsKey(x.Item1) && declaredLevel[x.Item1] >= 3).Select(x => "0x" + x.Item1.ToString("X")).ToList() : new List<string>();
                if (listed.Contains(w.Key)) { foreach (var r in rows.Where(r => r.Va == w.Key)) r.Reason += "; escribe la vtable de " + cls; continue; }
                bool small = f.Calls.Count > 0 || f.Offsets.Count > 0;
                rows.Add(new Row
                {
                    Class = cls, Va = w.Key, Category = "ctor_dtor", Status = foreign.ContainsKey(w.Key) ? "candidato" : "confirmado",
                    Reason = "escribe [this]=vtable de " + cls + (slotCallers.Count > 0 ? "; llamado desde virtual " + string.Join(" ", slotCallers) + " (destructor)" : "") + "; distinguir ctor/dtor/inline a mano"
                });
                listed.Add(w.Key);
            }

            // 3. no virtuales y resto de candidatos
            var universe = new SortedSet<long>(owner.Keys);
            foreach (var f in fns.Values) if ((inRoot(f.Va) || inLeaf(f.Va)) && f.Bytes > 0) universe.Add(f.Va);
            foreach (var va in sdkOwner.Keys) universe.Add(va);
            foreach (var f in fns.Values)
                if (seeds.Contains(f.Va)) foreach (var c in f.Calls.Values) if (c.Ecx.Kind == K.This && c.Ecx.Off == 0 && fns.ContainsKey(c.Target)) universe.Add(c.Target);
            var component = new Dictionary<long, string>();
            foreach (var a in seeds) if (fns.ContainsKey(a))
                foreach (var c in fns[a].Calls.Values)
                    if (c.Ecx.Kind == K.This && c.Ecx.Off != 0 && !component.ContainsKey(c.Target)) component[c.Target] = "0x" + a.ToString("X") + " le pasa this+0x" + c.Ecx.Off.ToString("X");
            foreach (var a in seeds) if (fns.ContainsKey(a))
                foreach (var c in fns[a].Calls.Values)
                    if (c.Ecx.Kind == K.Field && !component.ContainsKey(c.Target)) component[c.Target] = "0x" + a.ToString("X") + " le pasa en ECX el puntero guardado en this+0x" + c.Ecx.Off.ToString("X");
            var pedArgs = new HashSet<long>(fns.Values.Where(f => seeds.Contains(f.Va)).SelectMany(f => f.PedArgTargets));
            universe.UnionWith(pedArgs.Where(fns.ContainsKey));
            universe.UnionWith(component.Keys.Where(fns.ContainsKey));

            var covered = new SortedDictionary<long, long>(); // inicio -> fin, para detectar entradas solapadas
            foreach (var f in fns.Values) if (seeds.Contains(f.Va) || (sdk.ContainsKey(f.Va))) covered[f.Va] = f.MaxVa;

            foreach (var va in universe)
            {
                if (listed.Contains(va)) continue;
                var f = fns[va];
                int max = f.Offsets.Count > 0 ? f.Offsets.Max : 0;
                bool exclusive = max >= physEnd && max < ObjectSize;
                int level; bool has = owner.TryGetValue(va, out level);
                string so; sdkOwner.TryGetValue(va, out so);
                bool local = inRoot(va) || inLeaf(va);
                string cls = has ? chain[level] : so ?? (inLeaf(va) ? Leaf : Root);
                if (has && level == 4 && (so == Root || (so == null && !inLeaf(va)))) cls = Root;
                string status, category = "no_virtual", reason;
                var from = callers.ContainsKey(va) ? callers[va] : new List<Tuple<long, Call>>();
                var proof = from.Where(x => x.Item2.Ecx.Off == 0 && (x.Item2.Ecx.Kind == K.Leaf || (x.Item2.Ecx.Kind == K.This && owner.ContainsKey(x.Item1) && !other.ContainsKey(x.Item1))))
                    .Select(x => (x.Item2.Ecx.Kind == K.Leaf ? "getter en " : "this de ") + "0x" + x.Item1.ToString("X")).Distinct().ToList();
                var proofText = string.Join(" ", proof.Take(4)) + (proof.Count > 4 ? " (+" + (proof.Count - 4) + ")" : "");

                if (!has && component.ContainsKey(va)) { status = "rechazado"; reason = "metodo de un componente u objeto apuntado, no del ped: " + component[va]; }
                else if (foreign.ContainsKey(va)) { status = "rechazado"; reason = "es slot de tablas ajenas (" + foreign[va].First() + ", " + foreign[va].Count + " en total)"; }
                else if (declaredLevel.ContainsKey(va) && declaredLevel[va] < 3) { status = "rechazado"; reason = "virtual declarado por " + chain[declaredLevel[va]]; }
                else if (!f.UsesEcx)
                {
                    bool arg = pedArgs.Contains(va);
                    status = arg || so != null ? "candidato" : "rechazado";
                    category = arg ? "libre_o_estatica_con_ped" : "sin_this";
                    reason = "no usa ECX de entrada (no es metodo de instancia)" + (arg ? "; recibe el ped en la pila desde un metodo de la clase: podria ser estatica o libre" : "") + (so != null ? "; el SDK la atribuye a " + so : "");
                    if (status == "rechazado" && !local) continue;
                }
                else if (has && other.ContainsKey(va))
                {
                    status = exclusive ? "candidato" : "rechazado";
                    reason = "recibe this del ped (" + proofText + ") pero tambien " + other[va] + (exclusive ? "; accede a +0x" + max.ToString("X") + ", fuera de CPhysical: revisar" : "; probable metodo de una clase base o compartido");
                }
                else if (has && max >= ObjectSize) { status = "candidato"; reason = "receptor atribuido (" + proofText + ") pero accede a +0x" + max.ToString("X") + ", mayor que el objeto 0xF00: revisar el seguimiento"; }
                else if (has)
                {
                    int s; strength.TryGetValue(va, out s);
                    bool direct = seeds.Contains(va) || s == 2;
                    status = direct && exclusive ? "confirmado" : "probable";
                    reason = "ECX = puntero del ped: " + proofText + (exclusive ? "; accede a campos hasta +0x" + max.ToString("X") + " (mas alla de CPhysical)" : "; sin campos exclusivos del ped: podria ser de una clase base") + (direct ? "" : "; cadena indirecta");
                }
                else if (so != null) { status = "candidato"; reason = "solo referencia de SDK (" + so + "); sin receptor probado en el EXE"; }
                else if (other.ContainsKey(va)) { status = "rechazado"; reason = other[va]; }
                else if (max >= ObjectSize) { status = "rechazado"; reason = "accede a +0x" + max.ToString("X") + " sobre ECX, mayor que el objeto ped 0xF00"; }
                else if (component.ContainsKey(va)) { status = "rechazado"; reason = component[va]; }
                else if (local) { status = "candidato"; reason = "cercania de direcciones y usa ECX; sin receptor probado" + (exclusive ? "; desplazamientos hasta +0x" + max.ToString("X") + " compatibles" : "") + (from.Count == 0 ? "; sin llamadas directas" : "; " + from.Count + " llamadas directas con ECX sin identificar"); }
                else continue;
                if (covered.Any(p => va > p.Key && va < p.Value) && from.Count == 0) { status = "rechazado"; reason = "entrada dentro del cuerpo de otra funcion y sin llamadas: limite falso"; }
                rows.Add(new Row { Class = cls, Va = va, Category = category, Status = status, Reason = reason });
            }

            // salida
            Directory.CreateDirectory(outDir);
            var name = "inventory_" + Root.ToLowerInvariant();
            rows = rows.OrderBy(r => r.Class == Root ? 0 : 1).ThenBy(r => r.Va).ToList();
            Csv.Write(Path.Combine(outDir, name + ".csv"),
                new[] { "class", "va", "rva", "status", "category", "slots", "declared_in", "bytes", "ret_n", "uses_ecx", "max_this_offset", "direct_callers", "sdk_names", "evidence" },
                rows.Select(r =>
                {
                    Fn f; fns.TryGetValue(r.Va, out f);
                    SortedSet<string> s; sdk.TryGetValue(r.Va, out s);
                    return (IList<string>)new[]
                    {
                        r.Class, "0x" + r.Va.ToString("X8"), "0x" + (r.Va - 0x400000).ToString("X8"), r.Status, r.Category, r.Slots, r.DeclaredIn,
                        f == null ? "" : f.Bytes.ToString(), f == null || !f.HasRet ? "" : f.RetN.ToString(), f == null ? "" : (f.UsesEcx ? "si" : "no"),
                        f == null || f.Offsets.Count == 0 ? "" : "0x" + f.Offsets.Max.ToString("X"),
                        callers.ContainsKey(r.Va) ? callers[r.Va].Count.ToString() : "0",
                        s == null ? "" : string.Join(";", s), r.Reason
                    };
                }));

            var poolOutside = fns.Values.Count(f => f.UsesEcx && !owner.ContainsKey(f.Va) && !other.ContainsKey(f.Va) && !inRoot(f.Va) && !inLeaf(f.Va) && !blocked.Contains(f.Va)
                && f.Offsets.Count > 0 && f.Offsets.Max >= physEnd && f.Offsets.Max < ObjectSize);
            var indirect = seeds.Count(a => fns.ContainsKey(a) && fns[a].Indirect);
            var md = new StringBuilder();
            md.AppendLine("# Inventario de funciones de " + Root + " y " + Leaf).AppendLine();
            md.AppendLine("Generado por `tools/ReIV.Tools/ClassInventory.cs` (análisis estático, capstone). No editar a mano.");
            md.AppendLine("Binario: GTAIV.exe 1.0.7.0, SHA-256 `" + ExeSha + "` (comprobado al generar). Detalle: [" + name + ".csv](" + name + ".csv).").AppendLine();
            md.AppendLine("**No es un inventario demostrablemente completo.** Las funciones expandidas en línea no existen como direcciones y no se pueden listar; las alcanzadas solo por llamadas indirectas o punteros, o con un receptor que el análisis no sigue, pueden faltar. Solo los slots de vtable son exhaustivos.").AppendLine();
            md.AppendLine("## Recuento (filas = destinos distintos por clase)").AppendLine();
            md.AppendLine("Las filas `virtual_heredado" + "` de " + Leaf + " repiten direcciones ya listadas en " + Root + " o en sus bases: no sumar las dos tablas.").AppendLine();
            foreach (var cls in new[] { Root, Leaf })
            {
                md.AppendLine("### " + cls).AppendLine();
                var statuses = new[] { "confirmado", "probable", "candidato", "rechazado" };
                md.AppendLine("| Categoría | " + string.Join(" | ", statuses) + " | total |");
                md.AppendLine("| --- | ---: | ---: | ---: | ---: | ---: |");
                foreach (var g in rows.Where(r => r.Class == cls).GroupBy(r => r.Category).OrderBy(g => g.Key, StringComparer.Ordinal))
                    md.AppendLine("| " + g.Key + " | " + string.Join(" | ", statuses.Select(s => g.Count(r => r.Status == s).ToString())) + " | " + g.Count() + " |");
                md.AppendLine("| **total** | " + string.Join(" | ", statuses.Select(s => rows.Count(r => r.Class == cls && r.Status == s).ToString())) + " | " + rows.Count(r => r.Class == cls) + " |").AppendLine();
                md.AppendLine("Slots de vtable: " + chainSlots[cls == Root ? 3 : 4].Count + ".").AppendLine();
            }
            md.AppendLine("## Criterios").AppendLine();
            md.AppendLine("- **confirmado**: slot de la vtable RTTI de la clase; escritor de su vtable sobre `this`; o no virtual que recibe en ECX el puntero del ped directamente (método seguro o getter del jugador) y accede a campos en `+0x" + physEnd.ToString("X") + "`..`+0xEFF`.");
            md.AppendLine("- **probable**: receptor propagado pero sin campos exclusivos del ped, por cadena indirecta, o slot propio cuya dirección comparten tablas ajenas.");
            md.AppendLine("- **candidato**: indicio sin prueba (cercanía, SDK, evidencia contradictoria, ped pasado por pila).");
            md.AppendLine("- **rechazado**: evaluado y descartado, con motivo en la columna `evidence`.");
            md.AppendLine("- El límite `+0x" + physEnd.ToString("X") + "` es el `sizeof(CPhysical)` de IV-SDK, coherente con el primer campo que inicia el constructor de CPed; no está demostrado. Los nombres de SDK no están validados. No se inventan nombres.");
            md.AppendLine("- La clase asignada a un no virtual indica el nivel de la evidencia, no dónde lo declaró el código original.").AppendLine();
            md.AppendLine("Rangos usados como indicio de cercanía: " + Root + " `0x" + RootRange[0].ToString("X") + "`–`0x" + RootRange[1].ToString("X") + "`, " + Leaf + " `0x" + LeafRange[0].ToString("X") + "`–`0x" + LeafRange[1].ToString("X") + "`.").AppendLine();
            md.AppendLine("## Sin resolver").AppendLine();
            md.AppendLine("- " + rows.Count(r => r.Status == "candidato") + " candidatos por revisar a mano.");
            md.AppendLine("- " + poolOutside + " funciones fuera de esos rangos usan ECX y acceden a desplazamientos compatibles con un ped sin receptor probado. La mayoría serán de otras clases; no están en el CSV.");
            md.AppendLine("- " + indirect + " métodos semilla contienen llamadas o saltos indirectos cuyos destinos no se siguen.");
            md.AppendLine("- No se siguen punteros a ped obtenidos de campos, del pool, de `dynamic_cast` o de argumentos; solo `this`, el getter `0x" + LeafGetters[0].ToString("X") + "` y `PlayerInfo+0x" + PlayerInfoPed.ToString("X") + "`.");
            md.AppendLine("- El seguimiento de pila es aproximado (llamadas indirectas y marcos alineados); puede perder o, raramente, atribuir mal un receptor.");
            md.AppendLine("- El pliegue de cuerpos idénticos (COMDAT) impide atribuir una dirección compartida a una sola clase.").AppendLine();
            md.AppendLine("## Referencias a las vtables en .text").AppendLine();
            foreach (var r in rawRefs) md.AppendLine("- " + r);
            File.WriteAllText(Path.Combine(outDir, "Inventory_" + Root + ".md"), md.ToString().Replace("\r\n", "\n"), new UTF8Encoding(false));

            Console.WriteLine("funciones analizadas: " + fns.Count + "; physEnd=0x" + physEnd.ToString("X") + "; filas=" + rows.Count);
            foreach (var g in rows.GroupBy(r => r.Class + " " + r.Category + " " + r.Status).OrderBy(g => g.Key, StringComparer.Ordinal)) Console.WriteLine(g.Key + " " + g.Count());
            return 0;
        }

#if CLASSINVENTORY_STANDALONE
        static int Main(string[] args)
        {
            if (args.Length < 3) { Console.Error.WriteLine("uso: ClassInventory <raiz> <GTAIV.exe> <capstone.dll> [salida]"); return 2; }
            return Run(Path.GetFullPath(args[0]), args[1], args[2], args.Length > 3 ? args[3] : Path.Combine(args[0], "docs", "MemoryMap"));
        }
#endif
    }
}
