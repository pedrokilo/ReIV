// Salida de ClassFields.cs: agrupa accesos en campos, cruza nombres de los SDK (layouts.csv) y
// escribe fields_cped.csv y Fields_CPed.md.
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;

namespace ReIV.Tools
{
    static class Output
    {
        public class A { public long Off, Va, Fn, Mask; public int Width; public bool Read, Write, Float, Signed, Unsigned, Int, Addr, Indexed, Bulk, Direct; public string Root; }

        class F
        {
            public long Off; public int Width; public List<string> Names = new List<string>(), Sdk = new List<string>(); public string SdkType = "", Status = "", Note = "", Confidence = "";
            public List<A> Acc = new List<A>(); public List<long> Sub = new List<long>();
        }

        static readonly string[] Classes = { "CEntity", "CDynamicEntity", "CPhysical", "CPed" };
        static readonly long[] Start = { 0, 0x70, 0x110, 0x210 }, End = { 0x70, 0x110, 0x210, 0xF00 };
        static int ClassIndex(long off) { for (int i = 0; i < 4; i++) if (off < End[i]) return i; return 3; }
        static string H(long v) { return "0x" + v.ToString("X"); }
        static long N(string s) { return s.Length == 0 ? -1 : Convert.ToInt64(s, 16); }

        // Contradicciones entre SDK decididas por el codigo: offset|nombre -> (se acepta, motivo).
        static readonly Dictionary<string, string> Rejected = new Dictionary<string, string>
        {
            { "0xAA0|m_fCurrentHeading", "0x008A7D40 copia un vector de 3 float a 0xAA0..0xAA8; el heading es 0xAB0 (setter 0x0089D0F0)" },
            { "0xAA4|m_fDesiredHeading", "0xAA4 es la segunda componente del vector de 0xAA0 (0x008A7D46); el heading deseado es 0xAB4" },
            { "0xA74|m_nDeathState", "0x00444419 lee 0xA84 y lo compara con 1 y 2" },
            { "0xA84|m_fMaxHealth", "0xA84 se compara como entero (0x0044441F); la salud maxima es 0xA94" },
            { "0xB30|m_pVehicle", "0xB30 se accede como float; el puntero es 0xB40" },
            { "0x7BC|m_nRagdollTime", "0x0089C3A0 guarda el tiempo global en 0x7CC; 0x7BC guarda un puntero usado como this (0x008A6824)" },
        };
        static readonly Dictionary<string, string> Doubtful = new Dictionary<string, string>
        {
            { "0x4|m_nCurrentWeaponSlot", "solo plugin-sdk; un indice de arma en CEntity no lo corrobora ningun otro SDK" },
            { "0xBE0|m_nLegIK", "plugin-sdk lo declara entero y el EXE solo escribe float" },
        };

        public static void Write(string map, string outDir, List<A> all, Dictionary<long, SortedSet<string>> types, int roots)
        {
            var layouts = Csv.Read(Path.Combine(map, "layouts.csv")).Where(r => r.Get("kind") == "field" && (Classes.Contains(r.Get("class")) || r.Get("class") == "CPlayerPed")).ToList();
            var bits = Bits(Path.Combine(map, "..", "..", "contrib"), layouts);

            // ---- nombres ----
            var named = new SortedDictionary<long, F>();
            Func<long, F> at = off => { F f; if (!named.TryGetValue(off, out f)) named[off] = f = new F { Off = off }; return f; };
            Action<long, int, string, string, string> add = (off, width, name, sdk, type) =>
            {
                var f = at(off);
                string why;
                if (Rejected.TryGetValue(H(off) + "|" + name, out why)) { f.Note = Join(f.Note, "nombre descartado " + name + " (" + sdk + "): " + why); return; }
                if (!f.Names.Contains(name)) f.Names.Add(name);
                foreach (var s in sdk.Split(';')) if (!f.Sdk.Contains(s)) f.Sdk.Add(s);
                f.Width = Math.Max(f.Width, width);
                if (f.SdkType.Length == 0) f.SdkType = type;
            };
            foreach (var r in layouts)
            {
                long off = N(r.Get("offset")); string name = r.Get("member"), type = r.Get("type"), sdk = r.Get("sdk"); int size = (int)Math.Max(0, N(r.Get("size")));
                if (type == "PedWeapons")
                {
                    add(off + 0x18, 4, name + ".m_nActiveWeaponSlot", "IV-SDK", "uint32_t");
                    add(off + 0x2C, 4, name + ".m_pWeaponObject", "IV-SDK", "CObject*");
                    for (int i = 0; i < 12; i++)
                    {
                        add(off + 0x3C + i * 12, 4, name + ".m_aWeapons[" + i + "].m_nType", "IV-SDK", "uint32_t");
                        add(off + 0x40 + i * 12, 4, name + ".m_aWeapons[" + i + "].m_pAmmo", "IV-SDK", "uint32_t*");
                        add(off + 0x44 + i * 12, 1, name + ".m_aWeapons[" + i + "].m_nHasModelLoaded", "IV-SDK", "uint8_t");
                    }
                }
                else if (type == "CSimpleTransform")
                {
                    var parts = new[] { "m_vPosition.x", "m_vPosition.y", "m_vPosition.z", "m_fHeading" };
                    for (int i = 0; i < 4; i++) add(off + i * 4, 4, name + "." + parts[i], sdk, "float");
                }
                else if (type == "CVector" || type == "CQuaternion" || type.StartsWith("rage::Vector"))
                    for (int i = 0; i < size / 4; i++) add(off + i * 4, 4, name + "." + "xyzw"[i], sdk, "float");
                else if (type.EndsWith("[]")) add(off, 1, name + "[" + size + "]", sdk, type);
                else add(off, size, name, sdk, type);
            }

            // ---- accesos por offset ----
            var byOff = all.GroupBy(a => a.Off).ToDictionary(g => g.Key, g => g.OrderBy(a => a.Va).ToList());
            var fields = new List<F>(); F last = null; long covered = 0;
            foreach (var off in byOff.Keys.Union(named.Keys).OrderBy(x => x))
            {
                F f; named.TryGetValue(off, out f);
                List<A> acc; if (!byOff.TryGetValue(off, out acc)) acc = new List<A>();
                bool isNamed = f != null && f.Names.Count > 0;
                if (!isNamed && acc.Count == 0 && f == null) continue;
                var sized = acc.Where(a => a.Width > 0 && !a.Bulk).ToList();
                if (!isNamed && last != null && off < last.Off + last.Width)
                {
                    // acceso interior: si domina el acceso por bytes al campo anterior, se parte
                    int narrow = last.Acc.Count(a => a.Width > 0 && a.Width <= off - last.Off), wide = last.Acc.Count(a => a.Width > off - last.Off);
                    if (last.Names.Count == 0 && narrow >= wide && narrow > 0) last.Width = (int)Math.Min(last.Width, off - last.Off);
                    else { if (acc.Count > 0) { last.Sub.Add(off); last.Acc.AddRange(acc); } if (f == null) continue; }
                }
                if (f == null) f = new F { Off = off };
                if (!isNamed) f.Width = sized.Count == 0 ? 0 : sized.Max(a => a.Width);
                f.Acc.AddRange(acc);
                fields.Add(f);
                if (f.Width > 0) last = f;
            }

            // ---- tipo, confianza, estado ----
            var md = new StringBuilder();
            var rows = new List<IList<string>>();
            foreach (var f in fields)
            {
                var own = f.Acc.Where(a => a.Off == f.Off).ToList();
                var sized = own.Where(a => a.Width > 0 && !a.Bulk).ToList();
                int fns = f.Acc.Select(a => a.Fn).Distinct().Count();
                SortedSet<string> t; types.TryGetValue(f.Off, out t);
                var ev = new List<string>();
                if (t != null) ev.AddRange(t);
                if (own.Any(a => a.Float)) ev.Add("float");
                if (own.Any(a => a.Int)) ev.Add("entero(x87)");
                if (own.Any(a => a.Signed)) ev.Add("con signo");
                if (own.Any(a => a.Unsigned)) ev.Add("sin signo");
                if (own.Any(a => a.Indexed)) ev.Add("base de indexado");
                if (own.Any(a => a.Addr)) ev.Add("direccion tomada");
                long mask = f.Acc.Where(a => a.Off == f.Off).Aggregate(0L, (m, a) => m | a.Mask);
                var bitNames = new List<string>();
                foreach (var b in bits.Where(b => b.Item1 >= f.Off && b.Item1 < f.Off + Math.Max(1, f.Width)))
                {
                    long bit = (b.Item1 - f.Off) * 8 + b.Item2;
                    bool tested = f.Acc.Any(a => a.Off * 8 <= b.Item1 * 8 + b.Item2 && (b.Item1 - a.Off) * 8 + b.Item2 < 32 && a.Off >= f.Off && (a.Mask >> (int)((b.Item1 - a.Off) * 8 + b.Item2) & 1) != 0);
                    bitNames.Add("bit " + bit + " " + b.Item3 + " (" + b.Item4 + (tested ? ", mascara vista" : ", mascara no vista") + ")");
                }
                if (mask != 0) ev.Add("bits mascara " + H(mask));

                var widths = string.Join("/", sized.GroupBy(a => a.Width).OrderByDescending(g => g.Count()).Select(g => g.Key + "B"));
                bool isNamed = f.Names.Count > 0;
                // acceso coherente con el nombre: ancho declarado (bits: cualquier ancho dentro de la palabra)
                bool match = sized.Any(a => a.Width == f.Width) || bitNames.Count > 0 && sized.Count > 0 || f.SdkType.EndsWith("[]") && own.Count > 0 || f.SdkType == "struct" && sized.Count > 0;
                var doubt = f.Names.Select(x => H(f.Off) + "|" + x).FirstOrDefault(Doubtful.ContainsKey);
                if (isNamed)
                {
                    if (doubt != null) { f.Status = "nombre_dudoso"; f.Note = Join(f.Note, Doubtful[doubt]); }
                    else if (f.Off > 0xA70 && f.Sdk.Count == 1 && f.Sdk[0] == "plugin-sdk") { f.Status = "nombre_dudoso"; f.Note = Join(f.Note, "solo plugin-sdk por encima de 0xA70, donde sus offsets van 0x10 por detras del EXE (heading, estado de muerte, vehiculo)"); }
                    else if (sized.Count == 0) f.Status = own.Count > 0 ? "solo_direccion" : "solo_sdk";
                    else if (!match) { f.Status = "ancho_distinto"; f.Note = Join(f.Note, "SDK " + f.Width + "B, EXE " + widths); }
                    else f.Status = "confirmado_exe";
                }
                else f.Status = sized.Count > 0 ? "acceso_sin_nombre" : "solo_direccion";
                bool direct = f.Acc.Any(a => a.Direct && a.Width > 0);
                f.Confidence = sized.Count == 0 ? (own.Count > 0 ? "baja" : "ninguna") : direct && fns >= 2 ? "alta" : direct || fns >= 2 ? "media" : "baja";
                var name = isNamed ? string.Join("|", f.Names) : "field_" + f.Off.ToString("X");
                if (f.Sub.Count > 0) f.Note = Join(f.Note, "accesos interiores en " + string.Join(" ", f.Sub.Select(H)));
                if (bitNames.Count > 0) f.Note = Join(f.Note, string.Join("; ", bitNames));
                rows.Add(new[] { Classes[ClassIndex(f.Off)], H(f.Off), f.Width == 0 ? "" : f.Width.ToString(), name, f.SdkType, string.Join(";", f.Sdk), string.Join("; ", ev), widths,
                    B(f.Acc.Any(a => a.Read)), B(f.Acc.Any(a => a.Write)), fns.ToString(), f.Acc.Select(a => a.Va).Distinct().Count().ToString(),
                    string.Join(" ", f.Acc.OrderByDescending(a => a.Direct).ThenBy(a => a.Va).Select(a => "0x" + a.Va.ToString("X8")).Distinct().Take(6)),
                    f.Acc.Any(a => a.Root == "CPlayerPed") ? "si" : "", f.Confidence, f.Status, f.Note });
            }

            // ---- huecos ----
            var used = new bool[0xF00];
            foreach (var a in all) if (!a.Bulk) for (int i = 0; i < a.Width && a.Off + i < 0xF00; i++) used[a.Off + i] = true;
            var gaps = new List<Tuple<long, long>>();
            for (int c = 0; c < 4; c++)
                for (long o = Start[c]; o < End[c]; o++)
                {
                    if (used[o]) continue;
                    long e = o; while (e < End[c] && !used[e]) e++;
                    gaps.Add(Tuple.Create(o, e));
                    var sdkInside = fields.Where(f => f.Off >= o && f.Off < e && f.Names.Count > 0).Select(f => string.Join("|", f.Names)).ToList();
                    rows.Add(new[] { Classes[c], H(o), (e - o).ToString(), "", "", "", "", "", "", "", "0", "0", "", "", "", "hueco", sdkInside.Count > 0 ? "nombres SDK sin acceso: " + string.Join(", ", sdkInside) : "" });
                    o = e - 1;
                }
            var columns = new[] { "class", "offset", "width", "name", "sdk_type", "sdk", "type_evidence", "exe_widths", "read", "write", "functions", "instructions", "accessors", "cplayerped", "confidence", "status", "note" };
            rows = rows.OrderBy(r => N(r[1])).ToList();
            Csv.Write(Path.Combine(outDir, "fields_cped.csv"), columns, rows);

            // ---- resumen ----
            var before = Classes.Select(c => layouts.Where(r => r.Get("class") == c && r.Get("status") == "confirmado_exe").Select(r => r.Get("offset")).Distinct().Count()).ToArray();
            var data = rows.Where(r => r[15] != "hueco").ToList();
            md.Append("# Campos de CEntity, CDynamicEntity, CPhysical, CPed y CPlayerPed\n\n");
            md.Append("Generado por `tools/ReIV.Tools/ClassFields.cs` y `ClassFieldsOutput.cs` (estatico) contra `GTAIV.exe` 1.0.7.0, SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`. Detalle (un campo o hueco por fila) en [fields_cped.csv](fields_cped.csv).\n\n");
            md.Append("## Metodo y limites\n\n- " + roots + " funciones de partida: ranuras de vtables de CEntity y derivadas, constructores/destructores, `inventory_cped.csv` confirmado y miembros `__thiscall` de los SDK.\n");
            md.Append("- `this` se propaga por registros, pila, subobjetos (`this+k`) y llamadas directas o virtuales resueltas (hasta 7 niveles). Una funcion alcanzada desde una clase mas baja, o que bifurca por tipo de entidad, solo aporta hasta el limite de esa clase.\n");
            md.Append("- El EXE prueba offset, ancho y forma de uso; **nunca el nombre**. Los nombres son de los SDK o `field_<offset>`.\n");
            md.Append("- No se ven accesos hechos desde otras clases a traves de un puntero al ped, ni copias con indice calculado. Un hueco no significa que el byte no se use.\n");
            md.Append("- Analisis por flujo, sin condiciones de camino: un campo con confianza `baja` puede venir de una rama de otra clase.\n");
            md.Append("- CPlayerPed mide 0xF00, igual que la ranura del pool de peds: no tiene campos propios. La columna `cplayerped` marca los que usan sus metodos.\n\n");
            md.Append("## Estados y confianza\n\n- `confirmado_exe`: nombre de SDK con acceso del ancho declarado. `ancho_distinto`: acceso con otro ancho. `nombre_dudoso`: hay acceso o declaracion, pero el nombre no es fiable. `solo_direccion`: solo se toma su direccion. `solo_sdk`: sin acceso. `acceso_sin_nombre`: acceso sin nombre en los SDK.\n");
            md.Append("- `alta`: acceso directo en un metodo de partida y 2 o mas funciones. `media`: una de las dos cosas. `baja`: una sola funcion alcanzada por propagacion, o solo direccion.\n\n");
            md.Append("## Resumen\n\n`antes` = offsets con nombre confirmados en [Layouts.md](Layouts.md). `accedidos` = campos con algun acceso de ancho conocido. Los subcampos de vectores, armas y transformacion cuentan por separado.\n\n");
            md.Append("| clase | rango | antes | confirmado_exe | acceso_sin_nombre | nombre_dudoso | ancho_distinto | solo_direccion | solo_sdk | accedidos | bytes accedidos | bytes sin acceso |\n|---|---|---|---|---|---|---|---|---|---|---|---|\n");
            for (int c = 0; c < 4; c++)
            {
                var k = data.Where(r => r[0] == Classes[c]).ToList();
                Func<string, int> count = s => k.Count(r => r[15] == s);
                long bytes = End[c] - Start[c], touched = 0; for (long o = Start[c]; o < End[c]; o++) if (used[o]) touched++;
                md.Append("| " + Classes[c] + " | " + H(Start[c]) + "-" + H(End[c]) + " | " + before[c] + " | " + count("confirmado_exe") + " | " + count("acceso_sin_nombre") + " | " + count("nombre_dudoso") + " | " + count("ancho_distinto") + " | " + count("solo_direccion") + " | " + count("solo_sdk") + " | " + k.Count(r => r[7].Length > 0) + " | " + touched + " | " + (bytes - touched) + " |\n");
            }
            md.Append("\nConfianza de los campos accedidos: " + string.Join(", ", new[] { "alta", "media", "baja" }.Select(c => c + " " + data.Count(r => r[14] == c && r[7].Length > 0))) + ".\n\n");
            md.Append("## Contradicciones entre SDK decididas por el EXE\n\n| offset | nombre descartado | motivo |\n|---|---|---|\n");
            foreach (var r in Rejected) { var p = r.Key.Split('|'); md.Append("| " + p[0] + " | `" + p[1] + "` | " + r.Value + " |\n"); }
            var seen = all.Where(a => a.Off == 0x26C && a.Mask != 0).GroupBy(a => a.Mask).OrderByDescending(g => g.Count()).Take(5).Select(g => H(g.Key) + " (" + g.Count() + ")");
            md.Append("\nBits de 0x26C: mascaras mas usadas por el EXE " + string.Join(", ", seen) + ". IV-SDK pone `bInCar` en el bit 3 y la declaracion de plugin-sdk deja `m_bInVehicle` en el bit 0; ninguno corresponde a la mascara 0x4 (bit 2), la mas frecuente. Los nombres de bits no estan confirmados. Detalle por bit en la columna `note`.\n\n");
            md.Append("## Huecos de 16 bytes o mas\n\n| clase | desde | hasta | bytes |\n|---|---|---|---|\n");
            foreach (var g in gaps.Where(g => g.Item2 - g.Item1 >= 16)) md.Append("| " + Classes[ClassIndex(g.Item1)] + " | " + H(g.Item1) + " | " + H(g.Item2) + " | " + (g.Item2 - g.Item1) + " |\n");
            md.Append("\n## Campos con nombre\n\n| clase | offset | ancho | nombre | estado | confianza |\n|---|---|---|---|---|---|\n");
            foreach (var r in data.Where(r => r[5].Length > 0 && !r[3].Contains("m_aWeapons[") )) md.Append("| " + r[0] + " | " + r[1] + " | " + r[2] + " | `" + r[3].Replace("|", "` `") + "` | " + r[15] + " | " + r[14] + " |\n");
            File.WriteAllText(Path.Combine(outDir, "Fields_CPed.md"), md.ToString(), new UTF8Encoding(false));
            Console.WriteLine(md.ToString().Substring(md.ToString().IndexOf("## Resumen"), 900));
        }

        static string B(bool b) { return b ? "si" : ""; }
        static string Join(string a, string b) { return a.Length == 0 ? b : a + "; " + b; }

        // Posicion de cada bit con nombre: corridas de campos de bits de las cabeceras, ancladas en layouts.csv.
        static List<Tuple<long, int, string, string>> Bits(string contrib, List<Dictionary<string, string>> layouts)
        {
            var result = new List<Tuple<long, int, string, string>>();
            var plugin = Directory.GetDirectories(contrib, "Plugin SDK*").First();
            var dirs = new[] { Tuple.Create("IV-SDK", Path.Combine(contrib, "IV SDK", "IV-SDK-main", "include")), Tuple.Create("plugin-sdk", Path.Combine(plugin, "plugin-sdk-master", "plugin_IV", "game_IV")) };
            foreach (var d in dirs)
                foreach (var cls in Classes)
                {
                    var path = Path.Combine(d.Item2, cls + ".h"); if (!File.Exists(path)) continue;
                    var text = Regex.Replace(File.ReadAllText(path), @"//[^\n]*", "");
                    foreach (Match run in Regex.Matches(text, @"(?:\b(?:unsigned int|uint32_t|uint8_t)\s+\w+\s*:\s*\d+\s*;\s*)+(?:\}\s*(?<owner>\w+))?"))
                    {
                        var decls = Regex.Matches(run.Value, @"\s(\w+)\s*:\s*(\d+)").Cast<Match>().Select(m => Tuple.Create(m.Groups[1].Value, int.Parse(m.Groups[2].Value))).ToList();
                        var anchors = layouts.Where(r => r.Get("class") == cls && r.Get("sdk").Split(';').Contains(d.Item1)).ToList();
                        long anchor = -1; int anchorBit = 0, bit = 0;
                        if (run.Groups["owner"].Success)
                        {
                            var a = anchors.FirstOrDefault(r => r.Get("member") == run.Groups["owner"].Value);
                            if (a != null) anchor = N(a.Get("offset"));
                        }
                        else
                            foreach (var x in decls)
                            {
                                var a = anchors.FirstOrDefault(r => r.Get("member") == x.Item1);
                                if (a != null) { anchor = N(a.Get("offset")); anchorBit = bit; break; }
                                bit += x.Item2;
                            }
                        if (anchor < 0) continue;
                        long start = anchor * 8 - anchorBit / 32 * 32; bit = 0;
                        foreach (var x in decls)
                        {
                            if (x.Item2 == 1 && !Regex.IsMatch(x.Item1, @"^(pad|flag)\d*$|Flags\d?_\d+$"))
                                result.Add(Tuple.Create((start + bit) / 32 * 4, (int)((start + bit) % 32), x.Item1, d.Item1));
                            bit += x.Item2;
                        }
                    }
                }
            return result;
        }
    }
}
