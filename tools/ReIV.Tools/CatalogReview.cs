// Revision de las candidatas «probable» de catalog_validation.csv sobre el EXE canonico: profundidad de pila,
// relleno previo, referencias reubicadas y tablas de ambito SEH. Genera docs/MemoryMap/catalog_review.csv.
// Solo lee el EXE y los CSV; no modifica el juego. capstone.dll (x64) por P/Invoke.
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
    public static class CatalogReview
    {
        const string ExeSha = "ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c";
        const string Ok = "confirmada", No = "rechazada", Maybe = "probable";

        [DllImport("kernel32", CharSet = CharSet.Unicode)] static extern IntPtr LoadLibrary(string path);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern int cs_open(int arch, int mode, out IntPtr handle);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern IntPtr cs_disasm(IntPtr handle, IntPtr code, IntPtr size, ulong address, IntPtr count, out IntPtr insn);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern void cs_free(IntPtr insn, IntPtr count);

        sealed class Ins { public int Size; public string M, O; }
        sealed class Sec { public long Va, VSize, Raw, RawSize; public uint Flags; public string Name; }
        struct Exit { public long Va; public string Kind; public int? Depth; public long? Target; }
        sealed class Flow { public Dictionary<long, int?> Insns = new Dictionary<long, int?>(); public List<Exit> Exits = new List<Exit>(); public long? Neg; }
        sealed class Origin { public long Start, Va; public string Kind; public int? Depth; }

        static IntPtr cs, buffer;
        static byte[] image;
        static long textVa, textEnd;
        static readonly List<Sec> sections = new List<Sec>();
        static readonly HashSet<long> relocs = new HashSet<long>();
        static readonly Dictionary<long, Ins> cache = new Dictionary<long, Ins>();
        static readonly Dictionary<long, int?> popped = new Dictionary<long, int?>();
        static readonly Dictionary<long, List<long>> pointers = new Dictionary<long, List<long>>();     // destino en .text -> reubicaciones
        static readonly Dictionary<long, List<long>> dataReferences = new Dictionary<long, List<long>>();     // dato -> reubicaciones en .text
        static HashSet<long> confirmed;      // conjunto inicial de entradas firmes
        static HashSet<long> firm, pending;
        static List<long> firmSorted;
        static Dictionary<long, Dictionary<string, string>> rows;

        // ---------------------------------------------------------------- imagen
        static int Offset(long va)
        {
            foreach (var s in sections) if (va >= s.Va && va < s.Va + s.RawSize) return (int)(va - s.Va + s.Raw);
            return -1;
        }
        static string SectionName(long va)
        {
            foreach (var s in sections) if (va >= s.Va && va < s.Va + Math.Max(s.VSize, s.RawSize)) return s.Name;
            return null;
        }
        static int B(long va) { int o = Offset(va); return o < 0 ? -1 : image[o]; }
        static long U32(long va) { int o = Offset(va); return o < 0 || o + 4 > image.Length ? -1 : BitConverter.ToUInt32(image, o); }
        static bool InText(long va) { return va >= textVa && va < textEnd; }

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
                sections.Add(new Sec
                {
                    Name = Encoding.ASCII.GetString(image, p, 8).TrimEnd('\0'),
                    VSize = BitConverter.ToUInt32(image, p + 8), Va = Repo.ImageBase + BitConverter.ToUInt32(image, p + 12),
                    RawSize = BitConverter.ToUInt32(image, p + 16), Raw = BitConverter.ToUInt32(image, p + 20), Flags = BitConverter.ToUInt32(image, p + 36)
                });
            }
            var text = sections.First(s => (s.Flags & 0x20000000) != 0);
            textVa = text.Va; textEnd = text.Va + Math.Min(text.VSize, text.RawSize);
            long rva = BitConverter.ToUInt32(image, pe + 24 + 96 + 40), size = BitConverter.ToUInt32(image, pe + 24 + 96 + 44);
            int pos = Offset(Repo.ImageBase + rva), end = pos + (int)size;
            while (pos + 8 <= end)
            {
                uint page = BitConverter.ToUInt32(image, pos), block = BitConverter.ToUInt32(image, pos + 4);
                if (block < 8) break;
                for (int i = 8; i < block - 1; i += 2)
                {
                    int item = BitConverter.ToUInt16(image, pos + i);
                    if (item >> 12 == 3) relocs.Add(Repo.ImageBase + page + (item & 0xFFF));
                }
                pos += (int)block;
            }
            foreach (var a in relocs.OrderBy(x => x))
            {
                long v = U32(a);
                if (InText(v)) Add(pointers, v, a);
                else if (InText(a)) Add(dataReferences, v, a);
            }
        }

        static void Add(Dictionary<long, List<long>> map, long key, long value)
        {
            List<long> list;
            if (!map.TryGetValue(key, out list)) map[key] = list = new List<long>();
            list.Add(value);
        }

        // ---------------------------------------------------------------- desensamblado
        static Ins Decode(long va)
        {
            Ins ins;
            if (cache.TryGetValue(va, out ins)) return ins;
            if (InText(va))
            {
                int off = Offset(va);
                int length = Math.Min(16, image.Length - off);
                Marshal.Copy(image, off, buffer, length);
                IntPtr p;
                if ((long)cs_disasm(cs, buffer, (IntPtr)length, (ulong)va, (IntPtr)1, out p) == 1)
                {
                    ins = new Ins { Size = (ushort)Marshal.ReadInt16(p, 16), M = Marshal.PtrToStringAnsi(p + 42), O = Marshal.PtrToStringAnsi(p + 74) };
                    cs_free(p, (IntPtr)1);
                }
            }
            cache[va] = ins;
            return ins;
        }

        static long? Imm(string s)
        {
            if (s.Length == 0) return null;
            bool negative = s[0] == '-';
            if (negative) s = s.Substring(1);
            long v;
            bool ok = s.StartsWith("0x", StringComparison.Ordinal)
                ? long.TryParse(s.Substring(2), NumberStyles.AllowHexSpecifier, CultureInfo.InvariantCulture, out v)
                : long.TryParse(s, NumberStyles.None, CultureInfo.InvariantCulture, out v);
            return ok ? (negative ? -v : v) : (long?)null;
        }

        static bool IsJump(string m) { return m[0] == 'j' || m.StartsWith("loop", StringComparison.Ordinal); }

        static List<long> JumpTable(string op)
        {
            var result = new List<long>();
            var match = Regex.Match(op, @"\*4 \+ (0x[0-9a-f]+)\]");
            if (!match.Success) return result;
            long at = Imm(match.Groups[1].Value).Value;
            while (result.Count < 1024 && relocs.Contains(at) && InText(U32(at))) { result.Add(U32(at)); at += 4; }
            return result;
        }

        /// <summary>Bytes que desapila el ret de la funcion llamada, o null si no se puede determinar.</summary>
        static int? CalleePop(long target, List<long> seen)
        {
            int? known;
            if (popped.TryGetValue(target, out known)) return known;
            if (seen.Contains(target) || seen.Count > 6) return null;
            var results = new HashSet<int?>();
            bool bad = false;
            var work = new List<long> { target };
            var visited = new HashSet<long>();
            while (work.Count > 0 && visited.Count < 3000)
            {
                long va = work[work.Count - 1];
                work.RemoveAt(work.Count - 1);
                while (!visited.Contains(va))
                {
                    var i = Decode(va);
                    if (i == null) { bad = true; break; }
                    visited.Add(va);
                    if (i.M == "int3") break;
                    if (i.M == "ret") { results.Add(i.O.Length > 0 ? (int?)Imm(i.O) : 0); break; }
                    if (i.M == "jmp")
                    {
                        var d = Imm(i.O);
                        if (d == null)
                        {
                            var table = JumpTable(i.O);
                            if (table.Count > 0) work.AddRange(table); else bad = true;
                            break;
                        }
                        if (confirmed.Contains(d.Value) && d.Value != target)
                        {
                            var r = CalleePop(d.Value, new List<long>(seen) { target });
                            if (r == null) bad = true; else results.Add(r);
                            break;
                        }
                        va = d.Value;
                        continue;
                    }
                    if (IsJump(i.M)) { var d = Imm(i.O); if (d != null) work.Add(d.Value); }
                    va += i.Size;
                }
            }
            int? result = results.Count == 1 && !bad ? results.First() : null;
            popped[target] = result;
            return result;
        }

        /// <summary>Prologos y epilogos SEH/EH auxiliares que reescriben el marco del llamador.</summary>
        static bool IsFrameHelper(long t)
        {
            for (int k = 0; k < 12; k++)
            {
                var i = Decode(t);
                if (i == null) return false;
                if (i.M == "push" && i.O.StartsWith("dword ptr fs:", StringComparison.Ordinal)) return true;
                if (i.M == "mov" && i.O.StartsWith("dword ptr fs:", StringComparison.Ordinal) && Decode(t + i.Size) != null) return true;
                if (i.M == "ret" || i.M == "jmp" || i.M == "call") return false;
                t += i.Size;
            }
            return false;
        }

        static Flow Walk(long entry, HashSet<long> stops, HashSet<long> moreStops)
        {
            Func<long, bool> stop = t => stops.Contains(t) || moreStops != null && moreStops.Contains(t);
            var flow = new Flow();
            var st = flow.Insns;
            var work = new List<Tuple<long, int?, int?>> { Tuple.Create(entry, (int?)0, (int?)null) };
            while (work.Count > 0 && st.Count < 20000)
            {
                var item = work[work.Count - 1];
                work.RemoveAt(work.Count - 1);
                long va = item.Item1;
                int? d = item.Item2, fr = item.Item3;
                while (true)
                {
                    int? previous;
                    if (st.TryGetValue(va, out previous))
                    {
                        if (previous != null && d != null && previous != d) flow.Exits.Add(new Exit { Va = va, Kind = "conflict", Depth = d });
                        break;
                    }
                    var i = Decode(va);
                    if (i == null) { flow.Exits.Add(new Exit { Va = va, Kind = "bad", Depth = d }); break; }
                    string m = i.M, op = i.O;
                    if (m == "int3") break;
                    st[va] = d;
                    int? nd = d;
                    if (m == "ret") { flow.Exits.Add(new Exit { Va = va, Kind = "ret", Depth = d }); break; }
                    if (m == "push" || m == "pushfd" || m == "pushf") nd = d + 4;
                    else if (m == "pushal") nd = d + 32;
                    else if (m == "popal") nd = d - 32;
                    else if (m == "pop" || m == "popfd" || m == "popf") { nd = d - 4; if (op == "esp") nd = null; }
                    else if ((m == "sub" || m == "add") && op.StartsWith("esp, ", StringComparison.Ordinal))
                    {
                        var k = Imm(op.Substring(5));
                        if (k == null || d == null) nd = null;
                        else
                        {
                            long value = k.Value >= 0x80000000L ? k.Value - (1L << 32) : k.Value;
                            nd = unchecked((int)(m == "sub" ? d.Value + value : d.Value - value));
                        }
                    }
                    else if (m == "mov" && op == "ebp, esp") fr = d;
                    else if (m == "mov" && op == "esp, ebp") nd = fr;
                    else if (m == "leave") nd = fr - 4;
                    else if (m == "enter") { fr = d + 4; nd = null; }
                    else if ((m == "and" || m == "lea" || m == "mov" || m == "xchg") && op.StartsWith("esp", StringComparison.Ordinal))
                    {
                        var mm = Regex.Match(op, @"^esp, \[(esp|ebp)(?: ([+-]) (0x[0-9a-f]+|\d+))?\]$");
                        if (m == "lea" && mm.Success)
                        {
                            int k = mm.Groups[3].Success ? unchecked((int)Imm(mm.Groups[3].Value).Value) : 0;
                            if (mm.Groups[2].Value == "-") k = -k;
                            nd = (mm.Groups[1].Value == "esp" ? d : fr) - k;
                        }
                        else nd = null;
                    }
                    else if (m == "call")
                    {
                        var t = Imm(op);
                        if (t == null || IsFrameHelper(t.Value)) nd = null;
                        else
                        {
                            var k = CalleePop(t.Value, new List<long>());
                            if (k == null) nd = null;
                            else if (d != null) nd = d - k;
                        }
                    }
                    else if (m == "jmp")
                    {
                        var t = Imm(op);
                        if (t == null)
                        {
                            var table = JumpTable(op);
                            if (table.Count > 0) work.AddRange(table.Select(x => Tuple.Create(x, d, fr)));
                            else flow.Exits.Add(new Exit { Va = va, Kind = "ijmp", Depth = d });
                            break;
                        }
                        long to = t.Value;
                        if (to != entry && (stop(to) || to < entry || to - entry > 0x8000 || ((to & 15) == 0 && B(to - 1) == 0xCC)))
                        {
                            flow.Exits.Add(new Exit { Va = va, Kind = "jmp", Depth = d, Target = to });
                            break;
                        }
                        va = to;
                        continue;
                    }
                    else if (IsJump(m))
                    {
                        var t = Imm(op);
                        if (t != null && t.Value != entry && stop(t.Value)) flow.Exits.Add(new Exit { Va = va, Kind = "jcc", Depth = d, Target = t });
                        else if (t != null) work.Add(Tuple.Create(t.Value, d, fr));
                    }
                    if (nd != null && nd < 0 && flow.Neg == null) flow.Neg = va;
                    d = nd;
                    va += i.Size;
                    if (va != entry && stop(va)) { flow.Exits.Add(new Exit { Va = va, Kind = "fall", Depth = d, Target = va }); break; }
                }
            }
            return flow;
        }

        // ---------------------------------------------------------------- criterios
        /// <summary>Relleno o final de flujo que precede a la entrada: cc, alin (nop/lea), fin u otro.</summary>
        static string Padding(long x)
        {
            var p = new byte[8];
            Array.Copy(image, Offset(x) - 8, p, 0, 8);
            if (p[7] == 0xCC) return "cc";
            if ((x & 15) == 0 && EndsWithFiller(p)) return "alin";
            return p[7] == 0xC3 || p[5] == 0xC2 || p[3] == 0xE9 || p[6] == 0xEB || p[2] == 0xFF && p[3] == 0x25 ? "fin" : "otro";
        }

        static readonly byte[][] Fillers =
        {
            new byte[] { 0x8D, 0xA4, 0x24, 0, 0, 0, 0 }, new byte[] { 0x8D, 0x9B, 0, 0, 0, 0 }, new byte[] { 0x8D, 0x64, 0x24, 0 },
            new byte[] { 0x8D, 0x49, 0 }, new byte[] { 0x66, 0x90 }, new byte[] { 0x8B, 0xFF }, new byte[] { 0x90 }
        };

        static bool EndsWithFiller(byte[] p)
        {
            // Como `$` en la expresion original: tambien admite un salto de linea (0x0a) final.
            foreach (int end in p[p.Length - 1] == 0x0A ? new[] { p.Length, p.Length - 1 } : new[] { p.Length })
                foreach (var f in Fillers)
                    if (end >= f.Length && Enumerable.Range(0, f.Length).All(i => p[end - f.Length + i] == f[i])) return true;
            return false;
        }

        static string Balanced(List<Exit> exits)
        {
            if (exits.Any(e => e.Kind == "ret" && e.Depth != null && e.Depth != 0)) return "no";
            var ends = exits.Where(e => e.Kind == "ret" || e.Kind == "jmp").ToList();
            return ends.Count > 0 && ends.All(e => e.Depth == 0) ? "si" : "?";
        }

        static bool Scope(long a, out long push, out long table, out string what)
        {
            push = table = 0; what = "";
            for (long t = a - 16; t > a - 260; t -= 4)
            {
                List<long> list;
                if (!dataReferences.TryGetValue(t, out list)) continue;
                foreach (var s in list)
                {
                    long r = (a - t - 16) % 12;
                    if (B(s - 1) == 0x68 && (r == 4 || r == 8)) { push = s - 1; table = t; what = r == 4 ? "filtro" : "manejador"; return true; }
                }
            }
            return false;
        }

        static bool TextPointerTable(long a) { return new[] { -8, -4, 4, 8 }.Any(d => InText(U32(a + d))); }

        static Tuple<string, string> Verdict(string verdict, string format, params object[] args)
        {
            return Tuple.Create(verdict, string.Format(CultureInfo.InvariantCulture, format, args));
        }

        static Tuple<string, string> Decide(long x, Dictionary<long, List<Origin>> origins)
        {
            var row = rows[x];
            var flow = Walk(x, firm, pending);
            string p = Padding(x), balance = Balanced(flow.Exits);
            List<long> refs;
            if (!pointers.TryGetValue(x, out refs)) refs = new List<long>();

            // tablas de switch o de saltos dentro de .text
            foreach (var a in refs)
            {
                if (SectionName(a) != ".text") continue;
                if (B(a - 3) == 0x0F && B(a - 2) == 0xB6) return Verdict(No, "no es codigo: tabla de indices de switch leida con movzx en 0x{0:x8}", a - 3);
                if (B(a - 3) == 0xFF && B(a - 2) == 0x24) return Verdict(No, "no es codigo: tabla de saltos usada en 0x{0:x8}", a - 3);
            }

            if (row.Get("reason").Contains("solo referencias"))
            {
                List<Origin> from;
                if (!origins.TryGetValue(x, out from)) from = new List<Origin>();
                if (flow.Neg != null) return Verdict(No, "bloque interno: en 0x{0:x8} desapila lo que no apilo (pila del llamador ajeno)", flow.Neg.Value);
                var bad = from.Where(o => o.Kind != "jmp" || o.Depth != null && o.Depth != 0).ToList();
                if (bad.Count > 0 && p != "cc")
                {
                    var o = bad[0];
                    var why = o.Depth != null && o.Depth != 0 ? "con " + o.Depth + " bytes aun en la pila" : o.Kind == "jcc" ? "por salto condicional" : "por caida secuencial";
                    return Verdict(No, "bloque interno de 0x{0:x8}: se llega desde 0x{1:x8} {2}", o.Start, o.Va, why);
                }
                if (p == "alin") return Verdict(No, "cabeza de bucle/bloque: precedida por relleno nop/lea de alineacion (0x{0:x8} salta dentro de la misma funcion)", from.Count > 0 ? from[0].Va : 0L);
                var good = from.Where(o => firm.Contains(o.Start) && o.Kind == "jmp" && o.Depth == 0).ToList();
                var any = from.Where(o => firm.Contains(o.Start) && o.Kind == "jmp").ToList();
                if (bad.Count == 0 && p == "cc" && balance != "no")
                {
                    if (good.Count > 0) return Verdict(Ok, "destino de salto de cola desde 0x{0:x8} (jmp 0x{1:x8} con pila restaurada) y separada por int3", good[0].Start, good[0].Va);
                    if (any.Count > 0 && balance == "si") return Verdict(Ok, "cuerpo equilibrado, separado por int3 y destino de jmp desde 0x{0:x8}", any[0].Va);
                }
                if (bad.Count == 0 && good.Count > 0 && balance == "si" && (p == "fin" || p == "otro"))
                {
                    long s = good[0].Start, low = Math.Min(s, x), high = Math.Max(s, x);
                    int first = UpperBound(firmSorted, low), last = LowerBound(firmSorted, high);
                    if (first < last && p == "fin") return Verdict(Ok, "salto de cola desde 0x{0:x8} (pila restaurada), tras fin de flujo y con la funcion 0x{1:x8} en medio", good[0].Va, firmSorted[first]);
                }
                if (from.Count == 0) return Tuple.Create(Maybe, "sin origen de salto verificable");
                return Verdict(Maybe, "referenciada solo por jmp; profundidad de pila o separacion no concluyentes (relleno={0}, equilibrio={1})", p, balance);
            }

            // otras candidatas
            foreach (var a in refs)
            {
                long push, table; string what;
                if (SectionName(a) == ".rdata" && Scope(a, out push, out table, out what))
                    return Verdict(Ok, "{0} SEH: ranura de la tabla de ambito 0x{1:x8} que registra el push de 0x{2:x8} (entrada de runtime, no funcion C++)", what, table, push);
            }
            bool called = int.Parse(row.Get("call_refs"), CultureInfo.InvariantCulture) > 0;
            bool ended = p == "fin" || p == "cc";
            if (called && (ended || (x & 15) == 0)) return Verdict(Ok, "llamada directa desde codigo validado y el codigo anterior no cae en ella ({0})", p);
            if (called && p == "otro") return Tuple.Create(Ok, "llamada directa desde codigo validado (entrada secundaria; el codigo previo puede caer en ella)");
            if (p == "cc" && refs.Count > 0) return Verdict(Ok, "separada por int3 y direccion almacenada en 0x{0:x8}; la otra entrada que alcanza es interior o compartida", refs[0]);
            if (refs.Count > 0 && ended)
            {
                long a = refs[0];
                if (SectionName(a) == ".text") return Verdict(Ok, "direccion tomada por el codigo en 0x{0:x8} y precedida de fin de flujo", a);
                if (TextPointerTable(a)) return Verdict(Ok, "entrada de tabla de punteros a codigo ({0} 0x{1:x8}) precedida de fin de flujo", SectionName(a), a);
            }
            if (refs.Count == 0 && !called)
            {
                if (flow.Neg != null) return Verdict(No, "sin referencias y desapila lo que no apilo (0x{0:x8}): trozo de otra funcion", flow.Neg.Value);
                int index = LowerBound(firmSorted, x);
                for (int k = Math.Max(0, index - 3); k < index; k++)
                    if (Walk(firmSorted[k], firm, null).Insns.ContainsKey(x))
                        return Verdict(No, "sin referencias e instruccion interior del flujo de 0x{0:x8}", firmSorted[k]);
                return Tuple.Create(Maybe, "sin ninguna referencia (ni llamada, salto ni puntero reubicado)");
            }
            return Tuple.Create(Maybe, row.Get("reason"));
        }

        static int LowerBound(List<long> list, long value) { int i = list.BinarySearch(value); return i < 0 ? ~i : i; }
        static int UpperBound(List<long> list, long value) { int i = list.BinarySearch(value); return i < 0 ? ~i : i + 1; }

        // ---------------------------------------------------------------- ejecucion
        public static int Run(string root, string exe, string capstone, string outDir)
        {
            if (LoadLibrary(capstone) == IntPtr.Zero) throw new InvalidOperationException("No se pudo cargar capstone.dll (proceso de 64 bits).");
            if (cs_open(3 /* x86 */, 4 /* 32 bits */, out cs) != 0) throw new InvalidOperationException("cs_open fallo.");
            buffer = Marshal.AllocHGlobal(16);
            LoadImage(exe);
            var map = Path.Combine(root, "docs", "MemoryMap");
            rows = Csv.Read(Path.Combine(map, "catalog_validation.csv")).ToDictionary(r => Csv.Hex(r.Get("va")));
            pending = new HashSet<long>(rows.Where(r => r.Value.Get("verdict") == Maybe).Select(r => r.Key));
            confirmed = new HashSet<long>(rows.Where(r => r.Value.Get("verdict") == Ok).Select(r => r.Key));
            foreach (var r in Csv.Read(Path.Combine(map, "code_addresses.csv")))
                if (r.Get("status") == "ghidra_candidate" && InText(Csv.Hex(r.Get("va")))) confirmed.Add(Csv.Hex(r.Get("va")));
            firm = new HashSet<long>(confirmed);
            int reviewed = pending.Count;

            var result = new SortedDictionary<long, Tuple<string, string>>();
            for (int round = 0; round < 8; round++)
            {
                firmSorted = firm.OrderBy(x => x).ToList();
                var origins = new Dictionary<long, List<Origin>>();
                foreach (var a in firm.Union(pending).OrderBy(x => x).ToList())
                    foreach (var e in Walk(a, firm, pending).Exits)
                        if (e.Target != null && e.Kind != "ret" && pending.Contains(e.Target.Value))
                        {
                            List<Origin> list;
                            if (!origins.TryGetValue(e.Target.Value, out list)) origins[e.Target.Value] = list = new List<Origin>();
                            list.Add(new Origin { Start = a, Va = e.Va, Kind = e.Kind, Depth = e.Depth });
                        }
                var decided = new List<KeyValuePair<long, Tuple<string, string>>>();
                foreach (var x in pending.OrderBy(v => v).ToList())
                {
                    var verdict = Decide(x, origins);
                    if (verdict.Item1 == Maybe) result[x] = verdict;
                    else decided.Add(new KeyValuePair<long, Tuple<string, string>>(x, verdict));
                }
                if (decided.Count == 0) break;
                foreach (var d in decided)
                {
                    result[d.Key] = d.Value;
                    pending.Remove(d.Key);
                    if (d.Value.Item1 == Ok) firm.Add(d.Key);
                }
            }
            if (result.Count != reviewed) throw new InvalidOperationException("Revision incompleta: " + result.Count + " de " + reviewed);

            Directory.CreateDirectory(outDir);
            Csv.Write(Path.Combine(outDir, "catalog_review.csv"),
                new[] { "va", "previous_verdict", "verdict", "reason", "previous_reason", "shape" },
                result.Select(p => (IList<string>)new[] { "0x" + p.Key.ToString("x8"), Maybe, p.Value.Item1, p.Value.Item2, rows[p.Key].Get("reason"), rows[p.Key].Get("shape") }));
            Console.WriteLine("CatalogReview: " + reviewed + " revisadas; confirmadas " + result.Values.Count(v => v.Item1 == Ok) +
                ", rechazadas " + result.Values.Count(v => v.Item1 == No) + ", probables " + result.Values.Count(v => v.Item1 == Maybe));
            return 0;
        }
    }
}
