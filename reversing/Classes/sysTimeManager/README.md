# rage::sysTimeManager

Vtable `0x00EBA01C` (RTTI `.?AVsysTimeManager@rage@@`, ranuras `0x005C13C0`, `0x005C13F0`, `0x005C1430`); instancia estática en `0x019A5AB8`. 4 funciones en `source/rage/base/src/system/sysTimeManager.{h,cpp}` y `sysTimeManagerX87.cpp`. Nombres descriptivos; campos sin nombre.

```powershell
pwsh reversing/Classes/sysTimeManager/run.ps1
```

200000 semillas por función sin diferencias y 20/20 mutaciones detectadas, contra los cuerpos del EXE canónico copiados y reubicados (40 absolutas). Repetido a mano (sin mutaciones) compilando todo con `/Od`, con el mismo resultado. Compara `EAX` (solo en el destructor y la instancia estática), control/estado/etiquetas x87, `MXCSR`, traza de llamadas con la memoria en cada una, memoria sintética, bytes desapilados, `EBX`/`ESI`/`EDI` y dirección del fallo. Varía precisión y redondeo x87, redondeo/FTZ/DAZ de SSE, constantes, NaN/denormales/infinitos y el incremento del contador. No compara `ECX`/`EDX`/flags ni `EAX` de `Reset`/`Update` (sin retorno; en el original queda un residuo). Sustitutos: contador `0x005AFB70`, `0x005AFDC0` y el asignador TLS. Integrada en hooks (`sysTimeManager.*`, todos en `off`) y el banco se repite a través de ellos (`reversing/Hooks/hooked-timemanager.cpp`). El único llamador directo (`0x00D3AE00`) no depende de registros que cambien. **Sin probar jugando.**

## Integración

`sysTimeManagerX87.cpp` se compila con `/arch:IA32`; lleva `#pragma float_control(precise, off)` para que MSVC emita `FILD`/`FMUL` sin redondear antes el entero a doble.

| VA | Función | Convención original |
| --- | --- | --- |
| `0x005C12D0` | `ConstructStaticInstance` | cdecl sin argumentos; `EAX` = `0x019A5AB8`. Llamador: `0x00D3AE00`. En `seed_analysis.csv` con confianza baja; escribe la vtable |
| `0x005C13C0` | `ScalarDeletingDestructor` | thiscall(flags), `ret 4`; `EAX` = `this`; ranura 0 |
| `0x005C13F0` | `Reset` | thiscall sin argumentos; ranura 1 |
| `0x005C1430` | `Update` | thiscall(float), `ret 4`; ranura 2 |

Dependencias (`sysTimeManagerDependencies`): `threadSlots`, vtable `0x00EBA01C`, `0x005AFB70` (cdecl, `EDX:EAX`), `0x005AFDC0` (thiscall sin argumentos sobre `this+0x38`), flotantes `0x010C0300`, `0x00E86A68`, `0x00E93650`, `0x00E93B54`, `0x00E7DE90`, `0x00E776D8`, `0x018A85D8` y la instancia `0x019A5AB8`.
