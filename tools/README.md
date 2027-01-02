# Herramientas de ReIV (C#)

Toda herramienta nueva del proyecto, además del código del juego en C++, se escribe **únicamente en C#**. Los scripts de Python y PowerShell que ya existían se conservan hasta portarlos.

## ReIV.Tools

Proyecto `tools/ReIV.Tools/ReIV.Tools.csproj` (.NET Framework 4.5, sin dependencias). Se compila con el MSBuild de Visual Studio:

```powershell
& "$(& "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products '*' -property installationPath)\MSBuild\Current\Bin\MSBuild.exe" tools/ReIV.Tools/ReIV.Tools.csproj /p:Configuration=Release /v:minimal
bin\tools\ReIV.Tools.exe          # all
bin\tools\ReIV.Tools.exe provenance
bin\tools\ReIV.Tools.exe progress
bin\tools\ReIV.Tools.exe audit
bin\tools\ReIV.Tools.exe sdknet     # opcional: ruta del EXE canónico
bin\tools\ReIV.Tools.exe gaps       # opcional: ruta del EXE canónico
bin\tools\ReIV.Tools.exe drawrect   # banco aislado de CDrawRectDC; después, generate.py y all
bin\tools\ReIV.Tools.exe drawsprite # banco aislado de CDrawSpriteDC; después, generate.py y all
bin\tools\ReIV.Tools.exe split <header>
bin\tools\ReIV.Tools.exe stamp      # sólo tras repetir las pruebas de las sondas
bin\tools\ReIV.Tools.exe inventory <capstone.dll x64> [GTAIV.exe] [salida]
bin\tools\ReIV.Tools.exe classes <capstone.dll x64> [GTAIV.exe]
bin\tools\ReIV.Tools.exe catalog|review|layouts|fields|analysis <capstone.dll x64> [GTAIV.exe] [salida]
bin\tools\ReIV.Tools.exe seeds <capstone.dll x64> [GTAIV.exe]   # después de analysis; después, all
```

| Comando | Genera |
| --- | --- |
| `provenance` | [FunctionClassification.md](../docs/MemoryMap/FunctionClassification.md) y `function_classification.csv`: **clasificación de funciones binarias** (*Binary Function Classification*) de cada entrada de código del EXE por procedencia y estado de reversión. [DependencyProvenance.md](../docs/MemoryMap/DependencyProvenance.md) y `dependency_provenance.csv`: **análisis de procedencia de dependencias** (*Dependency Provenance Analysis*) de los cuerpos de CPlayerPed. |
| `progress` | [ReversedClasses.md](../docs/ReversedClasses.md), con la estructura de ReSA y este orden: completamente revertidas, parcialmente revertidas, sin revertir, desconocido. |
| `audit` | [SourceAudit.md](../docs/SourceAudit.md) y `source_audit.csv`: audita `source/` — pares `.h`/`.cpp` por carpeta (como en ReSA) y uso de ensamblador en línea. |
| `sdknet` | [SdkNetInventory.md](../docs/MemoryMap/SdkNetInventory.md), `sdknet_classes.csv`, `sdknet_offsets.csv` y `sdknet_unmapped_addresses.csv`. Las entradas candidatas pasan a `code_addresses.csv` al regenerar con `contrib/build-memory-map.py`. |
| `gaps` | [CatalogGaps.md](../docs/MemoryMap/CatalogGaps.md), `discovered_functions.csv` y `text_gaps.csv`: mide la cobertura de `.text` y propone entradas de función **sin validar** por análisis estático (sólo lee el EXE). `contrib/build-memory-map.py` las incorpora al mapa con estado `static_entry_candidate`; `gaps` las excluye de su base, así que repetirlo da el mismo resultado. Después: regenerar el mapa y ejecutar `all`. |
| `split` | Mueve los cuerpos de funciones libres de un header a su `.cpp`. |
| `stamp` | Vincula la evidencia de las sondas con los hashes actuales de su `.h` y `.cpp`; no ejecuta pruebas. |
| `inventory` | Inventario estático de CPed/CPlayerPed (por defecto en `docs/MemoryMap`). |
| `classes` | Separa CRT, código generado y helpers entre las entradas sin procedencia (`ProvenanceClasses.md`). Argumento: ruta de capstone.dll x64. |
| `catalog` | [CatalogValidation.md](../docs/MemoryMap/CatalogValidation.md) y `catalog_validation.csv`: valida las candidatas y propone clases y nombres. |
| `review` | `catalog_review.csv`: revisa las candidatas «probable» de `catalog` (ejecutarlo después). |
| `layouts` | [Layouts.md](../docs/MemoryMap/Layouts.md) y `layouts.csv`. |
| `fields` | [Fields_CPed.md](../docs/MemoryMap/Fields_CPed.md) y `fields_cped.csv`. Escribe además `raw_accesses.csv` y `raw_types.csv` (intermedios): usar una carpeta de salida si no se quieren en `docs`. |
| `analysis` | [ClassAnalysis.md](../docs/MemoryMap/ClassAnalysis.md), `class_analysis.csv` y `class_targets.csv`. |
| `seeds` | [SeedAnalysis.md](../docs/MemoryMap/SeedAnalysis.md) y `seed_analysis.csv`: parte de las funciones reconstruidas de `hooks.csv` y atribuye clases; además combina señales independientes (vecindad de direcciones, llamadores, llamados, datos y cadenas compartidos, campos de `this`) calibradas con clases ocultas (`SeedSignals.cs`). Los llamadores de clases hermanas (`H`, se propone su base común) solo añaden altas junto a otra señal, y las señales también revisan las candidatas de `class_analysis.csv`. Solo la confianza alta pasa al progreso. Solo estático; siempre escribe en `docs/MemoryMap`. |
| `drawrect`, `drawsprite` | Bancos aislados de [CDrawRectDC](../reversing/CDrawRectDC/README.md) y [CDrawSpriteDC](../reversing/CDrawSpriteDC/README.md). |

`provenance` une por dirección `catalog_validation.csv`, `catalog_review.csv`, `ProvenanceClasses.csv`, `thirdparty_ranges.csv` y, solo con `confianza` alta, `seed_analysis.csv` (columnas `verdict`, `owner_candidate`, `name_candidate` y `scope`); `progress` cuenta con `scope` cuántas funciones hay que reconstruir, sin CRT, código generado, terceros ni entradas rechazadas. `thirdparty_ranges.csv` no lo regenera ninguna herramienta.

Ejecutar siempre después de `python reversing/HookRegistry/generate.py`, que produce `docs/hooks.csv`. Una clase solo cuenta como completamente revertida si figura en `reversing/HookRegistry/exhaustive-classes.txt` (inventario exhaustivo acreditado) y todo lo conocido está reconstruido.
