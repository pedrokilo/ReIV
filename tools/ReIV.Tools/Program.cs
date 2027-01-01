using System;
using System.IO;
using System.Linq;

namespace ReIV.Tools
{
    /// <summary>
    /// Herramientas de ReIV en C#:
    ///   progress    genera docs/ReversedClasses.md (completamente revertidas, parcialmente revertidas, sin revertir, desconocido)
    ///   provenance  clasifica funciones y dependencias por procedencia (docs/MemoryMap/FunctionClassification.md y DependencyProvenance.md)
    ///   audit       audita source/: pares .h/.cpp y ensamblador en linea (docs/SourceAudit.md)
    ///   split       mueve los cuerpos de funciones libres de un header a su .cpp
    ///   stamp       vincula la evidencia de las sondas con los hashes de su .h y .cpp (tras repetir las pruebas)
    ///   sdknet      inventaria IV-SDK.Net y clasifica sus direcciones fuera del mapa (argumento opcional: ruta del EXE)
    ///   gaps        mide los huecos del catalogo y propone entradas de funcion nuevas (argumento opcional: ruta del EXE)
    ///   drawrect    banco aislado de CDrawRectDC contra el EXE canonico y registro en el catalogo
    ///   drawsprite  banco aislado de CDrawSpriteDC contra el EXE canonico y registro en el catalogo
    ///   inventory   inventario estatico de CPed/CPlayerPed (argumentos: ruta de capstone.dll x64 [EXE] [carpeta de salida])
    ///   catalog     valida las candidatas del catalogo, clases y nombres (catalog_validation.csv)
    ///   review      revisa las candidatas «probable» (catalog_review.csv)
    ///   layouts     contrasta los layouts de los SDK con el EXE (Layouts.md)
    ///   fields      campos de la jerarquia de CPed (fields_cped.csv)
    ///   analysis    puntua clases candidatas a reconstruir (ClassAnalysis.md)
    ///   seeds       atribuye clases a partir de lo reconstruido (SeedAnalysis.md; sin carpeta de salida)
    ///               (estos seis: &lt;capstone.dll x64&gt; [GTAIV.exe] [carpeta de salida])
    ///   all         ejecuta provenance y progress (por defecto)
    /// </summary>
    public static class Program
    {
        /// <summary>Analisis estaticos que necesitan capstone: &lt;capstone.dll x64&gt; [GTAIV.exe] [carpeta de salida].</summary>
        static int Analyze(string root, string command, string[] args)
        {
            if (args.Length < 2)
            {
                Console.Error.WriteLine("Uso: ReIV.Tools " + command + " <capstone.dll x64> [GTAIV.exe] [salida]");
                return 2;
            }
            var capstone = Path.GetFullPath(args[1]);
            var exe = Path.GetFullPath(args.Length > 2 ? args[2] : Path.Combine(root, "..", "Grand Theft Auto IV - copia", "GTAIV.exe"));
            var output = args.Length > 3 ? Path.GetFullPath(args[3]) : Path.Combine(root, "docs", "MemoryMap");
            Directory.CreateDirectory(output);
            switch (command)
            {
                case "catalog": return CatalogValidation.Run(root, exe, capstone, output);
                case "review": return CatalogReview.Run(root, exe, capstone, output);
                case "layouts": return ClassLayouts.Run(root, exe, capstone, output);
                case "fields": return ClassFields.Main(new[] { root, exe, capstone, output }.Concat(args.Skip(4)).ToArray());
                // Lee y escribe siempre en docs/MemoryMap.
                case "seeds": return SeedAnalysis.Main(new[] { root, exe, capstone });
                default: return ClassAnalysis.Main(new[] { root, exe, capstone, output });
            }
        }

        public static int Main(string[] args)
        {
            try
            {
                var root = Repo.FindRoot(Directory.GetCurrentDirectory());
                var command = args.Length > 0 ? args[0].ToLowerInvariant() : "all";
                switch (command)
                {
                    case "provenance": ProvenanceReport.Write(root); break;
                    case "progress": ProgressReport.Write(root); break;
                    case "audit": AuditReport.Write(root); break;
                    case "split": return SplitHeader.Run(args);
                    case "stamp": return StampEvidence.Run(root);
                    case "sdknet":
                        SdkNetReport.Write(root, args.Length > 1 ? args[1] : Path.Combine(root, "..", "Grand Theft Auto IV - copia", "GTAIV.exe"));
                        break;
                    case "gaps":
                        CatalogGapReport.Write(root, args.Length > 1 ? args[1] : Path.Combine(root, "..", "Grand Theft Auto IV - copia", "GTAIV.exe"));
                        break;
                    case "inventory":
                        if (args.Length < 2)
                        {
                            Console.Error.WriteLine("Uso: ReIV.Tools inventory <capstone.dll x64> [GTAIV.exe] [salida]");
                            return 2;
                        }
                        return ClassInventory.Run(root, args.Length > 2 ? args[2] : Path.Combine(root, "..", "Grand Theft Auto IV - copia", "GTAIV.exe"),
                            Path.GetFullPath(args[1]), args.Length > 3 ? args[3] : Path.Combine(root, "docs", "MemoryMap"));
                    case "classes":
                        if (args.Length < 2)
                        {
                            Console.Error.WriteLine("Uso: ReIV.Tools classes <capstone.dll x64> [GTAIV.exe]");
                            return 2;
                        }
                        ProvenanceClasses.Run(root, args.Length > 2 ? args[2] : Path.Combine(root, "..", "Grand Theft Auto IV - copia", "GTAIV.exe"),
                            Path.GetFullPath(args[1]), Path.Combine(root, "docs", "MemoryMap"));
                        break;
                    case "catalog":
                    case "review":
                    case "layouts":
                    case "fields":
                    case "analysis":
                    case "seeds":
                        return Analyze(root, command, args);
                    case "drawrect":
                        return DrawListBank.Write(root, args.Length > 1 ? args[1] : Path.Combine(root, "..", "Grand Theft Auto IV - copia", "GTAIV.exe"), DrawRectBank.Spec);
                    case "drawsprite":
                        return DrawListBank.Write(root, args.Length > 1 ? args[1] : Path.Combine(root, "..", "Grand Theft Auto IV - copia", "GTAIV.exe"), DrawSpriteBank.Spec);
                    case "all":
                        ProvenanceReport.Write(root);
                        ProgressReport.Write(root);
                        break;
                    default:
                        Console.Error.WriteLine("Uso: ReIV.Tools [all|progress|provenance|audit|sdknet|gaps|split|stamp|inventory|classes|catalog|review|layouts|fields|analysis|seeds|drawrect|drawsprite]");
                        return 2;
                }
                return 0;
            }
            catch (Exception ex)
            {
                Console.Error.WriteLine("ERROR: " + ex.Message);
                return 1;
            }
        }
    }
}
