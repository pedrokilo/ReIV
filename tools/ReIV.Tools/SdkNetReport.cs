using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;

namespace ReIV.Tools
{
    /// <summary>
    /// Inventario de IV-SDK.Net: clases y structs, VALIDATE_SIZE / VALIDATE_OFFSET y clasificacion de las
    /// direcciones de 1070.ini que no son entradas del mapa de codigo. Lee el EXE canonico, no lo ejecuta.
    /// Son referencias de una fuente externa: no validan ni reconstruyen nada.
    /// </summary>
    public static class SdkNetReport
    {
        const string Canonical = "ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c";
        const string SourceDir = "contrib/IV SDK.Net/IV-SDK-DotNet-main/IVSDKDotNet/IVSDK";
        const string EntrySource = "IVSDKNet_1070";
        const string EntryCandidate = "entrada_candidata";

        sealed class Decl
        {
            public string Name, Kind, File, Size = "";
            public int Line, Offsets;
        }

        sealed class Member
        {
            public string Class, Name, Offset, File;
            public int Line;
        }

        sealed class Exe
        {
            public byte[] Data;
            public readonly List<long[]> Sections = new List<long[]>(); // va, tamano, desplazamiento, bytes en disco, ejecutable

            public long[] Section(long va) { return Sections.FirstOrDefault(s => va >= s[0] && va < s[0] + s[1]); }
            public int Offset(long va, int length)
            {
                var s = Section(va);
                return s != null && va - s[0] + length <= s[3] ? (int)(s[2] + va - s[0]) : -1;
            }
            public bool Code(long va) { var s = Section(va); return s != null && s[4] != 0 && Offset(va, 1) >= 0; }
        }

        public static void Write(string root, string exePath)
        {
            var memory = Path.Combine(root, "docs", "MemoryMap");
            var decls = new List<Decl>();
            var members = new List<Member>();
            var sizes = new List<Member>();
            var headers = Directory.GetFiles(Path.Combine(root, SourceDir.Replace('/', '\\')), "*.h")
                .OrderBy(p => p, StringComparer.OrdinalIgnoreCase).ToList();
            foreach (var path in headers) ParseHeader(root, path, decls, members, sizes);

            foreach (var v in sizes)
            {
                var d = Find(decls, v.Class, v.File);
                if (d != null) d.Size = v.Offset;
            }
            foreach (var m in members)
            {
                var d = Find(decls, m.Class, m.File);
                if (d != null) d.Offsets++;
            }

            var rtti = Csv.Read(Path.Combine(memory, "classes.csv")).ToLookup(r => r.Get("name"), StringComparer.Ordinal);
            var ivsdk = new HashSet<string>(Csv.Read(Path.Combine(memory, "sdk_classes.csv")).Select(r => r.Get("name")), StringComparer.Ordinal);

            Csv.Write(Path.Combine(memory, "sdknet_classes.csv"),
                new[] { "name", "kind", "size", "offsets", "rtti_va", "vtables", "in_iv_sdk", "file", "line", "status" },
                decls.Select(d => (IList<string>)new[]
                {
                    d.Name, d.Kind, d.Size, d.Offsets.ToString(),
                    string.Join(";", rtti[d.Name].Select(r => r.Get("type_descriptor_va"))),
                    string.Join(";", rtti[d.Name].Select(r => r.Get("vtables")).Where(v => v.Length > 0)),
                    ivsdk.Contains(d.Name) ? "True" : "False", d.File, d.Line.ToString(), "sdknet_declaration"
                }));
            Csv.Write(Path.Combine(memory, "sdknet_offsets.csv"),
                new[] { "class", "member", "offset", "file", "line", "status" },
                members.Select(m => (IList<string>)new[] { m.Class, m.Name, m.Offset, m.File, m.Line.ToString(), "sdknet_offset_not_validated" }));

            var addresses = ClassifyAddresses(memory, LoadExe(exePath));
            WriteSummary(memory, headers.Count, decls, members, sizes, rtti, ivsdk, addresses);
        }

        static Decl Find(List<Decl> decls, string name, string file)
        {
            var matches = decls.Where(d => d.Name == name || d.Name.EndsWith("::" + name, StringComparison.Ordinal)).ToList();
            return matches.FirstOrDefault(d => d.File == file) ?? matches.FirstOrDefault();
        }

        static void ParseHeader(string root, string path, List<Decl> decls, List<Member> members, List<Member> sizes)
        {
            var file = Repo.Rel(root, path);
            var text = File.ReadAllText(path, Encoding.UTF8);
            var clean = Regex.Replace(text, @"//[^\n]*|/\*.*?\*/", m => new string(m.Value.Select(c => c == '\n' ? '\n' : ' ').ToArray()), RegexOptions.Singleline);
            clean = Regex.Replace(clean, @"(?m)^[ \t]*#[ \t]*define[^\n]*(\\\r?\n[^\n]*)*", m => new string(m.Value.Select(c => c == '\n' ? '\n' : ' ').ToArray()));
            Func<int, int> lineOf = pos => clean.Take(pos).Count(c => c == '\n') + 1;

            var tokens = new Regex(@"\bnamespace\s+([A-Za-z_]\w*(?:::\w+)*)\s*\{|\b(enum\s+)?(?<!enum\s)\b(class|struct|union)\s+([A-Za-z_]\w*)\s*(?:final\s*)?(?::(?!:)[^;{}()]*)?\{|[{}]");
            var stack = new List<string>(); // nombre del ambito, o "" si es un bloque anonimo
            foreach (Match m in tokens.Matches(clean))
            {
                if (m.Value == "}") { if (stack.Count > 0) stack.RemoveAt(stack.Count - 1); }
                else if (m.Value == "{") stack.Add("");
                else if (m.Groups[1].Success) stack.Add(m.Groups[1].Value);
                else
                {
                    if (!m.Groups[2].Success && m.Groups[3].Value != "union")
                        decls.Add(new Decl
                        {
                            Name = string.Join("::", stack.Where(s => s.Length > 0).Concat(new[] { m.Groups[4].Value })),
                            Kind = m.Groups[3].Value, File = file, Line = lineOf(m.Index)
                        });
                    stack.Add(m.Groups[2].Success ? "" : m.Groups[4].Value);
                }
            }

            foreach (Match m in Regex.Matches(clean, @"\bVALIDATE_SIZE\s*\(\s*([\w:]+)\s*,\s*([^\)]+?)\s*\)"))
                sizes.Add(new Member { Class = m.Groups[1].Value, Offset = m.Groups[2].Value, File = file, Line = lineOf(m.Index) });
            foreach (Match m in Regex.Matches(clean, @"\bVALIDATE_OFFSET\s*\(\s*([\w:]+)\s*,\s*([\w\.\[\]]+)\s*,\s*([^\)]+?)\s*\)"))
                members.Add(new Member { Class = m.Groups[1].Value, Name = m.Groups[2].Value, Offset = m.Groups[3].Value, File = file, Line = lineOf(m.Index) });
        }

        static Exe LoadExe(string path)
        {
            var exe = new Exe { Data = File.ReadAllBytes(path) };
            using (var sha = SHA256.Create())
                if (BitConverter.ToString(sha.ComputeHash(exe.Data)).Replace("-", "").ToLowerInvariant() != Canonical)
                    throw new InvalidOperationException("EXE no canonico: " + path);
            int pe = BitConverter.ToInt32(exe.Data, 60);
            int count = BitConverter.ToUInt16(exe.Data, pe + 6), optional = BitConverter.ToUInt16(exe.Data, pe + 20);
            long imageBase = BitConverter.ToUInt32(exe.Data, pe + 52);
            for (int i = 0; i < count; i++)
            {
                int p = pe + 24 + optional + i * 40;
                long virtualSize = BitConverter.ToUInt32(exe.Data, p + 8), rva = BitConverter.ToUInt32(exe.Data, p + 12);
                long rawSize = BitConverter.ToUInt32(exe.Data, p + 16), raw = BitConverter.ToUInt32(exe.Data, p + 20);
                bool executable = (BitConverter.ToUInt32(exe.Data, p + 36) & 0x20000000) != 0;
                exe.Sections.Add(new[] { imageBase + rva, Math.Max(virtualSize, rawSize), raw, rawSize, executable ? 1L : 0L });
            }
            return exe;
        }

        static string Hex(long value) { return "0x" + value.ToString("x8"); }

        static List<Dictionary<string, string>> ClassifyAddresses(string memory, Exe exe)
        {
            // Las entradas que este mismo inventario aporto al mapa se excluyen para que la repeticion sea estable.
            var map = Csv.Read(Path.Combine(memory, "code_addresses.csv")).Where(r => r.Get("source") != EntrySource && r.Get("status") != "static_entry_candidate")
                .Select(r => new[] { Csv.Hex(r.Get("va")), Csv.Hex("0"), ParseInt(r.Get("body_bytes")) })
                .OrderBy(r => r[0]).ToList();
            var starts = map.Select(r => r[0]).ToList();

            var calls = new Dictionary<long, int>();
            foreach (var s in exe.Sections.Where(s => s[4] != 0))
                for (long i = 0; i + 5 <= s[3]; i++)
                {
                    int p = (int)(s[2] + i);
                    if (exe.Data[p] != 0xE8 && exe.Data[p] != 0xE9) continue;
                    long target = (s[0] + i + 5 + BitConverter.ToInt32(exe.Data, p + 1)) & 0xFFFFFFFFL;
                    int n; calls.TryGetValue(target, out n); calls[target] = n + 1;
                }

            var result = new List<Dictionary<string, string>>();
            var byVa = new Dictionary<long, Dictionary<string, string>>();
            foreach (var r in Csv.Read(Path.Combine(memory, "sdknet_addresses.csv")))
            {
                if (r.Get("kind") != "function_or_code") continue;
                long va = Csv.Hex(r.Get("va"));
                int index = starts.BinarySearch(va);
                if (index >= 0) continue;
                string label = r.Get("owner") + "::" + r.Get("name");
                Dictionary<string, string> row;
                if (byVa.TryGetValue(va, out row)) { row["names"] += ";" + label; row["ini_lines"] += ";" + r.Get("line"); continue; }

                int previous = ~index - 1;
                long start = previous < 0 ? -1 : starts[previous];
                bool inside = start >= 0 && va < start + map[previous][2];
                int o = exe.Offset(va, 8);
                if (o < 6) throw new InvalidOperationException("Direccion sin bytes en disco: " + Hex(va));
                var d = exe.Data;
                string category = "sin_clasificar", target = "", detail = "";
                bool afterPadding = va % 16 == 0 && (d[o - 1] == 0xCC || d[o - 1] == 0xC3 || d[o - 3] == 0xC2);
                long operand = BitConverter.ToUInt32(d, o);
                if (afterPadding && d[o] != 0xE8 && d[o] != 0xE9) category = EntryCandidate;
                else if ((d[o] == 0xE8 || d[o] == 0xE9) && exe.Code((va + 5 + BitConverter.ToInt32(d, o + 1)) & 0xFFFFFFFFL))
                {
                    category = d[o] == 0xE8 ? "sitio_call" : "sitio_jmp";
                    target = Hex((va + 5 + BitConverter.ToInt32(d, o + 1)) & 0xFFFFFFFFL);
                }
                else if (d[o - 1] == 0x68 && exe.Section(operand) != null && exe.Section(operand)[4] == 0)
                {
                    category = "operando_push_cadena";
                    target = Hex(operand);
                    int s = exe.Offset(operand, 1), e = s;
                    while (e >= 0 && e < d.Length && e - s < 120 && d[e] != 0) e++;
                    if (s >= 0) detail = Encoding.ASCII.GetString(d, s, e - s);
                }
                else if (d[o - 6] == 0xC7 && d[o - 5] == 0x05)
                {
                    category = "operando_inmediato";
                    detail = "mov dword [" + Hex(BitConverter.ToUInt32(d, o - 4)) + "], " + operand;
                }

                int count; calls.TryGetValue(va, out count);
                row = new Dictionary<string, string>
                {
                    { "va", Hex(va) }, { "rva", Hex(va - Repo.ImageBase) }, { "names", label }, { "category", category },
                    { "containing_entry", inside ? Hex(start) : "" }, { "target_va", target },
                    { "target_in_map", target.Length > 0 && category.StartsWith("sitio_", StringComparison.Ordinal) ? (starts.BinarySearch(Csv.Hex(target)) >= 0 ? "True" : "False") : "" },
                    { "rel32_refs", count.ToString() },
                    { "bytes", BitConverter.ToString(d, o - 6, 6).Replace("-", "") + "|" + BitConverter.ToString(d, o, 8).Replace("-", "") },
                    { "detail", detail }, { "ini_lines", r.Get("line") }, { "status", "sdknet_1070_reference_not_validated" }
                };
                byVa[va] = row;
                result.Add(row);
            }

            result = result.OrderBy(r => r["va"], StringComparer.Ordinal).ToList();
            var columns = new[] { "va", "rva", "names", "category", "containing_entry", "target_va", "target_in_map", "rel32_refs", "bytes", "detail", "ini_lines", "status" };
            Csv.Write(Path.Combine(memory, "sdknet_unmapped_addresses.csv"), columns,
                result.Select(r => (IList<string>)columns.Select(c => r[c]).ToArray()));
            return result;
        }

        static long ParseInt(string value) { long n; return long.TryParse(value, out n) ? n : 0; }

        static void WriteSummary(string memory, int headers, List<Decl> decls, List<Member> members, List<Member> sizes,
                                 ILookup<string, Dictionary<string, string>> rtti, HashSet<string> ivsdk,
                                 List<Dictionary<string, string>> addresses)
        {
            var names = decls.Select(d => d.Name).Distinct().ToList();
            var sb = new StringBuilder();
            sb.AppendLine("# Inventario de IV-SDK.Net");
            sb.AppendLine();
            sb.AppendLine("[Mapa de memoria](README.md) · [Cruce de SDKs](SdkCrossReference.md)");
            sb.AppendLine();
            sb.AppendLine("> Generado por `tools/ReIV.Tools sdknet` (C#). Son declaraciones de una fuente externa: **no** validan clases, offsets ni funciones.");
            sb.AppendLine();
            sb.AppendLine("Alcance: los headers de `" + SourceDir + "` (sin subcarpetas; el wrapper .NET y la copia anidada no se cuentan). El parser es textual: no evalúa preprocesador ni plantillas.");
            sb.AppendLine();
            sb.AppendLine("| Inventario | Encontrado |");
            sb.AppendLine("| --- | ---: |");
            Action<string, int> line = (label, value) => sb.AppendLine("| " + label + " | " + value + " |");
            line("Headers leídos", headers);
            line("Declaraciones de clases/structs", decls.Count);
            line("Nombres únicos", names.Count);
            line("Nombres que coinciden con un tipo RTTI", names.Count(n => rtti[n].Any()));
            line("Nombres que también declara IV-SDK", names.Count(ivsdk.Contains));
            line("Nombres que no declara IV-SDK", names.Count(n => !ivsdk.Contains(n)));
            line("`VALIDATE_SIZE`", sizes.Count);
            line("`VALIDATE_OFFSET`", members.Count);
            line("Tipos con al menos un offset", members.Select(m => m.Class).Distinct().Count());
            sb.AppendLine();
            sb.AppendLine("Detalle: [sdknet_classes.csv](sdknet_classes.csv) y [sdknet_offsets.csv](sdknet_offsets.csv).");
            sb.AppendLine();
            sb.AppendLine("## Direcciones de `1070.ini` que no eran entradas del mapa de código");
            sb.AppendLine();
            sb.AppendLine("La categoría se decide por los bytes del EXE canónico en la dirección y sus vecinos; es una heurística, no un desensamblado completo.");
            sb.AppendLine();
            sb.AppendLine("| Categoría | Direcciones | Criterio |");
            sb.AppendLine("| --- | ---: | --- |");
            var criteria = new Dictionary<string, string>
            {
                { EntryCandidate, "Alineada a 16 y precedida por relleno `CC` o `RET`: función que Ghidra no detectó. Se añade al mapa con fuente `" + EntrySource + "`." },
                { "sitio_call", "Instrucción `CALL rel32` a mitad de código (punto de enganche). No es una entrada." },
                { "sitio_jmp", "Instrucción `JMP rel32` a mitad de código. No es una entrada." },
                { "operando_push_cadena", "Operando de `PUSH imm32` que apunta a una cadena (punto de parcheo de ruta). No es una entrada." },
                { "operando_inmediato", "Inmediato de `MOV dword [addr], imm32` (constante parcheable). No es una entrada." },
                { "sin_clasificar", "Ninguno de los criterios anteriores." }
            };
            foreach (var g in addresses.GroupBy(r => r["category"]).OrderByDescending(g => g.Count()))
                sb.AppendLine("| `" + g.Key + "` | " + g.Count() + " | " + criteria[g.Key] + " |");
            sb.AppendLine("| **Total** | " + addresses.Count + " | |");
            sb.AppendLine();
            sb.AppendLine("| VA | Nombre en `1070.ini` | Categoría | Entrada de Ghidra que la contiene | Destino | Detalle |");
            sb.AppendLine("| --- | --- | --- | --- | --- | --- |");
            Func<string, string> code = v => v.Length > 0 ? "`" + v + "`" : "";
            foreach (var r in addresses)
                sb.AppendLine("| `" + r["va"] + "` | " + code(r["names"]) + " | " + r["category"] + " | " + code(r["containing_entry"]) + " | " + code(r["target_va"]) + " | " + code(r["detail"]) + " |");
            Repo.WriteText(Path.Combine(memory, "SdkNetInventory.md"), sb.ToString());
            Console.WriteLine("IV-SDK.Net: " + decls.Count + " declaraciones; " + sizes.Count + " VALIDATE_SIZE; " + members.Count + " VALIDATE_OFFSET; " +
                addresses.Count + " direcciones: " + string.Join("; ", addresses.GroupBy(r => r["category"]).Select(g => g.Key + " " + g.Count())));
        }
    }
}
