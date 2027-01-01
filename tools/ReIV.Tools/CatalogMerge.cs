using System;
using System.Collections.Generic;
using System.IO;

namespace ReIV.Tools
{
    /// <summary>
    /// Une por direccion los resultados de catalog_validation.csv, catalog_review.csv, ProvenanceClasses.csv y
    /// thirdparty_ranges.csv (y las atribuciones de clase de confianza alta de seed_analysis.csv), y decide que entradas no se reconstruyen. Solo excluye lo identificado con evidencia.
    /// </summary>
    public static class CatalogMerge
    {
        public const string Rebuild = "reconstruir";
        public const string NotFunction = "no_es_funcion";
        public const string Crt = "crt";
        public const string Generated = "generado";
        public const string ThirdParty = "terceros";

        public sealed class Info
        {
            public string Verdict = "", Reason = "", Owner = "", Confidence = "", Name = "", Group = "";
            public bool ThirdParty;
        }

        public static Dictionary<long, Info> Load(string memory)
        {
            var map = new Dictionary<long, Info>();
            Func<string, Info> at = text =>
            {
                long va = Csv.Hex(text);
                Info i;
                if (!map.TryGetValue(va, out i)) map[va] = i = new Info();
                return i;
            };
            foreach (var r in Required(memory, "catalog_validation.csv"))
            {
                var i = at(r.Get("va"));
                i.Verdict = r.Get("verdict"); i.Reason = r.Get("reason");
                i.Owner = r.Get("owner"); i.Confidence = r.Get("owner_confidence"); i.Name = r.Get("name_candidate");
            }
            // La revision solo sustituye el veredicto de las que seguian «probable».
            foreach (var r in Required(memory, "catalog_review.csv"))
            {
                var i = at(r.Get("va"));
                if (i.Verdict != "probable") throw new InvalidOperationException("catalog_review.csv no corresponde a catalog_validation.csv: " + r.Get("va"));
                i.Verdict = r.Get("verdict"); i.Reason = r.Get("reason");
            }
            foreach (var r in Required(memory, "ProvenanceClasses.csv")) at(r.Get("va")).Group = r.Get("group");
            foreach (var r in Required(memory, "thirdparty_ranges.csv"))
                if (r.Get("exclude") == "1") at(r.Get("va")).ThirdParty = true;
            // Del analisis por semillas solo se toma la confianza alta; media y baja no asignan clase.
            foreach (var r in Required(memory, "seed_analysis.csv"))
            {
                if (r.Get("confianza") != "alta" || r.Get("tipo") == "contradice") continue;
                var i = at(r.Get("va"));
                if (i.Confidence == "alta" && i.Owner.Length > 0) continue;
                i.Owner = r.Get("clase"); i.Confidence = "alta";
            }
            return map;
        }

        static List<Dictionary<string, string>> Required(string memory, string name)
        {
            var path = Path.Combine(memory, name);
            if (!File.Exists(path)) throw new FileNotFoundException("Falta " + name + " en docs/MemoryMap.");
            return Csv.Read(path);
        }

        /// <summary>Alcance de una entrada. Lo ya reconstruido siempre cuenta; las helper cuentan salvo que sean de terceros.</summary>
        public static string Scope(Info i, bool reconstructed, bool counted)
        {
            if (reconstructed) return Rebuild;
            if (i != null && i.Verdict == "rechazada") return NotFunction;
            if (i != null && i.Group == "crt") return Crt;
            if (i != null && i.ThirdParty) return ThirdParty;
            // counted=0: thunks y fragmentos EH; filtros y manejadores SEH identificados en la revision.
            if (!counted || i != null && (i.Group == "generado" || i.Verdict == "confirmada" && i.Reason.Contains(" SEH: "))) return Generated;
            return Rebuild;
        }
    }
}
