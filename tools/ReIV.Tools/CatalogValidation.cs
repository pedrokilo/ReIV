// Valida las entradas candidatas del catalogo y asigna clase y nombre solo cuando hay evidencia.
// Solo analisis estatico: lee el EXE canonico y los CSV del mapa de memoria; escribe docs/MemoryMap/CatalogValidation.md
// y catalog_validation.csv. Desensambla con capstone.dll (x64): compilar con /platform:x64.
// Independiente: csc /platform:x64 /define:STANDALONE Csv.cs Repo.cs CatalogValidation.cs
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;

namespace ReIV.Tools
{
    public static class CatalogValidation
    {
        const string ExeSha = "ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c";
        const int BodyLimit = 20000;

        [DllImport("kernel32", CharSet = CharSet.Unicode)] static extern IntPtr LoadLibrary(string path);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern int cs_open(int arch, int mode, out IntPtr handle);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern IntPtr cs_disasm(IntPtr handle, IntPtr code, IntPtr size, ulong address, IntPtr count, out IntPtr insn);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern void cs_free(IntPtr insn, IntPtr count);

        sealed class Ins { public long Va; public int Size; public string M; public string O; }
        sealed class Body
        {
            public SortedDictionary<long, Ins> Insns = new SortedDictionary<long, Ins>();
            public List<long> Calls = new List<long>(), Jumps = new List<long>();
            public string Bad;        // decodificacion imposible: la entrada no es codigo valido
            public bool FallsInto;    // sigue sin terminar dentro de otra entrada
            public int Bytes;
        }
        sealed class Entry
        {
            public long Va; public string Status = "", Strength = "", Shape = "", Source = "", SdkNames = "";
            public string Verdict = "", Reason = "";
            public int Calls, Data, CodePtr, Slots, Jumps; public bool Padded, Aligned;
            public string Owner = "", Confidence = "", OwnerEvidence = "", Role = "";
            public string Name = "", NameSource = "";
            public Body Body;
        }

        static IntPtr cs, buffer;
        static byte[] image;
        static long textVa, textEnd;
        static readonly List<long[]> sections = new List<long[]>(); // va, vsize, rawoff, rawsize, flags
        static readonly HashSet<long> relocs = new HashSet<long>();
        static readonly Dictionary<long, Ins> cache = new Dictionary<long, Ins>();
        static readonly Dictionary<long, Entry> entries = new Dictionary<long, Entry>();

        // ---------------------------------------------------------------- imagen
        static int Offset(long va)
        {
            foreach (var s in sections) if (va >= s[0] && va < s[0] + s[3]) return (int)(va - s[0] + s[2]);
            return -1;
        }
        static long U32(long va) { int o = Offset(va); return o < 0 || o + 4 > image.Length ? -1 : BitConverter.ToUInt32(image, o); }
        static int B(long va) { int o = Offset(va); return o < 0 ? -1 : image[o]; }
        static bool InText(long va) { return va >= textVa && va < textEnd; }
        static string Hx(long v) { return "0x" + v.ToString("x8"); }

        static void LoadImage(string exe)
        {
            image = File.ReadAllBytes(exe);
            using (var h = SHA256.Create())
                if (BitConverter.ToString(h.ComputeHash(image)).Replace("-", "").ToLowerInvariant() != ExeSha)
                    throw new InvalidOperationException("SHA-256 distinto del binario de referencia: " + exe);
            int pe = BitConverter.ToInt32(image, 60), count = BitConverter.ToUInt16(image, pe + 6), opt = BitConverter.ToUInt16(image, pe + 20);
            for (int i = 0; i < count; i++)
            {
                int p = pe + 24 + opt + i * 40;
                var s = new long[] { Repo.ImageBase + BitConverter.ToUInt32(image, p + 12), BitConverter.ToUInt32(image, p + 8), BitConverter.ToUInt32(image, p + 20), BitConverter.ToUInt32(image, p + 16), BitConverter.ToUInt32(image, p + 36) };
                sections.Add(s);
                if (textVa == 0 && (s[4] & 0x20000000) != 0) { textVa = s[0]; textEnd = s[0] + Math.Min(s[1], s[3]); }
            }
            long rva = BitConverter.ToUInt32(image, pe + 24 + 96 + 40), size = BitConverter.ToUInt32(image, pe + 24 + 96 + 44);
            int pos = Offset(Repo.ImageBase + rva), end = pos + (int)size;
            while (pos + 8 <= end)
            {
                uint page = BitConverter.ToUInt32(image, pos), block = BitConverter.ToUInt32(image, pos + 4);
                if (block < 8) break;
                for (int i = 8; i + 1 < block; i += 2)
                {
                    int item = BitConverter.ToUInt16(image, pos + i);
                    if (item >> 12 == 3) relocs.Add(Repo.ImageBase + page + (item & 0xFFF));
                }
                pos += (int)block;
            }
        }

        static Ins Decode(long va)
        {
            Ins ins;
            if (cache.TryGetValue(va, out ins)) return ins;
            if (InText(va))
            {
                int off = Offset(va);
                Marshal.Copy(image, off, buffer, 16);
                IntPtr p;
                if ((long)cs_disasm(cs, buffer, (IntPtr)16, (ulong)va, (IntPtr)1, out p) == 1)
                {
                    ins = new Ins { Va = va, Size = (ushort)Marshal.ReadInt16(p, 16), M = Marshal.PtrToStringAnsi(p + 42), O = Marshal.PtrToStringAnsi(p + 74) };
                    cs_free(p, (IntPtr)1);
                }
            }
            cache[va] = ins;
            return ins;
        }

        static long Imm(string s)
        {
            long v;
            if (s.StartsWith("0x")) return long.TryParse(s.Substring(2), System.Globalization.NumberStyles.HexNumber, null, out v) ? v : -1;
            return long.TryParse(s, out v) ? v : -1;
        }

        static readonly HashSet<string> Improper = new HashSet<string>
        {
            "hlt", "in", "out", "insb", "insd", "outsb", "outsd", "cli", "sti", "retf", "iretd", "iret", "les", "lds", "into", "arpl",
            "lcall", "ljmp", "aaa", "aas", "daa", "das", "aam", "aad", "salc", "bound", "int1", "clts", "lgdt", "lidt", "wrmsr", "rdmsr"
        };

        /// <summary>Recorrido del flujo desde la entrada; para en las entradas de <paramref name="stops"/>.</summary>
        static Body Walk(long entry, HashSet<long> stops)
        {
            var body = new Body();
            var work = new Stack<long>();
            work.Push(entry);
            while (work.Count > 0 && body.Bad == null)
            {
                long va = work.Pop();
                bool afterCall = false;
                while (!body.Insns.ContainsKey(va))
                {
                    if (va != entry && stops.Contains(va)) { if (!afterCall) body.FallsInto = true; break; }
                    if (!InText(va)) { body.Bad = "el flujo sale de .text"; break; }
                    var i = Decode(va);
                    if (i == null) { body.Bad = "bytes no decodificables en " + Hx(va); break; }
                    if (i.M == "int3")
                    {
                        // Relleno tras una llamada sin retorno; en cualquier otro sitio el flujo no termina bien.
                        if (!afterCall) body.Bad = va == entry ? "empieza en relleno" : "el flujo cae en relleno int3 en " + Hx(va);
                        break;
                    }
                    if (Improper.Contains(i.M) || (B(va) == 0 && B(va + 1) == 0)) { body.Bad = "instruccion impropia de codigo de usuario en " + Hx(va); break; }
                    // Una relocacion debe caber entera en el operando de una sola instruccion.
                    for (long r = va - 3; r < va + i.Size; r++)
                        if (relocs.Contains(r) && (r <= va || r + 4 > va + i.Size)) { body.Bad = "relocacion desalineada con las instrucciones en " + Hx(va); break; }
                    if (body.Bad != null) break;
                    body.Insns[va] = i; body.Bytes += i.Size;
                    if (body.Insns.Count > BodyLimit) { body.Bad = "recorrido sin final (limite superado)"; break; }
                    afterCall = false;
                    if (i.M == "ret" || i.M == "ud2") break;
                    if (i.M == "call") { long t = Imm(i.O); if (t >= 0) body.Calls.Add(t); afterCall = true; }
                    else if (i.M == "jmp")
                    {
                        long t = Imm(i.O);
                        if (t >= 0)
                        {
                            body.Jumps.Add(t);
                            if (stops.Contains(t) || t < entry || t - entry > 0x8000 || ((t & 15) == 0 && B(t - 1) == 0xCC)) break;
                            va = t; continue;
                        }
                        var m = Regex.Match(i.O, @"\*4 \+ (0x[0-9a-f]+)\]");
                        if (m.Success)
                            for (long at = Imm(m.Groups[1].Value), n = 0; n < 1024 && relocs.Contains(at) && InText(U32(at)); at += 4, n++) work.Push(U32(at));
                        break;
                    }
                    else if (i.M[0] == 'j' || i.M.StartsWith("loop")) { long t = Imm(i.O); if (t >= 0) work.Push(t); }
                    va += i.Size;
                }
            }
            return body;
        }

        static string Shape(long entry, Body b)
        {
            var list = b.Insns.Values.ToList();
            var a = list[0];
            if (a.M == "jmp") return "thunk";
            if (list.Count == 2 && (a.M == "sub" || a.M == "add") && a.O.StartsWith("ecx, ") && list.Any(x => x.M == "jmp")) return "thunk_ajuste_this";
            if (list.Count == 1 && a.M == "ret") return "retorno_vacio";
            if ((a.M == "mov" || a.M == "lea") && Regex.IsMatch(a.O, @"^e.., .*\[ebp [-+] ")) return "fragmento_eh";
            if (list.Count == 2 && a.M == "mov" && a.O.StartsWith("eax, 0x") && list[1].M == "jmp") return "manejador_eh";
            return "cuerpo";
        }

        static bool Padded(long va) { int p = B(va - 1); return p == 0xCC || (p == 0x90 && (va & 15) == 0); }
        static bool AfterEnd(long va) { return B(va - 1) == 0xC3 || B(va - 3) == 0xC2 || B(va - 5) == 0xE9 || B(va - 2) == 0xEB; }

        // ---------------------------------------------------------------- (1) validacion
        static void Validate()
        {
            var candidates = entries.Values.Where(e => e.Status != "ghidra_candidate").ToList();
            var trusted = new HashSet<long>(entries.Values.Where(e => e.Status == "ghidra_candidate").Select(e => e.Va));
            var starts = new HashSet<long>();   // inicios de instruccion ya atribuidos
            var interior = new HashSet<long>(); // bytes interiores
            var calls = new Dictionary<long, int>();
            var jumps = new Dictionary<long, int>();
            Action<Body> claim = body =>
            {
                foreach (var i in body.Insns.Values) { starts.Add(i.Va); for (int k = 1; k < i.Size; k++) interior.Add(i.Va + k); }
                int n;
                foreach (var t in body.Calls.Distinct()) { calls.TryGetValue(t, out n); calls[t] = n + 1; }
                foreach (var t in body.Jumps.Distinct()) { jumps.TryGetValue(t, out n); jumps[t] = n + 1; }
            };
            // Los recorridos de referencia solo paran en entradas no dudosas, para poder detectar etiquetas internas.
            var firm = new HashSet<long>(entries.Values.Where(e => e.Status != "static_entry_candidate").Select(e => e.Va));
            foreach (var va in trusted.OrderBy(v => v))
            {
                var e = entries[va];
                e.Body = Walk(va, firm);
                claim(e.Body);
            }

            var pointersData = new Dictionary<long, int>();
            var pointersCode = new Dictionary<long, int>();
            foreach (var at in relocs)
            {
                long v = U32(at);
                if (!InText(v)) continue;
                var target = InText(at) ? pointersCode : pointersData;
                int n; target.TryGetValue(v, out n); target[v] = n + 1;
            }

            // Cuerpos de todas las candidatas y referencias desde las que son validas.
            var stops = new HashSet<long>(entries.Keys);
            foreach (var e in candidates)
            {
                e.Body = Walk(e.Va, stops);
                e.Padded = Padded(e.Va); e.Aligned = (e.Va & 15) == 0;
                if (e.Body.Insns.Count > 0) e.Shape = Shape(e.Va, e.Body);
            }

            var pending = candidates.OrderBy(e => e.Status == "static_entry_candidate" ? 1 : 0)
                .ThenBy(e => e.Strength == "fuerte" ? 0 : e.Strength == "media" ? 1 : 2).ThenBy(e => e.Va).ToList();
            foreach (var e in pending)
            {
                if (e.Body.Bad != null || e.Body.Insns.Count == 0) { Reject(e, e.Body.Bad ?? "sin instrucciones"); continue; }
                if (interior.Contains(e.Va)) { Reject(e, "cae dentro de una instruccion de otro cuerpo"); continue; }
                long clash = e.Body.Insns.Keys.FirstOrDefault(v => interior.Contains(v));
                if (clash == 0)
                    clash = e.Body.Insns.Values.Where(i => Enumerable.Range(1, i.Size - 1).Any(k => starts.Contains(i.Va + k))).Select(i => i.Va).FirstOrDefault();
                if (clash != 0) { Reject(e, "solapa instrucciones desalineadas con otro cuerpo en " + Hx(clash)); continue; }
                bool called = calls.ContainsKey(e.Va);
                if (starts.Contains(e.Va) && !called && !e.Padded) { Reject(e, "etiqueta interna de otro cuerpo, sin llamadas ni relleno previo"); continue; }
                e.Verdict = "pendiente";
                claim(e.Body);
            }

            foreach (var e in candidates.Where(e => e.Verdict == "pendiente"))
            {
                int n;
                e.Calls = calls.TryGetValue(e.Va, out n) ? n : 0;
                e.Jumps = jumps.TryGetValue(e.Va, out n) ? n : 0;
                e.Data = pointersData.TryGetValue(e.Va, out n) ? n : 0;
                e.CodePtr = pointersCode.TryGetValue(e.Va, out n) ? n : 0;
                bool strongRef = e.Calls > 0 || e.Data > 0 || e.CodePtr > 0 || e.Slots > 0;
                bool start = e.Padded || e.Aligned;
                bool before = start || AfterEnd(e.Va);
                var missing = new List<string>();
                if (!strongRef) missing.Add(e.Jumps > 0 ? "solo referencias por salto" : "sin referencias");
                if (!start) missing.Add("sin relleno ni alineacion a 16");
                if (e.Body.FallsInto) missing.Add("continua en otra entrada sin terminar");
                if (missing.Count == 0) { e.Verdict = "confirmada"; e.Reason = "final limpio, sin solape, referenciada y separada"; }
                else if (strongRef && !e.Body.FallsInto) { e.Verdict = "probable"; e.Reason = string.Join("; ", missing); }
                else if (before && (e.Jumps > 0 || e.Padded || strongRef)) { e.Verdict = "probable"; e.Reason = string.Join("; ", missing); }
                else { e.Verdict = "rechazada"; e.Reason = "evidencia insuficiente: " + string.Join("; ", missing); }
            }
        }

        static void Reject(Entry e, string reason) { e.Verdict = "rechazada"; e.Reason = reason; }

        // ---------------------------------------------------------------- (2) clases
        static readonly Dictionary<string, HashSet<string>> bases = new Dictionary<string, HashSet<string>>();

        static bool Derives(string c, string b) { HashSet<string> s; return c == b || (bases.TryGetValue(c, out s) && s.Contains(b)); }
        /// <summary>La clase de la lista de la que derivan todas las demas, o null.</summary>
        static string CommonBase(ICollection<string> set) { return set.FirstOrDefault(b => set.All(c => Derives(c, b))); }
        /// <summary>La clase de la lista que deriva de todas las demas, o null.</summary>
        static string MostDerived(ICollection<string> set) { return set.FirstOrDefault(c => set.All(b => Derives(c, b))); }

        static void Assign(Entry e, string owner, string confidence, string evidence)
        {
            if (e.Owner != "") return;
            e.Owner = owner; e.Confidence = confidence; e.OwnerEvidence = evidence;
        }

        static void VtableOwners(string map, Dictionary<long, string> vtableOwner)
        {
            var offsets = new Dictionary<long, long>();
            foreach (var r in Csv.Read(Path.Combine(map, "vtables.csv")))
            {
                long va = Csv.Hex(r.Get("va")), off = long.Parse(r.Get("object_offset"));
                offsets[va] = off;
                if (off == 0) vtableOwner[va] = r.Get("owner");
            }
            var holders = new Dictionary<long, Dictionary<string, List<string>>>();
            foreach (var r in Csv.Read(Path.Combine(map, "virtual_slots.csv")))
            {
                long va = Csv.Hex(r.Get("function_va")), table = Csv.Hex(r.Get("vtable_va"));
                Entry e;
                if (!entries.TryGetValue(va, out e)) continue;
                e.Slots++;
                Dictionary<string, List<string>> h;
                if (!holders.TryGetValue(va, out h)) holders[va] = h = new Dictionary<string, List<string>>();
                List<string> l;
                if (!h.TryGetValue(r.Get("owner"), out l)) h[r.Get("owner")] = l = new List<string>();
                long off; offsets.TryGetValue(table, out off);
                l.Add(r.Get("slot") + (off == 0 ? "" : "@+" + off));
            }
            foreach (var pair in holders)
            {
                var e = entries[pair.Key];
                var names = pair.Value.Keys.OrderBy(n => n, StringComparer.Ordinal).ToList();
                string owner = CommonBase(names);
                if (owner == null) { e.OwnerEvidence = "en vtables de " + names.Count + " clases sin base comun entre ellas (plegado o herencia de una base sin vtable)"; continue; }
                bool secondary = pair.Value[owner].All(s => s.Contains("@+"));
                bool trivial = e.Body != null && e.Body.Bytes <= 8;
                string confidence = trivial || secondary ? "baja" : names.Count == 1 ? "alta" : "media";
                Assign(e, owner, confidence, "slot " + pair.Value[owner][0] + " de la vtable RTTI; " + names.Count + " clase(s)"
                    + (secondary ? "; subobjeto secundario" : "") + (trivial ? "; cuerpo trivial, posible plegado" : ""));
            }
        }

        // Registros que conservan this, como mascara de bits.
        static readonly string[] Regs = { "eax", "ecx", "edx", "ebx", "esi", "edi", "ebp" };
        static int Reg(string s)
        {
            switch (s)
            {
                case "eax": case "ax": case "al": case "ah": return 0;
                case "ecx": case "cx": case "cl": case "ch": return 1;
                case "edx": case "dx": case "dl": case "dh": return 2;
                case "ebx": case "bx": case "bl": case "bh": return 3;
                case "esi": case "si": return 4;
                case "edi": case "di": return 5;
                case "ebp": case "bp": return 6;
                default: return -1;
            }
        }

        static int Transfer(Ins i, int state)
        {
            if (i.M == "call") return state & ~7;
            var ops = i.O.Split(new[] { ", " }, StringSplitOptions.None);
            int d = Reg(ops[0]);
            if (i.M == "mov" && d >= 0 && ops.Length == 2)
            {
                int s = Reg(ops[1]);
                bool keep = s >= 0 && ops[0].Length == 3 && ops[1].Length == 3 && ops[0][0] == 'e' && ops[1][0] == 'e' && (state & (1 << s)) != 0;
                return keep ? state | (1 << d) : state & ~(1 << d);
            }
            if (i.M == "cdq" || i.M == "mul" || i.M == "div" || i.M == "idiv" || i.M.StartsWith("rep") || i.M == "cpuid" || i.M == "rdtsc") state &= ~7;
            if (i.M == "xchg" && ops.Length == 2 && Reg(ops[1]) >= 0) state &= ~(1 << Reg(ops[1]));
            if (d >= 0 && i.M != "cmp" && i.M != "test" && i.M != "push") state &= ~(1 << d);
            return state;
        }

        /// <summary>Estado de this antes de cada instruccion (interseccion en las uniones).</summary>
        static Dictionary<long, int> ThisFlow(long entry, Body body)
        {
            var state = new Dictionary<long, int> { { entry, 1 << 1 } };
            var work = new Stack<long>();
            work.Push(entry);
            while (work.Count > 0)
            {
                long va = work.Pop();
                Ins i;
                if (!body.Insns.TryGetValue(va, out i)) continue;
                int next = Transfer(i, state[va]);
                var successors = new List<long>();
                if (i.M != "ret" && i.M != "jmp") successors.Add(va + i.Size);
                if (i.M[0] == 'j') { long t = Imm(i.O); if (t >= 0) successors.Add(t); }
                foreach (var s in successors)
                {
                    int old;
                    if (!state.TryGetValue(s, out old)) { state[s] = next; work.Push(s); }
                    else if ((old & next) != old) { state[s] = old & next; work.Push(s); }
                }
            }
            return state;
        }

        /// <summary>Lee ecx antes de escribirlo en su tramo inicial: usa this.</summary>
        static bool UsesEcx(Body body, long entry)
        {
            long va = entry;
            for (int n = 0; n < 30; n++)
            {
                Ins i;
                if (!body.Insns.TryGetValue(va, out i) || i.M == "call" || i.M[0] == 'j' || i.M == "ret") return false;
                if (i.M == "push" && i.O == "ecx") { va += i.Size; continue; }
                int comma = i.O.IndexOf(", ", StringComparison.Ordinal);
                string first = comma < 0 ? i.O : i.O.Substring(0, comma), rest = comma < 0 ? "" : i.O.Substring(comma + 2);
                if ((i.M == "xor" || i.M == "sub") && first == "ecx" && rest == "ecx") return false;
                if (Regex.IsMatch(rest, @"\b(ecx|cx|cl)\b") || (first.Contains("[") && Regex.IsMatch(first, @"\becx\b"))) return true;
                if (first == "ecx") return i.M != "mov" && i.M != "lea" && i.M != "pop" && i.M != "movzx" && i.M != "movsx";
                va += i.Size;
            }
            return false;
        }

        static void CtorDtor(Dictionary<long, string> vtableOwner)
        {
            var store = new Regex(@"^dword ptr \[(e[a-z]{2})\], (0x[0-9a-f]+)$");
            foreach (var e in entries.Values)
            {
                if (e.Body == null || e.Body.Bad != null || e.Verdict == "rechazada") continue;
                if (!e.Body.Insns.Values.Any(i => i.M == "mov" && store.IsMatch(i.O) && vtableOwner.ContainsKey(Imm(store.Match(i.O).Groups[2].Value)))) continue;
                var state = ThisFlow(e.Va, e.Body);
                var written = new List<string>();
                foreach (var i in e.Body.Insns.Values)
                {
                    var m = store.Match(i.O);
                    int s, r = m.Success ? Reg(m.Groups[1].Value) : -1;
                    string owner;
                    if (i.M == "mov" && r >= 0 && state.TryGetValue(i.Va, out s) && (s & (1 << r)) != 0 && vtableOwner.TryGetValue(Imm(m.Groups[2].Value), out owner))
                        written.Add(owner);
                }
                if (written.Count == 0) continue;
                var set = written.Distinct().ToList();
                var top = MostDerived(set);
                if (top == null) continue;
                var ordered = e.Body.Insns.Values.ToList();
                bool returnsThis = ordered.Where(i => i.M == "ret").All(ret =>
                {
                    int s; return state.TryGetValue(ret.Va, out s) && (s & 1) != 0;
                }) && ordered.Any(i => i.M == "ret");
                e.Role = returnsThis ? "constructor" : "ctor_o_dtor";
                string evidence = "escribe la vtable de " + top + " en this" + (set.Count > 1 ? " (y " + (set.Count - 1) + " de sus bases)" : "");
                // Una escritura en this prueba la clase mejor que un slot heredado o compartido.
                if (e.Owner != "" && e.Confidence != "alta" && Derives(top, e.Owner)) e.Owner = "";
                if (e.Owner != "" && e.Owner != top) { e.OwnerEvidence += "; ademas " + evidence; continue; }
                e.Owner = ""; Assign(e, top, "alta", evidence);
            }
        }

        static void PropagateThis()
        {
            var callers = new Dictionary<long, Dictionary<long, string>>();
            foreach (var e in entries.Values.Where(e => e.Owner != "" && e.Confidence != "baja" && e.Body != null && e.Body.Bad == null && e.Verdict != "rechazada").ToList())
            {
                var state = ThisFlow(e.Va, e.Body);
                foreach (var i in e.Body.Insns.Values)
                {
                    int s; long t;
                    if ((i.M != "call" && i.M != "jmp") || (t = Imm(i.O)) < 0 || !entries.ContainsKey(t) || t == e.Va || !state.TryGetValue(i.Va, out s) || (s & 2) == 0) continue;
                    // ecx debe haberse puesto a this junto a la llamada (o ser el de entrada en un salto de cola).
                    if (i.M == "call" && !e.Body.Insns.Values.Where(x => x.Va < i.Va && x.Va >= i.Va - 24).Any(x => x.M == "mov" && x.O.StartsWith("ecx, e") && x.O.Length == 8)) continue;
                    Dictionary<long, string> d;
                    if (!callers.TryGetValue(t, out d)) callers[t] = d = new Dictionary<long, string>();
                    d[e.Va] = e.Owner;
                }
            }
            foreach (var pair in callers)
            {
                var e = entries[pair.Key];
                if (e.Owner != "" || e.Verdict == "rechazada") continue;
                if (e.Body == null) e.Body = Walk(e.Va, new HashSet<long>(entries.Keys));
                if (e.Body.Bad != null || !UsesEcx(e.Body, e.Va)) continue;
                var set = pair.Value.Values.Distinct().ToList();
                var owner = CommonBase(set);
                if (owner == null) { if (e.OwnerEvidence == "") e.OwnerEvidence = "recibe this de clases no relacionadas: " + set.Count; continue; }
                Assign(e, owner, pair.Value.Count >= 3 ? "media" : "baja", "recibe this de " + pair.Value.Count + " funcion(es) de la clase (puede ser de una base)");
            }
        }

        // ---------------------------------------------------------------- (3) nombres
        static string CString(long va)
        {
            int o = Offset(va);
            if (o < 0 || InText(va)) return null;
            int n = 0;
            while (n < 200 && o + n < image.Length && image[o + n] >= 32 && image[o + n] < 127) n++;
            return n < 5 || n >= 200 || image[o + n] != 0 ? null : Encoding.ASCII.GetString(image, o, n);
        }

        static void Name(long va, string name, string source)
        {
            Entry e;
            if (name == "" || !entries.TryGetValue(va, out e) || e.Verdict == "rechazada") return;
            foreach (var part in name.Split(new[] { ';', '|' }, StringSplitOptions.RemoveEmptyEntries))
            {
                if (e.Name == "") { e.Name = part; e.NameSource = source; }
                else if (!e.Name.Split('|').Contains(part)) { e.Name += "|" + part; e.NameSource += "|" + source; }
            }
        }

        static void Names(string map)
        {
            foreach (var e in entries.Values.Where(e => e.SdkNames != "")) Name(e.Va, e.SdkNames, "code_addresses.sdk_names");
            foreach (var r in Csv.Read(Path.Combine(map, "sdk_addresses.csv")).Where(r => r.Get("kind") == "function_reference"))
                Name(Csv.Hex(r.Get("va")), r.Get("name"), "SDK " + r.Get("file") + ":" + r.Get("line"));
            foreach (var r in Csv.Read(Path.Combine(map, "sdk_slot_crossrefs.csv")).Where(r => r.Get("match_kind") != "sdk_shared_virtual_target"))
                Name(Csv.Hex(r.Get("function_va")), r.Get("proposed_name"), r.Get("match_kind") + " " + r.Get("file") + ":" + r.Get("line"));
            foreach (var r in Csv.Read(Path.Combine(map, "plugin_iv_patterns.csv")).Where(r => r.Get("kind") == "function_start" && r.Get("matches") == "1" && r.Get("name") != ""))
                Name(Csv.Hex(r.Get("target_va")), (r.Get("owner") == "" ? "" : r.Get("owner") + "::") + r.Get("name"), "patron Plugin SDK " + r.Get("file") + ":" + r.Get("line"));

            // Cadenas "Clase::Metodo" usadas por una sola funcion que ademas no usa otra distinta.
            var qualified = new Regex(@"^((?:[A-Za-z_]\w*::)+~?[A-Za-z_]\w*)(?:\(\))?(?=$|[\s:\-,(\[])");
            var users = new Dictionary<string, HashSet<long>>();
            var used = new Dictionary<long, HashSet<string>>();
            foreach (var e in entries.Values)
            {
                if (e.Body == null || e.Body.Bad != null || e.Verdict == "rechazada") continue;
                foreach (var i in e.Body.Insns.Values)
                    for (long r = i.Va + 1; r + 4 <= i.Va + i.Size; r++)
                    {
                        if (!relocs.Contains(r)) continue;
                        var text = CString(U32(r));
                        if (text == null) continue;
                        var m = qualified.Match(text);
                        if (!m.Success || m.Groups[1].Value.StartsWith("std::")) continue;
                        var name = m.Groups[1].Value;
                        if (!users.ContainsKey(name)) users[name] = new HashSet<long>();
                        users[name].Add(e.Va);
                        if (!used.ContainsKey(e.Va)) used[e.Va] = new HashSet<string>();
                        used[e.Va].Add(name);
                    }
            }
            foreach (var pair in used)
                if (pair.Value.Count == 1 && users[pair.Value.First()].Count == 1)
                    Name(pair.Key, pair.Value.First(), "cadena unica en el cuerpo");
        }

        // ---------------------------------------------------------------- ejecucion
        public static int Run(string root, string exe, string capstone, string outDir)
        {
            if (LoadLibrary(capstone) == IntPtr.Zero) throw new InvalidOperationException("No se pudo cargar capstone.dll (proceso de 64 bits).");
            if (cs_open(3 /* x86 */, 4 /* 32 bits */, out cs) != 0) throw new InvalidOperationException("cs_open fallo.");
            buffer = Marshal.AllocHGlobal(16);
            LoadImage(exe);
            var map = Path.Combine(root, "docs", "MemoryMap");
            foreach (var r in Csv.Read(Path.Combine(map, "code_addresses.csv")))
            {
                long va = Csv.Hex(r.Get("va"));
                if (InText(va))
                    entries[va] = new Entry { Va = va, Status = r.Get("status"), Strength = r.Get("strength"), Source = r.Get("source"), SdkNames = r.Get("sdk_names") };
            }
            foreach (var r in Csv.Read(Path.Combine(map, "classes.csv")))
                bases[r.Get("name")] = new HashSet<string>(r.Get("bases").Split(new[] { ';' }, StringSplitOptions.RemoveEmptyEntries));

            var vtableOwner = new Dictionary<long, string>();
            // Los slots cuentan como referencia en la validacion; las clases se asignan despues, con los cuerpos.
            foreach (var r in Csv.Read(Path.Combine(map, "virtual_slots.csv")))
            {
                Entry e;
                if (entries.TryGetValue(Csv.Hex(r.Get("function_va")), out e)) e.Slots++;
            }
            Validate();
            foreach (var e in entries.Values) e.Slots = 0;
            VtableOwners(map, vtableOwner);
            CtorDtor(vtableOwner);
            PropagateThis();
            Names(map);
            Report(map, outDir);
            return 0;
        }

        static void Report(string map, string outDir)
        {
            var rows = entries.Values.Where(e => e.Status != "ghidra_candidate" || e.Owner != "" || e.Name != "").OrderBy(e => e.Va).ToList();
            Csv.Write(Path.Combine(outDir, "catalog_validation.csv"),
                new[] { "va", "rva", "entry_status", "strength", "verdict", "reason", "shape", "body_bytes", "call_refs", "data_refs", "code_refs", "vtable_slots", "jump_refs",
                        "owner", "owner_confidence", "owner_evidence", "role", "name_candidate", "name_source" },
                rows.Select(e => (IList<string>)new[]
                {
                    Hx(e.Va), Hx(e.Va - Repo.ImageBase), e.Status, e.Strength, e.Verdict, e.Reason, e.Shape, e.Body == null ? "" : e.Body.Bytes.ToString(),
                    e.Calls.ToString(), e.Data.ToString(), e.CodePtr.ToString(), e.Slots.ToString(), e.Jumps.ToString(),
                    e.Owner, e.Confidence, e.OwnerEvidence, e.Role, e.Name, e.NameSource
                }));

            var previous = Csv.Read(Path.Combine(map, "function_classification.csv"));
            var hadOwner = new HashSet<long>(previous.Where(r => r.Get("owners") != "").Select(r => Csv.Hex(r.Get("va"))));
            int hadName = entries.Values.Count(e => e.SdkNames != "");
            var owned = entries.Values.Where(e => e.Owner != "").ToList();
            var named = entries.Values.Where(e => e.Name != "").ToList();

            var md = new StringBuilder("# Validación del catálogo, clases y nombres\n\n");
            md.AppendFormat("Generado por `tools/ReIV.Tools/CatalogValidation.cs` sobre el EXE canónico (SHA-256 `{0}`). Sólo análisis estático (capstone). No modifica los CSV existentes; el detalle está en [catalog_validation.csv](catalog_validation.csv). No editar a mano.\n\n", ExeSha);
            md.Append("## Candidatas\n\n| Origen | Confirmada | Probable | Rechazada | Total |\n| --- | ---: | ---: | ---: | ---: |\n");
            Func<string, List<Entry>, string> line = (label, l) => string.Format("| {0} | {1} | {2} | {3} | {4} |\n", label,
                l.Count(e => e.Verdict == "confirmada"), l.Count(e => e.Verdict == "probable"), l.Count(e => e.Verdict == "rechazada"), l.Count);
            foreach (var g in entries.Values.Where(e => e.Status != "ghidra_candidate").GroupBy(e => e.Status).OrderByDescending(g => g.Count()))
                md.Append(line("`" + g.Key + "`", g.ToList()));
            var statics = entries.Values.Where(e => e.Status == "static_entry_candidate").ToList();
            md.Append("\n| Estáticas por fuerza previa | Confirmada | Probable | Rechazada | Total |\n| --- | ---: | ---: | ---: | ---: |\n");
            foreach (var s in new[] { "fuerte", "media", "debil" }) md.Append(line(s, statics.Where(e => e.Strength == s).ToList()));
            md.Append("\n| Forma de las estáticas no rechazadas | Entradas |\n| --- | ---: |\n");
            foreach (var g in statics.Where(e => e.Verdict != "rechazada").GroupBy(e => e.Shape).OrderByDescending(g => g.Count()))
                md.AppendFormat("| `{0}` | {1} |\n", g.Key, g.Count());
            md.Append("\n| Motivo de rechazo (todas las candidatas) | Entradas |\n| --- | ---: |\n");
            foreach (var g in entries.Values.Where(e => e.Verdict == "rechazada").GroupBy(e => Regex.Replace(e.Reason, @" en 0x[0-9a-f]+", "")).OrderByDescending(g => g.Count()))
                md.AppendFormat("| {0} | {1} |\n", g.Key, g.Count());

            md.Append("\nCriterios. **Confirmada:** recorrido que termina bien, sin instrucciones no válidas, sin relocaciones partidas ni solape desalineado; con llamada directa, puntero relocado o slot; y con relleno previo o alineación a 16. **Probable:** recorrido válido al que falta una de las dos cosas. **Rechazada:** el resto. Una entrada confirmada es un punto de entrada de código, no necesariamente una función C++ (ver formas).\n");

            md.Append("\n## Antes y después\n\n| Medida | Antes | Después |\n| --- | ---: | ---: |\n");
            md.AppendFormat("| Candidatas sin validar (confirmadas quedan validadas; probables siguen abiertas) | {0} | {1} |\n", entries.Values.Count(e => e.Status != "ghidra_candidate"), entries.Values.Count(e => e.Verdict == "probable"));
            md.AppendFormat("| Entradas con clase propietaria | {0} | {1} (unión con las anteriores; {2} nuevas) |\n", hadOwner.Count, hadOwner.Union(owned.Select(e => e.Va)).Count(), owned.Count(e => !hadOwner.Contains(e.Va)));
            md.AppendFormat("| Entradas con nombre de referencia | {0} | {1} |\n", hadName, named.Count);

            md.Append("\n## Clases asignadas\n\n| Evidencia | Alta | Media | Baja | Total |\n| --- | ---: | ---: | ---: | ---: |\n");
            foreach (var g in owned.GroupBy(e => e.OwnerEvidence.StartsWith("slot") ? "slot de vtable" : e.OwnerEvidence.StartsWith("escribe") ? "ctor/dtor (escribe vtable)" : "propagación de this"))
                md.AppendFormat("| {0} | {1} | {2} | {3} | {4} |\n", g.Key, g.Count(e => e.Confidence == "alta"), g.Count(e => e.Confidence == "media"), g.Count(e => e.Confidence == "baja"), g.Count());
            md.AppendFormat("\nSin decidir: {0} funciones compartidas por vtables sin base común y {1} que reciben `this` de clases no relacionadas.\n",
                entries.Values.Count(e => e.Owner == "" && e.OwnerEvidence.StartsWith("en vtables")), entries.Values.Count(e => e.Owner == "" && e.OwnerEvidence.StartsWith("recibe")));
            md.Append("\n## Nombres candidatos\n\n| Fuente | Entradas |\n| --- | ---: |\n");
            foreach (var g in named.GroupBy(e => e.NameSource.Split('|')[0].Split(new[] { " contrib" }, StringSplitOptions.None)[0]).OrderByDescending(g => g.Count()))
                md.AppendFormat("| {0} | {1} |\n", g.Key, g.Count());
            md.AppendFormat("\n{0} entradas tienen más de un nombre candidato (separados por `|`): no se elige ninguno.\n", named.Count(e => e.Name.Contains("|")));

            md.Append("\n## No decidible automáticamente\n\n- Las «probable»: sólo saltos o ninguna referencia, sin alineación, o flujo que continúa en otra entrada (límite de función incierto).\n- Funciones sin retorno y punteros calculados en ejecución pueden alargar u ocultar cuerpos.\n- La clase por slot indica quién hereda o comparte el cuerpo (ICF puede plegar funciones idénticas); por `this` es una cota superior, puede ser de una base.\n- Los nombres son candidatos: ninguno está validado semánticamente. Firmas y convenciones no se deducen.\n- Las entradas de Ghidra no se revalidan.\n");
            md.Append("\n## Integración\n\nAñadir `<Compile Include=\"CatalogValidation.cs\" />` a `ReIV.Tools.csproj` y en `Program.cs` un comando que llame a `CatalogValidation.Run(root, exe, capstone, Path.Combine(root, \"docs\", \"MemoryMap\"))`. Para fusionar, unir `catalog_validation.csv` por `va` (en `contrib/build-memory-map.py` o en la clasificación), conservando `confidence` y marcando los nombres como candidatos.\n");
            Repo.WriteText(Path.Combine(outDir, "CatalogValidation.md"), md.ToString());
            Console.WriteLine(md.ToString());
        }

#if STANDALONE
        static int Main(string[] args)
        {
            var root = Repo.FindRoot(args[0]);
            return Run(root, args[1], args[2], args.Length > 3 ? args[3] : Path.Combine(root, "docs", "MemoryMap"));
        }
#endif
    }
}
