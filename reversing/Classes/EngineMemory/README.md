# Base del motor, parte P1: memoria new/delete

8 funciones de [EngineBase.md](../../../docs/MemoryMap/EngineBase.md) en
`source/rage/base/src/system/engineMemory.{h,cpp}` y `source/rage/base/src/data/datBase.{h,cpp}`.
Banco: `pwsh reversing/Classes/EngineMemory/run.ps1`. Nada probado jugando.

## Integración

Grupos `engineMemory` y `datBase`.
Integrada: sitios en `source/hooks/Replacement*Batch9.cpp`, todos en `off`; el banco se repite a través de los hooks con `pwsh reversing/Hooks/run.ps1`. Sin `shadow`.

| VA | C++ | Convención del original |
| --- | --- | --- |
| `0x004011D0` | `engineMemory::New` | cdecl(size) |
| `0x005D4FE0` | `engineMemory::NewFromAllocator18` | cdecl(size) |
| `0x005B1C10` | `engineMemory::Delete` | cdecl(ptr) |
| `0x005ABB60`, `0x004018F0`, `0x00401910` | `engineMemory::FreeMember00/F4/04` | this en ECX |
| `0x0046D1A0` | `datBase::DeletingDestructor` | thiscall(flags), `ret 4`; sustituye a su registro de llamada restringida |
| `0x0050E980` | `engineMemory::Destructor0050E980` | this en ECX; EAX = 0 |

## No incluido

- `0x00401020` y `0x00401240`: son los iteradores de construcción/destrucción de vectores que emite
  el compilador (runtime de MSVC), excluidos como CRT.
- `sysMemSimpleAllocator` y `sysMemMultiAllocator`: fuera de la parte.
