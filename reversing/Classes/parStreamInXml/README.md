# rage::parStreamInXml

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

20 funciones propias reconstruidas en `source/rage/base/src/parser/parStreamInXml.{h,cpp}`. Ninguna del padre que registrar de nuevo. Atribución en el EXE: vtable `0x00EB9EAC` (RTTI `.?AVparStreamInXml@rage@@`, locator `0x00F028D8`, 10 ranuras; bases `parStreamIn` y `parStream`). `0x005B5730` escribe esa vtable. Las no virtuales usan la pila de devolución (`+0x48`/`+0x448`) y se llaman desde funciones de la clase; varias también desde `0x00450680..0x00450F43` (rango de la clase derivada `CHtmlParser`). Nombres descriptivos y campos por desplazamiento: no hay símbolos.

**Subconjunto**: quedan sin reconstruir `0x005B7220` (ranura 2), `0x005B6B20` (lectura de etiqueta), `0x005B6990` (lectura de datos) y sus lectores por tipo.

```powershell
pwsh reversing/Classes/parStreamInXml/run.ps1
```

4000 semillas por función sin diferencias y 20/20 mutaciones detectadas, sobre memoria sintética. Compara traza (con el estado de `self` en cada llamada externa), 64 KB, bytes desapilados y EAX/AL donde hay retorno. No compara ECX/EDX/flags ni el contenido de los buffers locales desechados. Son sustitutos `fiStream::Read` (`0x005B5080`), `0x005B6B20`, `0x005B6990` y las ranuras 8/9 de la vtable en `Slot6`. Las entradas siempre terminan: los bucles del original sin salida en fin de archivo no se ejercitan. **Sin probar en el juego.**

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch7.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | Nombre | ABI | Hook |
| --- | --- | --- | --- |
| `0x005B57B0` | `PushBackWord` (ranura 1) | thiscall, u32, `ret 4` | apto |
| `0x005B6EF0` | `ReadBeginElement` (ranura 3) | thiscall, nodo, `ret 4`, AL | apto |
| `0x005B6F30` | `ReadEndElement` (ranura 4) | thiscall, nodo, `ret 4`, EAX=0 | apto |
| `0x005B7000` | `ReadData` (ranura 5) | thiscall, datos, tamaño, tipo, `ret 0xC`, EAX | **bloqueado**: `0x005B6990` (EAX, ECX) |
| `0x005B6FE0` | `Slot6` | thiscall, sin argumentos | apto |
| `0x005B7070` | `SkipElement` (ranura 7) | thiscall, sin argumentos | apto |
| `0x005B57A0` | `Get_field_44F` (ranura 8) | thiscall, AL | apto; sustituye a su registro de fixture |
| `0x005B6F90` | `Slot9` | thiscall, buffer de nombre, `ret 4` | apto |
| `0x005B5730` | `Construct` | EAX=this, ECX=flujo | **bloqueado**: registro |
| `0x00450620` | `GetChar` | EAX=this | **bloqueado**: registro |
| `0x004505D0` | `PushBack` | EAX=longitud, EDI=texto, ESI=this | **bloqueado**: registro |
| `0x005B5A70` | `Match` | EAX=texto, ECX=this, consumir, `ret 4`, AL | **bloqueado**: registro |
| `0x005B5B20` | `Expect` | EAX=formato, ECX=this, buffer, `ret 4`, AL | **bloqueado**: registro |
| `0x005B5B80` | `ReadName` | ESI=this, buffer, `ret 4` | **bloqueado**: registro |
| `0x005B5C50` | `SkipUntil` | EAX=texto, ESI=this | **bloqueado**: registro |
| `0x005B5CE0` | `SkipWhitespace` | ESI=this | **bloqueado**: registro |
| `0x005B5D70` | `ReadText` | EAX=tamaño, ECX=this, buffer, `ret 4` | **bloqueado**: registro |
| `0x005B57E0` | `ReadDecodedChar` | EAX=this | **bloqueado**: registro |
| `0x005B5910` | `PushBackDecoded` | EAX=this, EDX=código | **bloqueado**: registro |
| `0x005B71C0` | `SkipProlog` | ESI=this | **bloqueado**: registro |

La ranura 0 (`0x005B5630`, del padre `rage::parStream`) ya está integrada con `parStreamOutXml`; no se duplica.

Dependencias (`parStreamInXmlDependencies`): vtable `0x00EB9EAC`; `0x005B5080` (thiscall, buffer, tamaño, `ret 8`); `0x005B6B20` (stdcall this, nodo; AL); `readData005B6990` no es enlazable sin adaptador de registros y puede quedar nula en los hooks aptos.
