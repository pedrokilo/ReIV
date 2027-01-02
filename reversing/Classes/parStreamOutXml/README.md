# rage::parStreamOutXml

> Con los puentes de registros (`docs/Hooks.md`, «Puentes») todas las funciones de esta clase son instalables; las marcas «bloqueado» de abajo describen el estado anterior.

22 funciones reconstruidas en `source/rage/base/src/parser/parStreamOutXml.{h,cpp}` (21 propias y 1 del padre `rage::parStream`). Atribución en el EXE: vtable `0x00EB9ED8` (RTTI `.?AVparStreamOutXml@rage@@`, locator `0x00F02888`, 7 ranuras; bases `parStreamOut` y `parStream`). `0x005ACDD0` escribe esa vtable (constructor en línea; su dirección se registra en `0x005ACF7F`). Las demás no virtuales solo se llaman desde funciones de esta clase. `rage::parStreamOut` no tiene vtable ni cuerpos propios identificados. Nombres descriptivos y campos por desplazamiento: no hay símbolos.

```powershell
pwsh reversing/Classes/parStreamOutXml/run.ps1
```

4000 semillas por función sin diferencias y 22/22 mutaciones detectadas, sobre memoria sintética. Compara traza (con `+0x00..+0x2F` en cada llamada externa), 64 KB, bytes desapilados y EAX en las dos que devuelven puntero (las demás son `void`). No compara ECX/EDX/flags. Son sustitutos: escritura y formato del flujo, `0x005B8C50`, `0x005B95E0`, asignador, TLS, ajustes y alfabeto base64; `0x005B5660` (escritura de un byte de `fiStream`) se ejecuta con sus bytes originales. El banco no cubre el fallo de reserva en `Create` (el original escribe en la dirección nula). **Sin probar en el juego.**

## Integración

Integrada en `ReIV.asi` (`source/hooks/Replacement*Batch6.*`) y en el catálogo, con todos los hooks en `off`; los bloqueados no se instalan. Comprobada a través de los hooks (`reversing/Hooks/run.ps1`); **sin probar en el juego**.

| VA | Nombre | ABI | Hook |
| --- | --- | --- | --- |
| `0x005B5630` | `ParentScalarDeletingDestructor` (**padre**, ranura 0) | thiscall, flags, `ret 4`, devuelve `this` | apto; compartida con la vtable `0x00EB9EA4` de `parStream`; registrada una vez como `rage::parStream`, en lugar de su registro restringido (los de otras tres clases siguen como sondas, sin reconstrucción) |
| `0x005ACDD0` | `Create` | cdecl, flujo, devuelve objeto | apto |
| `0x005B7E60` | `WriteHeader` (ranura 1) | thiscall, 1 arg sin usar, `ret 4` | **bloqueado**: salto corto en el prólogo |
| `0x005B7E80` | `WriteComment` (ranura 2) | thiscall, texto, `ret 4` | apto |
| `0x005B82B0` | `WriteData` (ranura 5) | thiscall, datos, tamaño, sin usar, codificación, `ret 0x10` | apto |
| `0x005B81E0` | `EndElement` (ranura 6) | thiscall, nodo, `ret 4` | apto |
| `0x005B81D0` | `Slot3` | thiscall, nodo, `ret 4` | **bloqueado**: pasa por `BeginElement` |
| `0x005B8290` | `Slot4` | thiscall, nodo, `ret 4` | **bloqueado**: pasa por `BeginElement` |
| `0x005B7EE0` | `BeginElement` | stdcall (this, nodo, cerrado), `ret 0xC` | **bloqueado**: `0x005B8C50` (EAX, ESI) y `0x005B95E0` (EAX) |
| `0x005B74F0` | `EscapeChar` | AL=carácter, EDX=this, comillas, `ret 4` | **bloqueado**: registro |
| `0x005B75F0` | `WriteString` | EAX=longitud; this, texto, comillas; `ret 0xC` | **bloqueado**: registro |
| `0x005B7640` | `WriteWideString` | EAX=longitud, ESI=this, texto, `ret 4` | **bloqueado**: registro |
| `0x005B7760` `0x005B7840` `0x005B7930` `0x005B7A30` | `WriteFloats`, `WriteVector2s/3s/4s` | EAX=flujo; sangría, datos, cuenta; cdecl | **bloqueado**: registro |
| `0x005B87C0` `0x005B88A0` `0x005B8980` | `WriteInts`, `WriteChars`, `WriteShorts` | igual que las anteriores | **bloqueado**: registro |
| `0x005B7B40` | `WriteBase64` | ESI=this, datos, tamaño, `ret 8` | **bloqueado**: registro |
| `0x005B7D40` | `FlushBase64` | ESI=this | **bloqueado**: registro |
| `0x005B7EA0` | `Indent` | EAX=cuenta, ESI=flujo | **bloqueado**: registro |

Dependencias (`parStreamOutXmlDependencies`): `threadSlots` (`abi::CurrentThreadSlots`); vtables `0x00EB9ED8` y `0x00EB9EA4`; puntero global `0x019AB8DC`; alfabeto `0x00FE7738`; `0x005B5180` (thiscall, 2 args) y `0x005B5360` (cdecl variádica). `formatValue005B8C50` y `encodingFromName005B95E0` solo las usa `BeginElement` y no tienen enlace posible sin adaptador de registros; para `WriteData` y `EndElement` pueden quedar nulas.
