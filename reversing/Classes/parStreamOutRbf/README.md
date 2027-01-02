# rage::parStreamOutRbf

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

11 funciones reconstruidas en `source/rage/base/src/parser/parStreamOutRbf.{h,cpp}`. Atribución en el EXE: vtable `0x00EBA3D8` (RTTI `.?AVparStreamOutRbf@rage@@`, 7 ranuras; bases `parStreamOut` y `parStream`). `0x005ADDB0` escribe esa vtable (constructor en línea). `0x005CF270`, `0x005CF2F0` y `0x005CF4D0` solo se llaman (llamadas relativas directas en `.text`) desde funciones de esta clase. La ranura 0 es propia; el destructor del padre (`0x005B5630`) ya está registrado con `parStreamOutXml`. Nombres descriptivos y campos por desplazamiento: no hay símbolos.

```powershell
pwsh reversing/Classes/parStreamOutRbf/run.ps1
```

4000 semillas por función sin diferencias y 11/11 mutaciones detectadas, sobre memoria sintética. Compara traza (datos escritos por contenido, hasta 64 bytes; `+0x00..+0x27` en cada llamada externa), 64 KB, bytes desapilados y EAX en las dos que devuelven puntero (las demás son `void`). No compara ECX/EDX/flags ni registros preservados. Los locales que el original pasa por puntero se comparan por contenido; los huecos de argumento que el original reutiliza como temporales no se reproducen. **Sin probar en el juego.**

Sustitutos: escritura y vaciado del flujo (`0x005B5180`, `0x005B52F0`), movimiento del dispositivo (ranura 9), mapa de nombres (`0x005CF940`, `0x005CF9C0`, `0x0051F8B0`), `0x005B35B0`, `0x005B95E0`, `0x005A8CB0`, virtuales, asignador y TLS. `0x00588280` y `0x005882C0` se ejecutan con sus bytes originales en el lado original; en C++ quedan integradas como una escritura de `size & ~3` (no hay que registrarlas).

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch7.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | Nombre | ABI del original | Hook |
| --- | --- | --- | --- |
| `0x005ADDB0` | `Create` | cdecl, flujo, devuelve objeto o nulo | apto |
| `0x005CF1A0` | `ScalarDeletingDestructor` (ranura 0) | thiscall, flags, `ret 4`, devuelve `this` | apto |
| `0x005CF1E0` | `WriteHeader` (ranura 1) | thiscall, un argumento ignorado, `ret 4` | apto |
| `0x005CF200` | `WriteComment` (ranura 2) | thiscall, texto, `ret 4` | apto |
| `0x005CF270` | `FlushData` | stdcall, `this`, `ret 4` | apto |
| `0x005CF2F0` | `WriteEncoded` | EAX=tamaño, EDX=datos, ESI=codificación, pila `this`, `ret 4` | **bloqueado**: registro |
| `0x005CF3A0` | `WriteData` (ranura 5) | thiscall, datos, tamaño, byte completo, codificación, `ret 0x10` | apto |
| `0x005CF4D0` | `WriteTag` | ESI=`this`, pila tipo y nombre, `ret 8` | **bloqueado**: registro |
| `0x005CF5B0` | `BeginElement` (ranura 3) | thiscall, nodo, `ret 4` | **bloqueado**: externos con argumentos en registro |
| `0x005CF780` | `EndElement` (ranura 6) | thiscall, un argumento ignorado, `ret 4` | apto |
| `0x005CF7B0` | `LeafElement` (ranura 4) | thiscall, nodo, `ret 4` | **bloqueado**: externos con argumentos en registro |

Dependencias que necesitan adaptador por registro: `0x005CF940` (EDI=mapa, pila `&nombre`, `ret 4`), `0x005CF9C0` (EAX=mapa, pila `&nombre`, `ret 4`), `0x005B95E0` (EAX=nombre). `0x0051F8B0` es stdcall; `0x005A8CB0`, cdecl; `0x005B52F0` y `0x005B35B0`, thiscall.

Las funciones C++ se llaman entre sí directamente (`FlushData`, `WriteTag`, `WriteEncoded`), sin pasar por las direcciones originales.
