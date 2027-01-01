// Separa CRT, codigo generado por el compilador y helpers dentro de las entradas sin procedencia identificada.
// Solo analisis estatico: lee el EXE canonico, las bibliotecas estaticas de MSVC y los CSV del mapa de memoria;
// escribe docs/MemoryMap/ProvenanceClasses.md y .csv. Desensambla con capstone.dll (x64): compilar con /platform:x64.
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;

namespace ReIV.Tools
{
    public static class ProvenanceClasses
    {
        const string ExeSha = "ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c";
        const string Unidentified = "Sin procedencia identificada";
        const string Vc2005 = "VC8.0SP1/";
        const int StrongBytes = 48, MediumBytes = 24, ReferencedBytes = 8;

        // ---------------------------------------------------------------- capstone
        [DllImport("kernel32", CharSet = CharSet.Unicode)] static extern IntPtr LoadLibrary(string path);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern int cs_open(int arch, int mode, out IntPtr handle);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern IntPtr cs_disasm(IntPtr handle, IntPtr code, IntPtr size, ulong address, IntPtr count, out IntPtr insn);
        [DllImport("capstone", CallingConvention = CallingConvention.Cdecl)] static extern void cs_free(IntPtr insn, IntPtr count);

        sealed class Ins { public long Va; public int Size; public string M; public string O; }
        static IntPtr cs, buffer;
        static readonly Dictionary<long, Ins> cache = new Dictionary<long, Ins>();

        // ---------------------------------------------------------------- imagen
        static byte[] image;
        static long textVa, textEnd;
        static readonly List<long[]> sections = new List<long[]>(); // va, vsize, rawoff, rawsize, flags
        static readonly HashSet<long> relocs = new HashSet<long>();

        static int Offset(long va)
        {
            foreach (var s in sections) if (va >= s[0] && va < s[0] + s[3]) return (int)(va - s[0] + s[2]);
            return -1;
        }
        static long U32(long va) { int o = Offset(va); return o < 0 || o + 4 > image.Length ? -1 : BitConverter.ToUInt32(image, o); }
        static int B(long va) { int o = Offset(va); return o < 0 ? -1 : image[o]; }
        static bool InText(long va) { return va >= textVa && va < textEnd; }
        static string Sha(byte[] b) { using (var h = SHA256.Create()) return BitConverter.ToString(h.ComputeHash(b)).Replace("-", "").ToLowerInvariant(); }
        static string Hx(long v) { return "0x" + v.ToString("x8"); }

        static void LoadImage(string exe)
        {
            image = File.ReadAllBytes(exe);
            if (Sha(image) != ExeSha) throw new InvalidOperationException("SHA-256 distinto del binario de referencia: " + exe);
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
                Marshal.Copy(image, off, buffer, Math.Min(16, image.Length - off));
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

        /// <summary>Instrucciones alcanzables desde la entrada (saltos condicionales y jmp cortos hacia delante), con limite.</summary>
        static List<Ins> Body(long entry, int limit)
        {
            var seen = new SortedDictionary<long, Ins>();
            var work = new Stack<long>();
            work.Push(entry);
            while (work.Count > 0 && seen.Count <= limit)
            {
                long va = work.Pop();
                while (!seen.ContainsKey(va) && seen.Count <= limit)
                {
                    var i = Decode(va);
                    if (i == null || i.M == "int3") break;
                    seen[va] = i;
                    if (i.M == "ret") break;
                    if (i.M == "jmp")
                    {
                        long t = Imm(i.O);
                        if (t > va && t - va < 0x80 && !(B(t - 1) == 0xCC)) { va = t; continue; }
                        break;
                    }
                    if (i.M[0] == 'j') { long t = Imm(i.O); if (t >= 0) work.Push(t); }
                    va += i.Size;
                }
            }
            return seen.Values.ToList();
        }

        // ---------------------------------------------------------------- bibliotecas COFF
        sealed class Ref { public int At; public bool Relative; public string Name; public int Addend; }
        sealed class Sig
        {
            public string Name, Member, Lib;
            public byte[] Bytes; public bool[] Mask; public int Fixed;
            public List<Ref> Refs = new List<Ref>();
            public HashSet<int> Dir32 = new HashSet<int>();
        }
        sealed class Lib { public string Label, Path, Sha; public int Members, Skipped, Functions; public HashSet<long> Matched = new HashSet<long>(); }

        static void ReadLibrary(Lib lib, List<Sig> sigs)
        {
            var d = File.ReadAllBytes(lib.Path);
            lib.Sha = Sha(d);
            if (Encoding.ASCII.GetString(d, 0, 8) != "!<arch>\n") throw new InvalidOperationException("No es un archivo COFF: " + lib.Path);
            byte[] longNames = new byte[0];
            for (int p = 8; p + 60 <= d.Length; )
            {
                string name = Encoding.ASCII.GetString(d, p, 16).TrimEnd();
                int size = int.Parse(Encoding.ASCII.GetString(d, p + 48, 10).Trim());
                int start = p + 60;
                p = start + size + (size & 1);
                if (name == "/") continue;
                if (name == "//") { longNames = new byte[size]; Array.Copy(d, start, longNames, 0, size); continue; }
                if (name.StartsWith("/"))
                {
                    int at = int.Parse(name.Substring(1)), end = at;
                    while (end < longNames.Length && longNames[end] != 0 && longNames[end] != (byte)'\n') end++;
                    name = Encoding.ASCII.GetString(longNames, at, end - at);
                }
                lib.Members++;
                // Objetos de importacion, anonimos (LTCG) o de otra maquina.
                if (size < 20 || BitConverter.ToUInt16(d, start) != 0x14C) { lib.Skipped++; continue; }
                name = name.TrimEnd('/');
                name = name.Substring(name.LastIndexOfAny(new[] { '\\', '/' }) + 1);
                ReadObject(d, start, name, lib, sigs);
            }
        }

        static void ReadObject(byte[] d, int o, string member, Lib lib, List<Sig> sigs)
        {
            int nsec = BitConverter.ToUInt16(d, o + 2), symtab = o + BitConverter.ToInt32(d, o + 8), nsym = BitConverter.ToInt32(d, o + 12), opt = BitConverter.ToUInt16(d, o + 16);
            int strtab = symtab + nsym * 18;
            var names = new string[nsym];
            var starts = new Dictionary<int, SortedDictionary<int, string>>();
            for (int i = 0; i < nsym; i++)
            {
                int s = symtab + i * 18, aux = d[s + 17];
                if (BitConverter.ToInt32(d, s) == 0)
                {
                    int a = strtab + BitConverter.ToInt32(d, s + 4), e = a;
                    while (d[e] != 0) e++;
                    names[i] = Encoding.ASCII.GetString(d, a, e - a);
                }
                else names[i] = Encoding.ASCII.GetString(d, s, 8).TrimEnd('\0');
                int value = BitConverter.ToInt32(d, s + 8), section = BitConverter.ToInt16(d, s + 12), type = BitConverter.ToUInt16(d, s + 14), cls = d[s + 16];
                if (section > 0 && (cls == 2 || (cls == 3 && type == 0x20)))
                {
                    SortedDictionary<int, string> list;
                    if (!starts.TryGetValue(section, out list)) starts[section] = list = new SortedDictionary<int, string>();
                    if (!list.ContainsKey(value) || cls == 2) list[value] = names[i];
                }
                i += aux;
            }
            foreach (var pair in starts)
            {
                int h = o + 20 + opt + (pair.Key - 1) * 40;
                if (pair.Key > nsec) continue;
                uint flags = BitConverter.ToUInt32(d, h + 36);
                if ((flags & 0x20) == 0) continue;
                int rawSize = BitConverter.ToInt32(d, h + 16), raw = o + BitConverter.ToInt32(d, h + 20), rel = o + BitConverter.ToInt32(d, h + 24), nrel = BitConverter.ToUInt16(d, h + 32), first = 0;
                if ((flags & 0x01000000) != 0 && nrel == 0xFFFF) { nrel = BitConverter.ToInt32(d, rel); first = 1; }
                var list = pair.Value.ToList();
                for (int k = 0; k < list.Count; k++)
                {
                    int begin = list[k].Key, end = k + 1 < list.Count ? list[k + 1].Key : rawSize;
                    if (begin < 0 || end > rawSize || end <= begin) continue;
                    while (end > begin && (d[raw + end - 1] == 0xCC || d[raw + end - 1] == 0x90)) end--;
                    var sig = new Sig { Name = list[k].Value, Member = member, Lib = lib.Label, Bytes = new byte[end - begin], Mask = new bool[end - begin] };
                    Array.Copy(d, raw + begin, sig.Bytes, 0, end - begin);
                    for (int r = first; r < nrel; r++)
                    {
                        int e = rel + r * 10, at = BitConverter.ToInt32(d, e), symbol = BitConverter.ToInt32(d, e + 4), type = BitConverter.ToUInt16(d, e + 8);
                        if (at < begin || at >= end || type == 0) continue;
                        for (int b = at - begin; b < at - begin + 4 && b < sig.Mask.Length; b++) sig.Mask[b] = true;
                        if (at + 4 > end) continue;
                        if (type == 6) sig.Dir32.Add(at - begin);
                        if (type == 6 || type == 0x14) sig.Refs.Add(new Ref { At = at - begin, Relative = type == 0x14, Name = names[symbol], Addend = BitConverter.ToInt32(d, raw + at) });
                    }
                    sig.Fixed = sig.Mask.Count(m => !m);
                    if (sig.Bytes.Length < 5 || sig.Fixed < 4) continue;
                    sigs.Add(sig); lib.Functions++;
                }
            }
        }

        static bool Matches(Sig s, long va)
        {
            if (va + s.Bytes.Length > textEnd) return false;
            int o = Offset(va);
            for (int i = 0; i < s.Bytes.Length; i++)
                if (!s.Mask[i] && image[o + i] != s.Bytes[i]) return false;
            // Las relocaciones absolutas del EXE deben coincidir una a una con las DIR32 del objeto.
            foreach (var at in s.Dir32) if (!relocs.Contains(va + at)) return false;
            for (int i = 0; i < s.Bytes.Length; i++)
                if (!s.Mask[i] && relocs.Contains(va + i)) return false;
            return true;
        }

        static long RefTarget(Sig s, long va, Ref r)
        {
            long word = U32(va + r.At);
            return r.Relative ? (va + r.At + 4 + (int)word - r.Addend) & 0xFFFFFFFFL : (word - r.Addend) & 0xFFFFFFFFL;
        }

        // ---------------------------------------------------------------- resultado
        sealed class Entry
        {
            public long Va; public string Kind, Status; public int Bytes;
            public string Group, Subtype = "", Confidence = "", Names = "", Evidence = "";
        }

        static readonly Dictionary<long, Entry> entries = new Dictionary<long, Entry>();

        static bool Set(long va, string group, string subtype, string confidence, string evidence, string names = "")
        {
            Entry e;
            if (!entries.TryGetValue(va, out e) || e.Group != null) return false;
            e.Group = group; e.Subtype = subtype; e.Confidence = confidence; e.Evidence = evidence; e.Names = names;
            return true;
        }

        // Simbolos que un programa puede sustituir por los suyos: una referencia no basta para atribuirlos al CRT.
        static bool Overridable(string n)
        {
            return n.StartsWith("??2") || n.StartsWith("??3") || n.StartsWith("??_U") || n.StartsWith("??_V") || n.StartsWith("??_M") == false && n.Contains("WinMain")
                || n == "_main" || n == "_wmain" || n == "_DllMain@12" || n == "_malloc" || n == "_free" || n == "_realloc" || n == "_calloc" || n == "__purecall_handler";
        }

        static readonly Dictionary<long, HashSet<string>> known = new Dictionary<long, HashSet<string>>(); // va -> simbolos CRT

        static void MatchCrt(List<Sig> sigs, List<Lib> libs)
        {
            var index = new Dictionary<int, List<Sig>>();
            var loose = new List<Sig>();
            foreach (var s in sigs)
            {
                if (s.Mask[0] || s.Mask[1]) { loose.Add(s); continue; }
                int key = s.Bytes[0] << 8 | s.Bytes[1];
                List<Sig> list;
                if (!index.TryGetValue(key, out list)) index[key] = list = new List<Sig>();
                list.Add(s);
            }
            var candidates = new Dictionary<long, List<Sig>>();
            foreach (var va in entries.Keys)
            {
                List<Sig> list;
                int o = Offset(va);
                var hits = new List<Sig>();
                if (index.TryGetValue(image[o] << 8 | image[o + 1], out list)) hits.AddRange(list.Where(s => Matches(s, va)));
                hits.AddRange(loose.Where(s => Matches(s, va)));
                if (hits.Count > 0) candidates[va] = hits;
            }
            var byName = libs.ToDictionary(l => l.Label);
            Action<long, List<Sig>, string, string> accept = (va, hits, confidence, why) =>
            {
                var best = hits.OrderByDescending(s => s.Fixed).First();
                var names = hits.Where(s => s.Fixed == best.Fixed).Select(s => s.Name).Distinct().OrderBy(n => n, StringComparer.Ordinal).ToList();
                bool deleting = names.All(n => n.StartsWith("??_G") || n.StartsWith("??_E"));
                string group = deleting ? "generado" : "crt";
                string subtype = deleting ? "destructor_borrador" : names.All(n => n.StartsWith("?")) ? "biblioteca_cxx" : "biblioteca_c";
                var from = hits.Where(s => s.Fixed == best.Fixed).Select(s => s.Lib).Distinct().OrderBy(n => n).ToList();
                foreach (var l in from) byName[l].Matched.Add(va);
                if (Set(va, group, subtype, confidence, string.Format("firma COFF: {0} bytes fijos de {1}; {2} ({3}); {4}", best.Fixed, best.Bytes.Length, best.Member, string.Join("+", from), why),
                        string.Join(" | ", names.Take(4)) + (names.Count > 4 ? " | +" + (names.Count - 4) : "")))
                    known[va] = new HashSet<string>(names);
            };

            foreach (var pair in candidates.OrderBy(p => p.Key))
            {
                int fixedBytes = pair.Value.Max(s => s.Fixed);
                if (fixedBytes >= StrongBytes) accept(pair.Key, pair.Value, "alta", "coincidencia completa larga");
                else if (fixedBytes >= MediumBytes) accept(pair.Key, pair.Value, "media", "coincidencia completa sin otra corroboracion");
            }

            // Propagacion: referencias con nombre desde y hacia funciones ya identificadas.
            for (bool changed = true; changed; )
            {
                changed = false;
                var names = new Dictionary<string, HashSet<long>>();
                foreach (var k in known) foreach (var n in k.Value)
                {
                    HashSet<long> set;
                    if (!names.TryGetValue(n, out set)) names[n] = set = new HashSet<long>();
                    set.Add(k.Key);
                }
                foreach (var pair in candidates.OrderBy(p => p.Key))
                {
                    if (known.ContainsKey(pair.Key)) continue;
                    var good = new List<Sig>();
                    foreach (var s in pair.Value.Where(s => s.Fixed >= ReferencedBytes))
                    {
                        int agree = 0, disagree = 0;
                        foreach (var r in s.Refs)
                        {
                            HashSet<long> at;
                            if (!names.TryGetValue(r.Name, out at)) continue;
                            if (at.Contains(RefTarget(s, pair.Key, r))) agree++; else disagree++;
                        }
                        if (agree > 0 && disagree == 0) good.Add(s);
                    }
                    if (good.Count == 0) continue;
                    accept(pair.Key, good, good.Max(s => s.Fixed) >= 16 ? "alta" : "media", "sus referencias apuntan a simbolos CRT ya identificados");
                    changed |= known.ContainsKey(pair.Key);
                }
                // Destinos llamados por una funcion CRT segura.
                foreach (var va in known.Keys.ToList())
                {
                    if (entries[va].Confidence != "alta" || !candidates.ContainsKey(va)) continue;
                    foreach (var s in candidates[va].Where(s => known[va].Contains(s.Name)))
                        foreach (var r in s.Refs.Where(r => r.Relative && !Overridable(r.Name)))
                        {
                            long target = RefTarget(s, va, r);
                            List<Sig> hits;
                            if (!entries.ContainsKey(target) || known.ContainsKey(target) || !candidates.TryGetValue(target, out hits)) continue;
                            var same = hits.Where(h => h.Name == r.Name).ToList();
                            if (same.Count == 0) continue;
                            accept(target, same, "alta", "destino de " + s.Name + " y firma del mismo simbolo");
                            changed |= known.ContainsKey(target);
                        }
                }
            }
        }

        // ---------------------------------------------------------------- codigo generado
        static void ExceptionHandling()
        {
            var infos = new HashSet<long>();
            foreach (var s in sections.Where(s => (s[4] & 0x20000000) == 0))
                for (long va = s[0]; va + 32 <= s[0] + s[3]; va += 4)
                {
                    long magic = U32(va);
                    if (magic < 0x19930520 || magic > 0x19930522) continue;
                    long states = U32(va + 4), map = U32(va + 8), tries = U32(va + 12), tryMap = U32(va + 16);
                    if (states > 5000 || tries > 1000 || (states > 0 && !relocs.Contains(va + 8)) || (tries > 0 && !relocs.Contains(va + 16))) continue;
                    infos.Add(va);
                    for (int i = 0; i < states; i++)
                    {
                        long action = U32(map + i * 8 + 4);
                        if (action > 0 && relocs.Contains(map + i * 8 + 4)) Set(action, "generado", "funclet_eh_unwind", "alta", "accion del mapa de desenrollado de FuncInfo " + Hx(va));
                    }
                    for (int i = 0; i < tries; i++)
                    {
                        long t = tryMap + i * 20, catches = U32(t + 12), handlers = U32(t + 16);
                        for (int j = 0; j < catches && j < 100; j++)
                        {
                            long h = U32(handlers + j * 16 + 12);
                            if (h > 0) Set(h, "generado", "funclet_eh_catch", "alta", "bloque catch (cuerpo de origen en C++, extraido por el compilador) de FuncInfo " + Hx(va));
                        }
                    }
                }
            // Manejador: "mov eax, FuncInfo; jmp __CxxFrameHandler", posiblemente precedido de comprobaciones de cookie.
            var sorted = entries.Keys.OrderBy(v => v).ToArray();
            foreach (var va in sorted)
            {
                if (entries[va].Group != null) continue;
                var body = Body(va, 14);
                for (int i = 0; i + 1 < body.Count && body.Count <= 14; i++)
                    if (body[i].M == "mov" && body[i].O.StartsWith("eax, 0x") && infos.Contains(Imm(body[i].O.Substring(5))) && body[i + 1].M == "jmp"
                        && body.Take(i).All(x => x.M == "mov" || x.M == "lea" || x.M == "xor" || x.M == "add" || x.M == "call"))
                    { Set(va, "generado", "manejador_eh", "alta", "carga FuncInfo " + body[i].O.Substring(5) + " y salta al manejador de marco"); break; }
            }
        }

        static string initEvidence = "no localizada";

        static void Initializers()
        {
            var tables = new SortedDictionary<long, long>();
            for (long va = textVa; va + 15 < textEnd; va++)
            {
                int o = Offset(va);
                // "push fin; push inicio; call" o, con _initterm estatico, "push fin; mov eax, inicio; call".
                if (image[o] != 0x68 || (image[o + 5] != 0x68 && image[o + 5] != 0xB8) || image[o + 10] != 0xE8) continue;
                long end = U32(va + 1), start = U32(va + 6), callee = va + 15 + (int)U32(va + 11);
                if (InText(start) || InText(end) || end <= start || end - start > 0x40000 || !relocs.Contains(va + 1) || !relocs.Contains(va + 6)) continue;
                if (!InText(callee)) continue;
                var body = Body(callee, 30);
                bool initterm = (known.ContainsKey(callee) && known[callee].Any(n => n.StartsWith("__initterm"))) || (body.Count <= 30 && body.Any(x => x.M == "call" && (x.O == "eax" || x.O == "ecx")) && body.Any(x => x.M == "add" && x.O == "esi, 4"));
                if (!initterm) continue;
                bool pointers = true;
                for (long p = start; p < end; p += 4) { long v = U32(p); if (v != 0 && v != 0xFFFFFFFFL && !InText(v)) pointers = false; }
                if (pointers) tables[start] = end;
            }
            var inits = new List<long>();
            foreach (var t in tables)
                for (long p = t.Key; p < t.Value; p += 4)
                {
                    long v = U32(p);
                    if (!InText(v)) continue;
                    inits.Add(v);
                    Set(v, "generado", "inicializador_estatico", "alta", "puntero en la tabla de _initterm " + Hx(t.Key) + "-" + Hx(t.Value));
                }
            // atexit: destino mas frecuente de "push codigo; call X" dentro de los inicializadores.
            var votes = new Dictionary<long, int>();
            foreach (var v in inits)
            {
                var body = Body(v, 60);
                for (int i = 0; i + 1 < body.Count; i++)
                    if (body[i].M == "push" && InText(Imm(body[i].O)) && body[i + 1].M == "call" && InText(Imm(body[i + 1].O)))
                    { long t = Imm(body[i + 1].O); int n; votes.TryGetValue(t, out n); votes[t] = n + 1; }
            }
            if (votes.Count == 0) return;
            var best = votes.OrderByDescending(p => p.Value).First();
            bool matched = known.ContainsKey(best.Key) && known[best.Key].Contains("_atexit");
            // Forma de atexit: "return _onexit(f) == 0 ? -1 : 0".
            var shape = Body(best.Key, 14);
            bool shaped = shape.Count <= 14 && string.Join(";", shape.Select(x => x.M + " " + x.O)).Contains("call ") && string.Join(";", shape.Select(x => x.M + " " + x.O)).Contains("neg eax;sbb eax, eax;neg eax;pop ecx;dec eax");
            if (!matched && !shaped && best.Value < 20) return;
            initEvidence = string.Format("{0} tablas, {1} punteros; atexit en {2} ({3}, {4} usos en inicializadores)", tables.Count, inits.Count, Hx(best.Key), matched ? "firmado" : shaped ? "reconocido por su forma y su uso, sin firma" : "inferido por uso, sin firma", best.Value);
            if (!matched) Set(best.Key, "crt", "biblioteca_c", shaped ? "alta" : "media", (shaped ? "forma de atexit (neg/sbb/neg/dec sobre el resultado de _onexit)" : "atexit inferido") + "; recibe punteros a codigo en " + best.Value + " inicializadores estaticos", "_atexit (sin firma)");
            for (long va = textVa; va + 10 < textEnd; va++)
            {
                int o = Offset(va);
                if (image[o] != 0x68 || image[o + 5] != 0xE8 || va + 10 + (int)U32(va + 6) != best.Key) continue;
                long t = U32(va + 1);
                if (InText(t) && relocs.Contains(va + 1)) Set(t, "generado", "destructor_atexit", matched || shaped ? "alta" : "media", "registrado con atexit en " + Hx(va));
            }
        }

        static void DeletingDestructorsAndThunks(HashSet<long> slots, Dictionary<long, HashSet<long>> slotOffsets)
        {
            foreach (var va in entries.Keys.OrderBy(v => v).ToList())
            {
                if (entries[va].Group != null) continue;
                var body = Body(va, 40);
                if (body.Count == 0 || body.Count > 40) continue;
                var first = body[0];
                // Destructor borrador: prueba el indicador oculto, llama al destructor/borrado y devuelve this.
                if (body.Any(x => x.M == "test" && (x.O == "byte ptr [esp + 4], 1" || x.O == "byte ptr [esp + 8], 1" || x.O == "byte ptr [ebp + 8], 1"))
                    && body.Any(x => x.M == "ret" && x.O == "4") && body.Any(x => x.M == "call")
                    && body.Any(x => x.M == "mov" && (x.O == "esi, ecx" || x.O == "edi, ecx")) && body.Any(x => x.M == "mov" && (x.O == "eax, esi" || x.O == "eax, edi")))
                {
                    bool slot = slots.Contains(va);
                    Set(va, "generado", "destructor_borrador", slot ? "alta" : "media", "prueba el bit 1 del indicador, llama y devuelve this (ret 4)" + (slot ? "; esta en una vtable" : ""));
                    continue;
                }
                if (first.M == "jmp")
                {
                    if (first.O.StartsWith("dword ptr [0x")) Set(va, "generado", "thunk_importacion", "alta", "un solo jmp indirecto " + first.O);
                    else if (InText(Imm(first.O))) Set(va, "generado", "thunk_salto", "media", "un solo jmp a " + first.O + " (enlazador o reenvio sin argumentos propios)");
                    continue;
                }
                if (body.Count >= 2 && body[1].M == "jmp" && InText(Imm(body[1].O)) && first.O.StartsWith("ecx, "))
                {
                    long n = Imm(first.O.Substring(5));
                    HashSet<long> offsets;
                    if (first.M == "sub" && n > 0)
                    {
                        bool confirmed = slotOffsets.TryGetValue(va, out offsets) && offsets.Contains(n);
                        Set(va, "generado", "thunk_ajuste_this", confirmed ? "alta" : "media", "sub ecx, " + first.O.Substring(5) + "; jmp" + (confirmed ? " (coincide con object_offset de su vtable)" : ""));
                    }
                    else if (first.M == "add" && n > 0x7FFFFFFF)
                        Set(va, "generado", "thunk_ajuste_this", "media", "ajuste negativo de ecx y jmp");
                }
            }
        }

        // ---------------------------------------------------------------- helpers
        const string Reg = "(eax|ecx|edx|al|cl|dl|ax|cx|dx)";
        static readonly System.Text.RegularExpressions.Regex Load = new System.Text.RegularExpressions.Regex("^" + Reg + @", (byte |word |dword )?ptr \[(ecx|eax|edx)( \+ (0x[0-9a-f]+|\d))?\]$");
        static readonly System.Text.RegularExpressions.Regex Global = new System.Text.RegularExpressions.Regex("^" + Reg + @", (byte |word |dword )?ptr \[0x[0-9a-f]+\]$");
        static readonly System.Text.RegularExpressions.Regex Argument = new System.Text.RegularExpressions.Regex("^" + Reg + @", (byte |word |dword )?ptr \[esp \+ (4|8|0xc)\]$");
        static readonly System.Text.RegularExpressions.Regex Store = new System.Text.RegularExpressions.Regex(@"^(byte |word |dword )?ptr \[((ecx|eax|edx)( \+ (0x[0-9a-f]+|\d))?|0x[0-9a-f]+)\], (eax|ecx|edx|al|cl|dl|ax|cx|dx|0x[0-9a-f]+|\d)$");
        static readonly System.Text.RegularExpressions.Regex Constant = new System.Text.RegularExpressions.Regex("^" + Reg + @", (0x[0-9a-f]+|\d+|-\d+)$");
        static readonly System.Text.RegularExpressions.Regex FloatMember = new System.Text.RegularExpressions.Regex(@"^dword ptr \[(ecx( \+ (0x[0-9a-f]+|\d))?|0x[0-9a-f]+)\]$");

        static void Helpers()
        {
            foreach (var va in entries.Keys.OrderBy(v => v).ToList())
            {
                if (entries[va].Group != null) continue;
                var body = Body(va, 7);
                if (body.Count == 0 || body.Count > 7) continue;
                var last = body[body.Count - 1];
                if (last.M != "ret" && last.M != "jmp") continue;
                // Cuerpo lineal y contiguo: sin ramas ni huecos.
                bool linear = true;
                for (int i = 0; i + 1 < body.Count; i++) if (body[i].Va + body[i].Size != body[i + 1].Va || body[i].M[0] == 'j' || body[i].M == "call" || body[i].M == "ret") linear = false;
                if (!linear) continue;
                var ops = body.Take(body.Count - 1).ToList();
                bool loads = false, stores = false, constant = false, address = false, args = false, other = false, ecxAdjust = false;
                foreach (var x in ops)
                {
                    if ((x.M == "mov" || x.M == "movzx" || x.M == "movsx") && Argument.IsMatch(x.O)) args = true;
                    else if ((x.M == "mov" || x.M == "movzx" || x.M == "movsx") && (Load.IsMatch(x.O) || Global.IsMatch(x.O))) loads = true;
                    else if (x.M == "fld" && FloatMember.IsMatch(x.O)) loads = true;
                    else if (x.M == "fld" && x.O.StartsWith("dword ptr [esp + ")) args = true;
                    else if ((x.M == "mov" && Store.IsMatch(x.O)) || (x.M == "fstp" && FloatMember.IsMatch(x.O))) stores = true;
                    else if ((x.M == "mov" && Constant.IsMatch(x.O)) || (x.M == "xor" && (x.O == "eax, eax" || x.O == "al, al")) || (x.M == "or" && x.O.StartsWith("eax, 0xffff")) || x.M == "fldz" || x.M == "fld1") constant = true;
                    else if (x.M == "lea" && x.O.StartsWith("eax, [ecx + ") && !x.O.Contains("*")) address = true;
                    else if (x.M == "add" && x.O.StartsWith("ecx, ")) ecxAdjust = true;
                    else other = true;
                }
                if (other) continue;
                string kind = null;
                if (last.M == "jmp")
                {
                    if (InText(Imm(last.O)) && !stores && ops.Count > 0 && ops.Count <= 3) kind = "reenvio";
                }
                else if (ops.Count == 0) kind = "retorno_vacio";
                else if (ecxAdjust || ops.Count > 4) kind = null;
                else if (stores) kind = "asignador";
                else if (address && ops.Count == 1) kind = "direccion_de_miembro";
                else if (loads) kind = "consultor";
                else if (constant && ops.Count == 1) kind = "retorno_constante";
                else if (args && ops.Count == 1) kind = "retorno_argumento";
                if (kind == null) continue;
                Set(va, "helper", kind, "alta", "estructura: " + string.Join("; ", body.Select(x => x.O.Length == 0 ? x.M : x.M + " " + x.O)));
            }
        }

        // ---------------------------------------------------------------- ejecucion e informe
        static List<Lib> FindLibraries()
        {
            var libs = new List<Lib>();
            var pf = new[] { Environment.GetEnvironmentVariable("ProgramW6432"), Environment.GetEnvironmentVariable("ProgramFiles(x86)") }.Where(p => p != null).Distinct();
            foreach (var root in pf)
            {
                if (!Directory.Exists(root)) continue;
                foreach (var vs in Directory.GetDirectories(root, "Microsoft Visual Studio*"))
                {
                    var old = Path.Combine(vs, "VC", "lib");
                    var version = Path.GetFileName(vs).Replace("Microsoft Visual Studio", "").Trim();
                    foreach (var name in new[] { "libcmt.lib", "libcpmt.lib" })
                        if (version.Length > 0 && File.Exists(Path.Combine(old, name))) libs.Add(new Lib { Label = "VC" + version + "/" + name, Path = Path.Combine(old, name) });
                    foreach (var tools in Directory.GetDirectories(vs, "MSVC", SearchOption.AllDirectories))
                        foreach (var tool in Directory.GetDirectories(tools))
                            foreach (var name in new[] { "libcmt.lib", "libcpmt.lib", "libvcruntime.lib" })
                            {
                                var path = Path.Combine(tool, "lib", "x86", name);
                                if (File.Exists(path)) libs.Add(new Lib { Label = "MSVC" + Path.GetFileName(tool) + "/" + name, Path = path });
                            }
                }
                var kits = Path.Combine(root, "Windows Kits", "10", "Lib");
                if (Directory.Exists(kits))
                    foreach (var kit in Directory.GetDirectories(kits))
                    {
                        var path = Path.Combine(kit, "ucrt", "x86", "libucrt.lib");
                        if (File.Exists(path)) libs.Add(new Lib { Label = "UCRT" + Path.GetFileName(kit) + "/libucrt.lib", Path = path });
                    }
            }
            // CRT de Visual C++ 2005 SP1 extraido aparte (no esta en el repositorio); se omite si no existe.
            var vc8 = Environment.GetEnvironmentVariable("REIV_VC2005_LIB");
            if (string.IsNullOrEmpty(vc8))
                vc8 = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.UserProfile), "Tools", "MSVC2005-SP1", "lib", "x86");
            foreach (var name in new[] { "libcmt.lib", "libcpmt.lib" })
            {
                var path = Path.Combine(vc8, name);
                if (File.Exists(path)) libs.Add(new Lib { Label = Vc2005 + name, Path = path });
            }
            return libs.OrderBy(l => l.Label, StringComparer.Ordinal).ToList();
        }

        public static int Run(string root, string exe, string capstone, string outDir)
        {
            if (LoadLibrary(capstone) == IntPtr.Zero) throw new InvalidOperationException("No se pudo cargar capstone.dll (proceso de 64 bits).");
            if (cs_open(3 /* x86 */, 4 /* 32 bits */, out cs) != 0) throw new InvalidOperationException("cs_open fallo.");
            buffer = Marshal.AllocHGlobal(16);
            LoadImage(exe);
            var map = Path.Combine(root, "docs", "MemoryMap");
            foreach (var r in Csv.Read(Path.Combine(map, "function_classification.csv")))
            {
                long va = Csv.Hex(r.Get("va"));
                if (r.Get("provenance") != Unidentified || r.Get("counted") != "1" || !InText(va)) continue;
                entries[va] = new Entry { Va = va, Kind = r.Get("kind"), Status = r.Get("entry_status"), Bytes = r.Get("body_bytes") == "" ? 0 : int.Parse(r.Get("body_bytes")) };
            }
            var offsets = new Dictionary<long, long>();
            foreach (var r in Csv.Read(Path.Combine(map, "vtables.csv"))) offsets[Csv.Hex(r.Get("va"))] = long.Parse(r.Get("object_offset"));
            var slots = new HashSet<long>();
            var slotOffsets = new Dictionary<long, HashSet<long>>();
            foreach (var r in Csv.Read(Path.Combine(map, "virtual_slots.csv")))
            {
                long va = Csv.Hex(r.Get("function_va")), offset;
                slots.Add(va);
                HashSet<long> set;
                if (!slotOffsets.TryGetValue(va, out set)) slotOffsets[va] = set = new HashSet<long>();
                if (offsets.TryGetValue(Csv.Hex(r.Get("vtable_va")), out offset)) set.Add(offset);
            }

            var libs = FindLibraries();
            if (libs.Count == 0) throw new InvalidOperationException("No se encontraron bibliotecas estaticas x86 de MSVC.");
            var sigs = new List<Sig>();
            foreach (var lib in libs) ReadLibrary(lib, sigs);

            MatchCrt(sigs, libs);
            ExceptionHandling();
            Initializers();
            DeletingDestructorsAndThunks(slots, slotOffsets);
            Helpers();

            foreach (var e in entries.Values.Where(e => e.Group == null))
            {
                e.Group = "sin_identificar";
                e.Evidence = "ningun criterio concluyente";
            }
            WriteReport(outDir, libs, sigs.Count);
            return 0;
        }

        static void WriteReport(string outDir, List<Lib> libs, int signatures)
        {
            var all = entries.Values.OrderBy(e => e.Va).ToList();
            Csv.Write(Path.Combine(outDir, "ProvenanceClasses.csv"),
                new[] { "va", "rva", "group", "subtype", "confidence", "library_names", "evidence", "body_bytes", "entry_status" },
                all.Select(e => (IList<string>)new[] { Hx(e.Va), Hx(e.Va - Repo.ImageBase), e.Group, e.Subtype, e.Confidence, e.Names, e.Evidence, e.Bytes == 0 ? "" : e.Bytes.ToString(), e.Status }));

            var md = new StringBuilder();
            md.Append("# Clases dentro de las entradas sin procedencia identificada\n\n[Inicio](../../README.md) · [Mapa de memoria](README.md) · [Clasificación de funciones](FunctionClassification.md)\n\n");
            md.AppendFormat("> Generado por `tools/ReIV.Tools/ProvenanceClasses.cs` sobre el EXE canónico `{0}`. Sólo análisis estático (capstone y firmas COFF): no se ejecuta ni modifica el juego. No editar a mano.\n\n", ExeSha);
            md.AppendFormat("Se examinan las {0:N0} entradas contadas sin procedencia de `function_classification.csv`. Lo que no cumple un criterio queda **sin identificar**. Detalle y evidencia por entrada en [ProvenanceClasses.csv](ProvenanceClasses.csv).\n\n", all.Count);
            md.Append("## Recuento\n\n| Grupo | Alta | Media | Total | % |\n| --- | ---: | ---: | ---: | ---: |\n");
            var labels = new[] { new[] { "crt", "CRT / biblioteca estándar estática" }, new[] { "generado", "Generado por compilador o enlazador" }, new[] { "helper", "Helper (estructural)" }, new[] { "sin_identificar", "Sin identificar" } };
            foreach (var g in labels)
            {
                var rows = all.Where(e => e.Group == g[0]).ToList();
                md.AppendFormat("| {0} | {1} | {2} | {3:N0} | {4:F2} |\n", g[1], g[0] == "sin_identificar" ? "—" : rows.Count(e => e.Confidence == "alta").ToString("N0"), g[0] == "sin_identificar" ? "—" : rows.Count(e => e.Confidence == "media").ToString("N0"), rows.Count, 100.0 * rows.Count / all.Count);
            }
            md.AppendFormat("| **Total** | | | {0:N0} | 100 |\n\n## Subtipos\n\n| Grupo | Subtipo | Entradas |\n| --- | --- | ---: |\n", all.Count);
            foreach (var g in all.Where(e => e.Group != "sin_identificar").GroupBy(e => e.Group + "|" + e.Subtype).OrderBy(g => g.Key, StringComparer.Ordinal))
                md.AppendFormat("| `{0}` | `{1}` | {2:N0} |\n", g.Key.Split('|')[0], g.Key.Split('|')[1], g.Count());

            md.Append("\n## Criterios\n\n### CRT\n\n");
            md.AppendFormat("Cada función de las bibliotecas COFF es una firma: sus bytes con los 4 bytes de cada relocación enmascarados. Debe coincidir entera desde la entrada y las relocaciones DIR32 deben ser también relocaciones del EXE. Con {0} bytes fijos o más: alta; de {1} a {2}: media; de {3} a {1} bytes fijos sólo se acepta si alguna referencia con nombre apunta a un símbolo CRT ya identificado y ninguna lo contradice. Los bytes iguales prueban que el código es el de la biblioteca, no el nombre: con varios símbolos idénticos se listan todos. Las plantillas de `libcpmt` pueden haberse instanciado desde código del juego; siguen siendo código de la biblioteca estándar.\n\n", StrongBytes, MediumBytes, StrongBytes - 1, ReferencedBytes);
            var vc8 = libs.Where(l => l.Label.StartsWith(Vc2005)).ToList();
            md.Append("**Versiones.** La cabecera *Rich* y el enlazador 8.0 del EXE indican Visual C++ 2005 (compilación 50727). ");
            if (vc8.Count > 0)
            {
                md.Append("Se comparan las bibliotecas estáticas x86 de Visual C++ 2005 SP1 (compilador 14.00.50727), extraídas sin instalar nada del parche oficial `VS80sp1-KB2538218-v2-X86-INTL.exe` (versión 1.0.866.2297), además de las versiones posteriores instaladas. **Las bibliotecas de 2005 no están en el repositorio**: se buscan en `REIV_VC2005_LIB` o en `%USERPROFILE%\\Tools\\MSVC2005-SP1\\lib\\x86` y se omiten si faltan. El juego puede haber enlazado otra revisión de 2005 (RTM, SP1 sin parche), así que la cobertura CRT sigue siendo un mínimo.");
                foreach (var l in vc8) md.AppendFormat(" SHA-256 de `{0}`: `{1}`.", l.Label, l.Sha);
            }
            else md.Append("Sus bibliotecas **no se encontraron**. Se usaron versiones posteriores, así que sólo coinciden las funciones cuyo código no cambió: **la cobertura CRT es un mínimo**.");
            md.Append(" Las columnas de coincidencias se solapan entre bibliotecas.\n\n");
            md.Append("| Biblioteca | Ruta | SHA-256 | Funciones firmadas | Entradas coincidentes |\n| --- | --- | --- | ---: | ---: |\n");
            foreach (var l in libs) md.AppendFormat("| `{0}` | `{1}` | `{2}` | {3:N0} | {4:N0} |\n", l.Label, l.Path.Replace(Environment.GetFolderPath(Environment.SpecialFolder.UserProfile), "%USERPROFILE%"), l.Sha.Substring(0, 16) + "…", l.Functions, l.Matched.Count);
            var crt = all.Where(e => e.Group == "crt").ToList();
            if (crt.Count > 0)
            {
                long low = crt.Min(e => e.Va);
                var after = all.Where(e => e.Va >= low).ToList();
                md.AppendFormat("\nLas {0} entradas CRT están entre `{1}` y `{2}`, agrupadas al final de `.text`. En ese tramo quedan {3:N0} de {4:N0} entradas sin identificar: pueden incluir más CRT, pero la posición no se usa como evidencia.\n", crt.Count, Hx(low), Hx(crt.Max(e => e.Va)), after.Count(e => e.Group == "sin_identificar"), after.Count);
            }
            md.Append("\n### Generado por compilador o enlazador\n\n");
            md.Append("- **Funclets y manejadores EH:** leídos de las estructuras `FuncInfo` (`0x1993052x`). Los `catch` son código de origen extraído por el compilador a una entrada propia.\n");
            md.AppendFormat("- **Inicializadores estáticos y destructores `atexit`:** tablas de `_initterm` y `push función; call atexit`. Resultado: {0}.\n", initEvidence);
            md.AppendFormat("- Estructuras `FuncInfo` de C++ EH encontradas con funciones asociadas en el catálogo: {0} entradas. Un 0 indica que no se hallaron (compatible con un juego compilado sin excepciones de C++); los fragmentos `fragmento_eh`/`manejador_eh` de [CatalogGaps.md](CatalogGaps.md) son una heurística por bytes, ya vienen excluidos del recuento y no se reclasifican aquí.\n", all.Count(e => e.Subtype.StartsWith("funclet_") || e.Subtype == "manejador_eh"));
            md.Append("- **Destructores borradores:** prueba del indicador oculto, llamada, devuelve `this` y `ret 4`; alta si además está en una vtable.\n- **Thunks:** `jmp` de importación (alta), ajuste de `this` (alta si el ajuste coincide con `object_offset` de la vtable) y `jmp` único (media: también puede ser un reenvío escrito en el código).\n\n");
            md.Append("### Helper\n\nDefinición estricta y **sólo estructural**: hasta 7 instrucciones contiguas, sin ramas ni llamadas, que sean exactamente una de: retorno vacío; retorno de constante o argumento; consultor (lee un campo o global y retorna); asignador (escribe campo o global y retorna); dirección de miembro (`lea eax, [ecx+n]`); reenvío (hasta 3 cargas y un `jmp`). **No dice nada de la procedencia**: un helper puede ser del juego, de RAGE o de una biblioteca. La confianza se refiere a la forma, no al origen. Cualquier otra cosa, aunque sea pequeña, queda sin identificar.\n\n");
            md.Append("## Límites\n\n- Los límites de las entradas son los del catálogo y no están validados.\n- No se buscó código de terceros (zlib, DirectX, etc.).\n");
            Repo.WriteText(Path.Combine(outDir, "ProvenanceClasses.md"), md.ToString());
            Console.WriteLine("firmas: " + signatures + "; atexit: " + initEvidence);
            foreach (var g in all.GroupBy(e => e.Group + "/" + e.Subtype + "/" + e.Confidence).OrderBy(g => g.Key, StringComparer.Ordinal)) Console.WriteLine(g.Key + " " + g.Count());
            foreach (var l in libs) Console.WriteLine(l.Label + " funciones=" + l.Functions + " omitidos=" + l.Skipped + "/" + l.Members + " coincidencias=" + l.Matched.Count);
        }
    }
}
