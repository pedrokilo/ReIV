# Streams de fichero (EngineBase.md, P6)

5 funciones: las 4 de la parte P6 y la auxiliar `0x005AC2D0`, que no tenía dueña (un solo llamador). Código: `source/rage/base/src/file/fiStream.{h,cpp}` y `source/rage/base/src/atl/atDelegate.{h,cpp}`. Sin RTTI: nombres descriptivos.

**Etiquetas corregidas en `EngineBase.md`**: `0x005B5080` **lee** (llama a vtable `+0x14`) y `0x005B5180` **escribe** (`+0x20`). `0x005AF9F0` no abre un stream sobre un búfer: enlaza un delegado (función libre, u objeto + puntero a miembro de hasta 8 bytes).

```powershell
pwsh reversing/Classes/EngineStreams/run.ps1
```

100000 semillas por función sin diferencias y 12/12 mutaciones detectadas, sobre memoria sintética y con los cuerpos leídos del EXE (`…- copia`, SHA-256 verificado). Compara `EAX` completo (solo `AL` en `WriteAll`, retorno `bool`), la traza del dispositivo (con los campos del stream en cada llamada) y 8 KB; en los originales, además, bytes desapilados y `EBX`/`ESI`/`EDI`. Sustitutos: el dispositivo y `memcpy`/`memset` del CRT. Comprobado contra `.reloc`: los cuerpos no tienen direcciones absolutas. **Sin probar jugando.** En un arranque de 90 s en `replace` se llamaron `Read` (unos 2 millones de veces), `Write` (3), `Flush` (20) y `Bind` (unas 5000); `WriteAll`, ninguna. Los hooks están abajo.

No cubierto: `size` negativo en `Read`/`Write` (el original copia sin límite), copias solapadas entre el búfer del llamador y el del stream, y concurrencia (no hay bloqueos en el original).

## Integración

| VA | Nombre | Convención original | Sitios `call`/`jmp` |
| --- | --- | --- | ---: |
| `0x005AC2D0` | `fiStream::WriteAll` | **registro**: `EDI` = longitud; `[esp+4]` dispositivo, handle, búfer; `ret 0x0C`; `AL`; conserva `EBX`/`ESI`/`EDI` | 1 (`0x005B532B`) |
| `0x005AF9F0` | `atDelegate::Bind` | thiscall, 4 argumentos, `ret 0x10`, `EAX` = `this` | 98 |
| `0x005B5080` | `fiStream::Read` | thiscall (destino, tamaño), `ret 8`, `EAX` | 321 |
| `0x005B5180` | `fiStream::Write` | thiscall (origen, tamaño), `ret 8`, `EAX` | 172 |
| `0x005B52F0` | `fiStream::Flush` | thiscall, `ret`, `EAX` | 42 |

Grupos `fiStream` (cuatro sitios) y `atDelegate` (uno), `off` por defecto y sin `shadow` (`source/hooks/ReplacementDetoursBatch10.cpp`). `reversing/Hooks/hooked-enginestreams.cpp` repite el banco a través de cada hook.

- Puentes: `0x005AC2D0` (`EDI` + 3 argumentos; escribe solo `AL`) y `0x005AF9F0`, que sin objeto deja `ECX` = `this` y `EDX` = función como la original; el banco con hooks compara ambos en ese camino.
- `ECX`/`EDX` en los otros tres: llegan como entraron. Un recorrido estático desde cada `call` directo (sigue saltos, se para en `call`/`ret`) solo encontró `push ecx` y un `or cl, 0xff`, que no dependen del valor anterior.
- Sin globales ni direcciones absolutas; no hay bloqueos, como en la original: dos hilos sobre el mismo stream ya competían antes.
