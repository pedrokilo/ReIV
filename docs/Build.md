# Compilar ReIV.asi

Hay dos vías, ambas x86 y Release con MSVC. Ejecutar desde la raíz del repositorio.

## MSBuild

```powershell
.\contrib\build-reiv.ps1
```

Escribe `bin\ReIV.asi`.

## CMake

Requiere CMake 4.2 o posterior para el generador de Visual Studio 2026 (probado con 4.4.4 y MSVC 14.51).

```powershell
cmake -S . -B build/cmake-out -G "Visual Studio 18 2026" -A Win32
cmake --build build/cmake-out --config Release
```

Escribe `build\cmake-out\bin\ReIV.asi` y `ReIV.pdb`. No toca `bin\` ni copia nada al juego.

## Sincronía con el vcxproj

`cmake/ReIV.vcxproj` sigue siendo la lista única. Al configurar, `cmake/ReIVFromVcxproj.cmake` lee de él:

- las fuentes y sus ajustes por archivo (`/O2` y `/arch:IA32`);
- las rutas de include y las bibliotecas.

Si el vcxproj cambia, la siguiente compilación reconfigura sola. Para añadir una fuente basta con añadirla al vcxproj. Un ajuste por archivo que el lector no conozca detiene la configuración con un error.

Los ajustes **globales** (optimización, runtime `/MT`, estándar C++17, `/bigobj`, opciones de enlace) no se leen: están copiados en `CMakeLists.txt` y hay que cambiarlos en los dos sitios.

## Comparación con MSBuild

Comparados el 31 de diciembre de 2026 con las mismas fuentes (35 unidades):

| | CMake | MSBuild |
| --- | --- | --- |
| Tamaño del `.asi` | 1.854.464 bytes | 1.854.464 bytes |
| `.text` | 357.354 bytes | 357.354 bytes, iguales salvo direcciones reubicadas |
| `.rdata` | 1.322.010 bytes | 1.322.018 bytes |
| Exports | ninguno | ninguno |

Los imports y las características del encabezado PE coinciden.

Diferencias conocidas: CMake define además `_MBCS`, `_WINDLL` y `CMAKE_INTDIR`, que `source/` no usa. Los dos binarios no son idénticos byte a byte. La versión compilada con CMake **no se ha probado en el juego**.
