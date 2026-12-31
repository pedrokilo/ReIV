using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Security.Cryptography;
using System.Text;

namespace ReIV.Tools
{
    /// <summary>
    /// Mide los huecos del catalogo y descubre entradas de funcion por analisis estatico (descenso recursivo x86-32
    /// desde el catalogo, llamadas directas, punteros con relocacion y prologos tras relleno). Solo lee el EXE y
    /// escribe ficheros nuevos; no modifica code_addresses.csv ni marca nada como validado o reconstruido.
    /// </summary>
    public static class CatalogGapReport
    {
        const string Canonical = "ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c";

        enum Flow { Next, Call, Jmp, Jcc, Ret, JmpIndirect, Int3, Bad }
        struct Insn { public int Length; public Flow Flow; public long Target; public long Table; public bool Odd; }

        sealed class Body
        {
            public List<long> Insns = new List<long>();
            public List<long> Calls = new List<long>();
            public List<long> Tails = new List<long>();
            public List<long> Tables = new List<long>();
            public int Bytes;
            public bool Valid = true;
            public string Why = "";
        }

        sealed class Candidate
        {
            public long Va; public int Rank; public string Evidence; public long From; public int Refs; public bool Boundary;
        }

        static byte[] data;
        static long textVa, textEnd;
        static int textRaw;
        static byte[] code;
        static readonly List<long[]> sections = new List<long[]>(); // va, virtual, raw size, raw offset, flags
        static readonly HashSet<long> relocs = new HashSet<long>();

        public static void Write(string root, string exe)
        {
            LoadPe(exe);
            var dir = Path.Combine(root, "docs", "MemoryMap");
            // Las candidatas que este comando ya aporto al mapa se excluyen para que la repeticion sea estable.
            var merged = Csv.Read(Path.Combine(dir, "code_addresses.csv"));
            var catalog = merged.Where(r => r.Get("status") != "static_entry_candidate").ToList();
            var added = new HashSet<long>(merged.Where(r => r.Get("status") == "static_entry_candidate").Select(r => Csv.Hex(r.Get("va"))));
            if (catalog.Count == 0) throw new InvalidOperationException("Falta code_addresses.csv.");
            var entries = new HashSet<long>(catalog.Select(r => Csv.Hex(r.Get("va"))).Where(InText));

            // Cuerpos alcanzables desde el catalogo actual.
            var owner = new byte[textEnd - textVa]; // 0 libre, 1 inicio de instruccion, 2 interior, 3 tabla de saltos
            var bodies = new Dictionary<long, Body>();
            foreach (var va in entries.OrderBy(v => v)) { bodies[va] = Walk(va, entries); Mark(owner, bodies[va]); }
            var before = Classify(owner);
            int brokenEntries = bodies.Values.Count(b => !b.Valid);
            int misaligned = entries.Count(v => owner[v - textVa] == 2);

            var found = new Dictionary<long, Candidate>();
            var rejected = new Dictionary<long, string>();
            var interior = new HashSet<long>();
            var all = new HashSet<long>(entries);

            Action<long, int, string, long> consider = (va, rank, evidence, from) =>
            {
                if (!InText(va)) return;
                Candidate known;
                if (found.TryGetValue(va, out known)) { known.Refs++; return; }
                if (all.Contains(va)) return;
                byte state = owner[va - textVa];
                if (state == 2) { rejected[va] = "cae dentro de una instruccion ya decodificada"; return; }
                if (state == 3) { rejected[va] = "cae en una tabla de saltos"; return; }
                bool boundary = Boundary(va);
                // Una direccion ya cubierta por otro cuerpo y sin separacion previa es una etiqueta interna, no una funcion.
                if (state == 1 && !boundary) { interior.Add(va); return; }
                var body = Walk(va, all);
                if (body.Valid && body.Insns.Any(a => owner[a - textVa] == 2 || owner[a - textVa] == 3)) { body.Valid = false; body.Why = "solapa instrucciones de otro cuerpo"; }
                if (!body.Valid) { rejected[va] = body.Why; return; }
                rejected.Remove(va);
                if (!boundary && rank < 3) rank++;
                found[va] = new Candidate { Va = va, Rank = rank, Evidence = evidence, From = from, Refs = 1, Boundary = boundary };
                all.Add(va); bodies[va] = body; Mark(owner, body);
            };

            var processed = new HashSet<long>();
            Action closeCalls = () =>
            {
                while (true)
                {
                    var pending = all.Where(v => !processed.Contains(v)).OrderBy(v => found.ContainsKey(v) ? found[v].Rank : 1).ThenBy(v => v).ToList();
                    if (pending.Count == 0) break;
                    foreach (var va in pending)
                    {
                        processed.Add(va);
                        int rank = found.ContainsKey(va) ? found[va].Rank : 1;
                        foreach (var target in bodies[va].Calls) consider(target, rank, "llamada_directa", va);
                    }
                }
            };
            closeCalls();

            // Punteros con relocacion desde secciones de datos.
            foreach (var at in relocs.Where(a => !InText(a)).OrderBy(a => a))
            {
                long value = Word(at);
                consider(value, 2, "puntero_en_datos", at);
            }
            closeCalls();

            // Direcciones de codigo usadas como operando absoluto dentro de .text.
            var tables = new HashSet<long>(bodies.Values.SelectMany(b => b.Tables));
            foreach (var at in relocs.Where(a => InText(a) && !tables.Contains(a) && owner[a - textVa] == 2).OrderBy(a => a))
                consider(Word(at), 2, "puntero_en_codigo", at);
            closeCalls();

            // Saltos que salen del cuerpo.
            foreach (var pair in bodies.OrderBy(p => p.Key).ToList())
                foreach (var target in pair.Value.Tails) consider(target, 3, "salto_de_cola", pair.Key);
            closeCalls();

            // Prologos reconocibles tras relleno en lo que sigue sin explicar.
            for (long va = (textVa + 15) & ~15L; va < textEnd; va += 16)
                if (owner[va - textVa] == 0 && Boundary(va) && Prologue(va)) { consider(va, 3, "prologo_tras_relleno", va - 1); closeCalls(); }

            // Codigo sin ninguna referencia que empieza justo despues de relleno int3.
            for (long va = textVa + 2; va < textEnd; va++)
                if (owner[va - textVa] == 0 && code[va - textVa - 1] == 0xCC && !Filler(code[va - textVa])) { consider(va, 3, "codigo_tras_relleno", va - 1); closeCalls(); }

            var after = Classify(owner);

            var names = new[] { "", "fuerte", "media", "debil" };
            Csv.Write(Path.Combine(dir, "discovered_functions.csv"),
                new[] { "rva", "va", "name", "sdk_names", "body_bytes", "section", "thunk", "calling_convention", "source", "status", "strength", "boundary_before", "references", "first_reference_va", "shape" },
                found.Values.OrderBy(c => c.Va).Select(c => (IList<string>)new[]
                {
                    Hx(c.Va - Repo.ImageBase), Hx(c.Va), "static_entry_" + c.Va.ToString("x8"), "", bodies[c.Va].Bytes.ToString(), ".text",
                    code[c.Va - textVa] == 0xE9 || code[c.Va - textVa] == 0xEB ? "true" : "unknown", "unknown", c.Evidence, "static_entry_candidate",
                    names[c.Rank], c.Boundary ? "true" : "false", c.Refs.ToString(), Hx(c.From), Shape(bodies[c.Va])
                }));

            var gaps = Ranges(owner).Where(r => r[1] >= 16).ToList();
            Csv.Write(Path.Combine(dir, "text_gaps.csv"), new[] { "va", "rva", "size", "first_bytes" },
                gaps.Select(r => (IList<string>)new[] { Hx(r[0]), Hx(r[0] - Repo.ImageBase), r[1].ToString(),
                    BitConverter.ToString(code, (int)(r[0] - textVa), (int)Math.Min(8, r[1])).Replace("-", "") }));

            // Referencias de otras fuentes en .text que siguen fuera del catalogo.
            var external = new StringBuilder();
            foreach (var source in new[] { new[] { "sdk_addresses.csv", "va" }, new[] { "sdknet_addresses.csv", "va" }, new[] { "plugin_iv_patterns.csv", "target_va" }, new[] { "../hooks.csv", "address" } })
            {
                var values = new HashSet<long>(Csv.Read(Path.Combine(dir, source[0])).Select(r => Csv.Hex(r.Get(source[1]))).Where(InText));
                var missing = values.Where(v => !entries.Contains(v)).ToList();
                external.AppendFormat("| `{0}` | {1} | {2} | {3} |\n", source[0].Replace("../", ""), values.Count, missing.Count, missing.Count(found.ContainsKey));
            }

            var classification = Csv.Read(Path.Combine(dir, "function_classification.csv")).Where(r => !added.Contains(Csv.Hex(r.Get("va")))).ToList();
            var hooks = Csv.Read(Path.Combine(root, "docs", "hooks.csv"));
            var functions = Csv.Read(Path.Combine(root, "docs", "functions.csv"));
            Func<string, int> placeholder = prefix => catalog.Count(r => r.Get("name").StartsWith(prefix, StringComparison.Ordinal));
            int unnamed = placeholder("FUN_") + placeholder("virtual_entry_") + placeholder("sdknet_entry_");

            var md = new StringBuilder();
            md.Append("# Huecos del catálogo de funciones y candidatas estáticas\n\n");
            md.AppendFormat("Generado con `ReIV.Tools gaps` sobre el EXE canónico (SHA-256 `{0}`). Sólo análisis estático: no se ejecuta ni modifica el juego, no se inventan nombres y nada queda validado ni reconstruido. Este comando no modifica `code_addresses.csv`; \"catálogo actual\" es el mapa sin las candidatas estáticas.\n\n", Canonical);
            md.Append("## Cobertura de `.text`\n\n| Bytes | Catálogo actual | Con las candidatas |\n| --- | ---: | ---: |\n");
            var labels = new[] { "Instrucciones alcanzables", "Tablas de saltos", "Relleno (CC/90/00)", "Sin explicar" };
            for (int i = 0; i < 4; i++) md.AppendFormat("| {0} | {1} ({2:F1} %) | {3} ({4:F1} %) |\n", labels[i], before[i], 100.0 * before[i] / owner.Length, after[i], 100.0 * after[i] / owner.Length);
            md.AppendFormat("\n`.text` mide {0} bytes. Quedan {1} rangos sin explicar de 16 bytes o más ([text_gaps.csv](text_gaps.csv)).\n\n", owner.Length, gaps.Count);
            md.Append("## Huecos del catálogo actual\n\n| Medida | Entradas |\n| --- | ---: |\n");
            md.AppendFormat("| Entradas en `code_addresses.csv` | {0} |\n| Con nombre genérico (`FUN_`, `virtual_entry_`, `sdknet_entry_`) | {1} |\n", catalog.Count, unnamed);
            md.AppendFormat("| Sin convención de llamada | {0} |\n| Sin `body_bytes` | {1} |\n", catalog.Count(r => r.Get("calling_convention") == "unknown"), catalog.Count(r => r.Get("body_bytes") == ""));
            md.AppendFormat("| Sin propietario en `function_classification.csv` | {0} de {1} |\n", classification.Count(r => r.Get("owners") == ""), classification.Count);
            md.AppendFormat("| Sin procedencia identificada | {0} de {1} |\n", classification.Count(r => r.Get("provenance") == "Sin procedencia identificada"), classification.Count);
            md.AppendFormat("| Suma de `body_bytes` declarados por Ghidra (bytes) | " + catalog.Sum(r => r.Get("body_bytes") == "" ? 0L : long.Parse(r.Get("body_bytes"))) + " |\n| Cuyo recorrido encuentra bytes no válidos como función | {0} |\n| Situadas dentro de una instrucción de otro recorrido | {1} |\n", brokenEntries, misaligned);
            md.AppendFormat("| `functions.csv` frente a filas reconstruidas en `hooks.csv` | {0} frente a {1} |\n\n", functions.Count, hooks.Count(r => r.Get("reversed") == "1"));
            md.Append("## Referencias de otras fuentes en `.text`\n\n| Fuente | Direcciones distintas | Fuera del catálogo | De ellas, candidatas nuevas |\n| --- | ---: | ---: | ---: |\n").Append(external);
            md.Append("\n## Candidatas nuevas\n\n[discovered_functions.csv](discovered_functions.csv) usa las columnas de `code_addresses.csv` más `strength`, `boundary_before`, `references`, `first_reference_va` y `shape`. `static_entry_<va>` es un marcador, no un nombre.\n\n| Evidencia | Fuerte | Media | Débil | Total |\n| --- | ---: | ---: | ---: | ---: |\n");
            foreach (var group in found.Values.GroupBy(c => c.Evidence).OrderByDescending(g => g.Count()))
                md.AppendFormat("| `{0}` | {1} | {2} | {3} | {4} |\n", group.Key, group.Count(c => c.Rank == 1), group.Count(c => c.Rank == 2), group.Count(c => c.Rank == 3), group.Count());
            md.AppendFormat("| **Total** | {0} | {1} | {2} | {3} |\n\n", found.Values.Count(c => c.Rank == 1), found.Values.Count(c => c.Rank == 2), found.Values.Count(c => c.Rank == 3), found.Count);
            md.AppendFormat("- **Fuerte:** `call rel32` desde un recorrido del catálogo o de otra candidata fuerte, con separación previa (relleno, `ret` o salto).\n- **Media:** puntero con relocación, llamada sin separación previa, o llamada desde una candidata media.\n- **Débil:** salto de cola, prólogo o código sin referencias tras relleno; también lo que sólo se alcanza desde ellas.\n\nDescartadas: {0} direcciones con decodificación incompatible y {1} etiquetas internas de otro cuerpo.\n\n", rejected.Count, interior.Count);
            md.Append("| Forma (`shape`) | Candidatas |\n| --- | ---: |\n");
            foreach (var group in found.Values.GroupBy(c => Shape(bodies[c.Va])).OrderByDescending(g => g.Count()))
                md.AppendFormat("| `{0}` | {1} |\n", group.Key, group.Count());
            md.Append("\n`fragmento_eh`, `manejador_eh` y los thunks son entradas de código generadas por el compilador; no conviene contarlas como funciones del juego. La forma es una heurística por bytes.\n\n");
            md.Append("## Límites\n\n- Nombres, propietarios, firmas y convenciones no se deducen de este análisis.\n- El decodificador mide longitudes y flujo; no comprueba semántica. Un `call` a una función que no retorna puede alargar un cuerpo, y los límites no son definitivos.\n- Funciones alcanzadas sólo por punteros calculados en ejecución no aparecen; lo sin explicar puede ser código, datos o tablas auxiliares.\n\n## Integración\n\n`contrib/build-memory-map.py` incorpora `discovered_functions.csv` a `code_addresses.csv` y al visor con estado `static_entry_candidate`; después de repetir `gaps`, regenerar el mapa y la clasificación. Siguen sin validar: revisar empezando por las fuertes.\n");
            Repo.WriteText(Path.Combine(dir, "CatalogGaps.md"), md.ToString());
            Console.WriteLine(md.ToString());
        }

        /// <summary>Forma del cuerpo: separa fragmentos que probablemente no son funciones de C++ independientes.</summary>
        static string Shape(Body body)
        {
            var list = body.Insns.OrderBy(v => v).ToList();
            long o = list[0] - textVa;
            byte a = code[o], m = code[o + 1];
            if (a == 0xE9 || a == 0xEB) return "thunk";
            if ((a == 0x81 || a == 0x83) && m == 0xE9 && (code[o + (a == 0x81 ? 6 : 3)] == 0xE9)) return "thunk_ajuste_this";
            if (list.Count == 1 && (a == 0xC3 || a == 0xC2)) return "retorno_vacio";
            // Usa el marco EBP de otra funcion sin establecer el suyo: tipico de los fragmentos de desenrollado de MSVC.
            if ((a == 0x8B || a == 0x8D) && (m & 7) == 5 && (m >> 6 == 1 || m >> 6 == 2)) return "fragmento_eh";
            if (list.Count > 1 && code[list[list.Count - 1] - textVa] == 0xE9 && code[list[list.Count - 2] - textVa] == 0xB8) return "manejador_eh";
            return "cuerpo";
        }

        static string Hx(long v) { return "0x" + v.ToString("x8"); }

        static void LoadPe(string exe)
        {
            data = File.ReadAllBytes(exe);
            using (var sha = SHA256.Create())
                if (BitConverter.ToString(sha.ComputeHash(data)).Replace("-", "").ToLowerInvariant() != Canonical)
                    throw new InvalidOperationException("EXE no canonico: " + exe);
            int pe = BitConverter.ToInt32(data, 60), count = BitConverter.ToUInt16(data, pe + 6), opt = BitConverter.ToUInt16(data, pe + 20);
            for (int i = 0; i < count; i++)
            {
                int p = pe + 24 + opt + i * 40;
                sections.Add(new long[] { Repo.ImageBase + BitConverter.ToUInt32(data, p + 12), BitConverter.ToUInt32(data, p + 8), BitConverter.ToUInt32(data, p + 16), BitConverter.ToUInt32(data, p + 20), BitConverter.ToUInt32(data, p + 36) });
            }
            var text = sections.First(s => (s[4] & 0x20000000) != 0);
            textVa = text[0]; textRaw = (int)text[3]; textEnd = textVa + Math.Min(text[1], text[2]);
            code = new byte[textEnd - textVa + 16];
            Array.Copy(data, textRaw, code, 0, textEnd - textVa);
            uint relocRva = BitConverter.ToUInt32(data, pe + 24 + 96 + 5 * 8), relocSize = BitConverter.ToUInt32(data, pe + 24 + 96 + 5 * 8 + 4);
            if (relocSize == 0) throw new InvalidOperationException("El EXE no tiene directorio de relocaciones.");
            int pos = Offset(Repo.ImageBase + relocRva), end = pos + (int)relocSize;
            while (pos + 8 <= end)
            {
                uint page = BitConverter.ToUInt32(data, pos), size = BitConverter.ToUInt32(data, pos + 4);
                if (size < 8) break;
                for (int i = 8; i + 1 < size; i += 2)
                {
                    int item = BitConverter.ToUInt16(data, pos + i);
                    if (item >> 12 == 3) relocs.Add(Repo.ImageBase + page + (item & 0xFFF));
                }
                pos += (int)size;
            }
        }

        static int Offset(long va)
        {
            foreach (var s in sections) if (va >= s[0] && va - s[0] + 4 <= s[2]) return (int)(s[3] + va - s[0]);
            return -1;
        }

        static long Word(long va) { int o = Offset(va); return o < 0 ? -1 : BitConverter.ToUInt32(data, o); }
        static bool InText(long va) { return va >= textVa && va < textEnd; }

        static Insn Decode(long va)
        {
            int start = (int)(va - textVa), p = start;
            var r = new Insn { Flow = Flow.Next };
            bool op16 = false, addr16 = false;
            byte op = code[p];
            while (op == 0x66 || op == 0x67 || op == 0xF0 || op == 0xF2 || op == 0xF3 || op == 0x26 || op == 0x2E || op == 0x36 || op == 0x3E || op == 0x64 || op == 0x65)
            {
                if (op == 0x66) op16 = true;
                if (op == 0x67) addr16 = true;
                if (p - start > 6) { r.Flow = Flow.Bad; return r; }
                op = code[++p];
            }
            p++;
            int z = op16 ? 2 : 4, imm = 0, rel = 0;
            bool modrm = false, two = false;
            if (op == 0x0F)
            {
                two = true;
                op = code[p++];
                if (op == 0x38) { p++; modrm = true; }
                else if (op == 0x3A) { p++; modrm = true; imm = 1; }
                else if (op >= 0x80 && op <= 0x8F) { rel = z; r.Flow = Flow.Jcc; }
                else if (op == 0x04 || op == 0x0A || op == 0x0C || (op >= 0x24 && op <= 0x27) || op == 0x36 || op == 0x39 || (op >= 0x3B && op <= 0x3F) || op == 0x7A || op == 0x7B || op == 0xA6 || op == 0xA7 || op == 0xFF) r.Flow = Flow.Bad;
                else if (op == 0x0B) r.Flow = Flow.Int3;
                else if ((op >= 0x05 && op <= 0x09) || op == 0x0E || (op >= 0x30 && op <= 0x35) || op == 0x37 || op == 0x77 || (op >= 0xA0 && op <= 0xA2) || (op >= 0xA8 && op <= 0xAA) || (op >= 0xC8 && op <= 0xCF))
                    r.Odd = op >= 0x05 && op <= 0x09;
                else
                {
                    modrm = true;
                    if ((op >= 0x70 && op <= 0x73) || op == 0xA4 || op == 0xAC || op == 0xBA || op == 0xC2 || (op >= 0xC4 && op <= 0xC6)) imm = 1;
                }
            }
            else if (op < 0x40)
            {
                int low = op & 7;
                if (low < 4) modrm = true; else if (low == 4) imm = 1; else if (low == 5) imm = z;
            }
            else if (op == 0x62 || op == 0x63) { modrm = true; r.Odd = true; }
            else if (op == 0x68) imm = z;
            else if (op == 0x69) { modrm = true; imm = z; }
            else if (op == 0x6A) imm = 1;
            else if (op == 0x6B) { modrm = true; imm = 1; }
            else if (op >= 0x6C && op <= 0x6F) r.Odd = true;
            else if (op >= 0x70 && op <= 0x7F) { rel = 1; r.Flow = Flow.Jcc; }
            else if (op >= 0x80 && op <= 0x8F) { modrm = true; if (op <= 0x83) imm = op == 0x81 ? z : 1; }
            else if (op == 0x9A || op == 0xEA) { imm = 6; r.Odd = true; }
            else if (op >= 0xA0 && op <= 0xA3) imm = addr16 ? 2 : 4;
            else if (op == 0xA8) imm = 1;
            else if (op == 0xA9) imm = z;
            else if (op >= 0xB0 && op <= 0xB7) imm = 1;
            else if (op >= 0xB8 && op <= 0xBF) imm = z;
            else if (op == 0xC0 || op == 0xC1 || op == 0xC6) { modrm = true; imm = 1; }
            else if (op == 0xC2) { imm = 2; r.Flow = Flow.Ret; }
            else if (op == 0xC3) r.Flow = Flow.Ret;
            else if (op == 0xC4 || op == 0xC5) { modrm = true; r.Odd = true; }
            else if (op == 0xC7) { modrm = true; imm = z; }
            else if (op == 0xC8) imm = 3;
            else if (op == 0xCA || op == 0xCB || op == 0xCF) { imm = op == 0xCA ? 2 : 0; r.Flow = Flow.Ret; r.Odd = true; }
            else if (op == 0xCC) r.Flow = Flow.Int3;
            else if (op == 0xCD) imm = 1;
            else if (op == 0xCE) r.Odd = true;
            else if (op >= 0xD0 && op <= 0xD3) modrm = true;
            else if (op == 0xD4 || op == 0xD5) { imm = 1; r.Odd = true; }
            else if (op == 0xD6) r.Odd = true;
            else if (op >= 0xD8 && op <= 0xDF) modrm = true;
            else if (op >= 0xE0 && op <= 0xE3) { rel = 1; r.Flow = Flow.Jcc; }
            else if (op >= 0xE4 && op <= 0xE7) { imm = 1; r.Odd = true; }
            else if (op == 0xE8) { rel = z; r.Flow = Flow.Call; }
            else if (op == 0xE9) { rel = z; r.Flow = Flow.Jmp; }
            else if (op == 0xEB) { rel = 1; r.Flow = Flow.Jmp; }
            else if (op >= 0xEC && op <= 0xEF) r.Odd = true;
            else if (op == 0xF4 || op == 0xFA || op == 0xFB) r.Odd = true;
            else if (op == 0xF6 || op == 0xF7 || op == 0xFE || op == 0xFF) modrm = true;

            if (modrm)
            {
                byte m = code[p++];
                int mod = m >> 6, reg = (m >> 3) & 7, rm = m & 7;
                if (!two && (op == 0xF6 || op == 0xF7) && reg < 2) imm = op == 0xF6 ? 1 : z;
                if (!two && op == 0xFF && (reg == 4 || reg == 5)) r.Flow = Flow.JmpIndirect;
                if (!two && op == 0xFF && reg == 7) r.Flow = Flow.Bad;
                if (!two && op == 0xFE && reg > 1) r.Flow = Flow.Bad;
                if (mod != 3)
                {
                    if (addr16) p += mod == 1 ? 1 : mod == 2 || (mod == 0 && rm == 6) ? 2 : 0;
                    else
                    {
                        int b = rm;
                        if (rm == 4) b = code[p++] & 7;
                        if (mod == 1) p++;
                        else if (mod == 2) p += 4;
                        else if (b == 5)
                        {
                            if (!two && op == 0xFF && reg == 4 && rm == 4 && (code[p - 1] >> 6) == 2) r.Table = BitConverter.ToUInt32(code, p);
                            p += 4;
                        }
                    }
                }
            }
            if (rel > 0)
            {
                long displacement = rel == 1 ? (sbyte)code[p] : rel == 2 ? BitConverter.ToInt16(code, p) : BitConverter.ToInt32(code, p);
                p += rel;
                r.Target = va + (p - start) + displacement;
            }
            p += imm;
            r.Length = p - start;
            if (va + r.Length > textEnd) r.Flow = Flow.Bad;
            // "add [eax], al" repetido es relleno de ceros o datos.
            if (code[start] == 0 && code[start + 1] == 0) r.Odd = true;
            return r;
        }

        static Body Walk(long entry, HashSet<long> entries)
        {
            var body = new Body();
            var seen = new HashSet<long>();
            var work = new Stack<long>();
            work.Push(entry);
            while (work.Count > 0)
            {
                long va = work.Pop();
                while (!seen.Contains(va))
                {
                    if (va != entry && entries.Contains(va)) break;
                    if (!InText(va)) { body.Valid = false; body.Why = "sale de .text"; break; }
                    var i = Decode(va);
                    if (i.Flow == Flow.Bad || i.Odd) { body.Valid = false; body.Why = "instruccion no valida o impropia de codigo de usuario"; break; }
                    if (i.Flow == Flow.Int3) { if (va == entry) { body.Valid = false; body.Why = "empieza en relleno"; } break; }
                    seen.Add(va); body.Insns.Add(va); body.Bytes += i.Length;
                    if (seen.Count > 30000) break;
                    if (i.Flow == Flow.Call) body.Calls.Add(i.Target);
                    else if (i.Flow == Flow.Jcc) work.Push(i.Target);
                    else if (i.Flow == Flow.Jmp)
                    {
                        if (entries.Contains(i.Target)) break;
                        if (i.Target < entry || i.Target - entry > 0x8000 || (Boundary(i.Target) && (i.Target & 15) == 0)) { body.Tails.Add(i.Target); break; }
                        va = i.Target; continue;
                    }
                    else if (i.Flow == Flow.JmpIndirect)
                    {
                        if (i.Table != 0)
                            for (long at = i.Table; relocs.Contains(at) && InText(Word(at)) && body.Tables.Count < 4096; at += 4) { body.Tables.Add(at); work.Push(Word(at)); }
                        break;
                    }
                    else if (i.Flow == Flow.Ret) break;
                    va += i.Length;
                }
            }
            if (body.Insns.Count == 0 && body.Valid) { body.Valid = false; body.Why = "sin instrucciones"; }
            return body;
        }

        static void Mark(byte[] owner, Body body)
        {
            foreach (var va in body.Insns)
            {
                long o = va - textVa;
                if (owner[o] == 2) continue;
                owner[o] = 1;
                int length = Decode(va).Length;
                for (int k = 1; k < length; k++) if (owner[o + k] == 0) owner[o + k] = 2;
            }
            foreach (var at in body.Tables)
                if (InText(at)) for (int k = 0; k < 4 && at - textVa + k < owner.Length; k++) if (owner[at - textVa + k] == 0) owner[at - textVa + k] = 3;
        }

        /// <summary>Hay relleno, retorno o salto inmediatamente antes.</summary>
        static bool Boundary(long va)
        {
            long o = va - textVa;
            if (o <= 0) return true;
            if (o < 5) return code[o - 1] == 0xCC;
            return code[o - 1] == 0xCC || code[o - 1] == 0xC3 || code[o - 3] == 0xC2 || code[o - 5] == 0xE9 || code[o - 2] == 0xEB
                || (code[o - 1] == 0x90 && (va & 15) == 0);
        }

        static bool Prologue(long va)
        {
            long o = va - textVa;
            byte a = code[o], b = code[o + 1], c = code[o + 2];
            return (a == 0x55 && b == 0x8B && c == 0xEC) || (a == 0x56 && b == 0x8B && c == 0xF1) || (a == 0x83 && b == 0xEC) || (a == 0x81 && b == 0xEC)
                || (a == 0x6A && b == 0xFF && c == 0x68) || (a == 0x53 && b == 0x56) || (a == 0x53 && b == 0x8B && c == 0xDC);
        }

        static bool Filler(byte b) { return b == 0xCC || b == 0x90 || b == 0; }

        /// <summary>Rangos libres que no son solo relleno.</summary>
        static IEnumerable<long[]> Ranges(byte[] owner)
        {
            for (int i = 0; i < owner.Length; )
            {
                if (owner[i] != 0) { i++; continue; }
                int j = i;
                while (j < owner.Length && owner[j] == 0) j++;
                int a = i, b = j;
                while (a < b && Filler(code[a])) a++;
                while (b > a && Filler(code[b - 1])) b--;
                if (b > a) yield return new[] { textVa + a, (long)(b - a) };
                i = j;
            }
        }

        static long[] Classify(byte[] owner)
        {
            var r = new long[4];
            r[0] = owner.LongCount(s => s == 1 || s == 2);
            r[1] = owner.LongCount(s => s == 3);
            r[3] = Ranges(owner).Sum(x => x[1]);
            r[2] = owner.Length - r[0] - r[1] - r[3];
            return r;
        }
    }
}
