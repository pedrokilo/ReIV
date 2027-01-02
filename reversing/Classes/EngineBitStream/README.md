# Base del motor, parte 5: flujo de bits

4 funciones de [EngineBase.md](../../../docs/MemoryMap/EngineBase.md), en `source/rage/base/src/data/datBitStream.h/.cpp`. El nombre es descriptivo; probablemente la clase es `rage::datBitBuffer`, sin confirmar. No tienen otras dependencias.

```powershell
pwsh reversing/Classes/EngineBitStream/run.ps1
```

1 281 920 casos sin diferencias y 20/20 mutaciones detectadas, sobre memoria sintética. Anchos 1–32 × desplazamientos 0–7, también al final de una página sin acceso, más 300 000 casos aleatorios por función (anchos negativos, 0 y mayores de 32, desplazamientos negativos, salida solapada con el objeto o los datos, suma del cursor que da la vuelta). Compara AL en las `bool`, la página de 4 KB completa y los fallos de acceso con su dirección. No compara ECX/EDX/flags. Los cuerpos no tienen entradas de reubicación. **Sin probar jugando:** en el arranque de 90 s con todo en `replace` no se llama a ninguna de las cuatro. Los hooks están abajo.

| VA | Función | Convención | Puente |
| --- | --- | --- | --- |
| `0x00441C30` | `datBitStream::Write` | thiscall(valor, bits), `ret 8`, bool en AL | no |
| `0x00441D00` | `datBitStream::Read` | thiscall(&salida, bits), `ret 8`, bool en AL | no |
| `0x005B8D50` | `datBitStream::CopyBitsIn` | cdecl(datos, valor, bits, desplazamiento), void | no |
| `0x005B8CE0` | `datBitStream::ExtractBits` | cdecl(datos, &salida, bits, desplazamiento), void | no |

Los originales no dejan intacto en todos sus caminos ningún registro fuera de EBX/ESI/EDI/EBP.

## Hooks

Grupo `datBitStream`, cuatro sitios sin puente, `off` por defecto y sin `shadow` (`source/hooks/ReplacementDetoursBatch10.cpp`). `reversing/Hooks/hooked-enginebitstream.cpp` repite este banco llamando a través de cada hook. Los detours no usan globales ni guardan estado y el cuerpo no tiene direcciones absolutas (ASLR).

Comprobado con un recorrido estático desde cada `call` directo (sigue saltos, se para en `call`/`ret`): ningún llamador lee de `EAX` (en las `void`), `ECX` ni `EDX` un valor dejado por la original (solo hay `push ecx` como reserva de pila), y ninguno de los 204 `call` a `0x005B8D50` relee sus huecos de argumentos 1 y 4. Los dos `ret 8` dejan sus huecos fuera de la pila al volver.

La relación con `rage::datBitBuffer` ([datBitBuffer.h](../../../source/rage/base/src/data/datBitBuffer.h)) sigue sin demostrar: ese tipo tiene RTTI pero ninguna vtable ni localizador que lo una a estas funciones. No se fusionan.

Diferencia no comparada: `0x005B8D50` sobrescribe sus propios argumentos en la pila (el primero con `desplazamiento & 7`, el cuarto con un byte del valor) y `0x00441D00` usa el de `bits` como temporal. La copia en C++ no lo reproduce. Ver el barrido de arriba.
