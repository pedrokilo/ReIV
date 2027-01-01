using System;
using System.IO;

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
    ///   all         ejecuta provenance y progress (por defecto)
    /// </summary>
    public static class Program
    {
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
                    case "drawrect":
                        return DrawListBank.Write(root, args.Length > 1 ? args[1] : Path.Combine(root, "..", "Grand Theft Auto IV - copia", "GTAIV.exe"), DrawRectBank.Spec);
                    case "drawsprite":
                        return DrawListBank.Write(root, args.Length > 1 ? args[1] : Path.Combine(root, "..", "Grand Theft Auto IV - copia", "GTAIV.exe"), DrawSpriteBank.Spec);
                    case "all":
                        ProvenanceReport.Write(root);
                        ProgressReport.Write(root);
                        break;
                    default:
                        Console.Error.WriteLine("Uso: ReIV.Tools [all|progress|provenance|audit|sdknet|gaps|split|stamp|inventory|classes|drawrect|drawsprite]");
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
