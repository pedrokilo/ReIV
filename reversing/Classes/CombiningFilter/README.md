# rage::crmtComposerOptimized::CombiningFilter

Atribución comprobada en el EXE: el COL de la vtable `0x00EB6F88` da `.?AVCombiningFilter@crmtComposerOptimized@rage@@`; solo `0x00512990` escribe esa vtable.

## Qué registrar

Código: `source/rage/suite/src/crmotiontree/crmtComposerOptimized/CombiningFilter.h/.cpp` (espacio `reiv::rage::crmtComposerOptimizedTypes`, dependencias `CombiningFilterDependencies`). Integrado en el vcxproj y en el registro.

| VA | Nombre | ABI | Hook |
| --- | --- | --- | --- |
| `0x00512990` | `Construct` | this en ECX, sin argumentos | apto |
| `0x005129D0` | `ScalarDeletingDestructor` | this en ECX, `ret 4` | apto; **cuerpo compartido** con `rage::crFrameFilters<8,0>` (vtable `0x00EB6F70`): registrar una sola vez |
| `0x00512A00` | `Slot3` | this en ECX, `ret 0xC`, `bool` en AL | apto sin `shadow`; solo se compara AL |
| `0x00512A90` | `Slot4` | this en ECX, sin argumentos | apto |
| `0x005133B0` | `CrFrameFilters80Slot4` | this en ECX, sin argumentos | apto; **función del padre** `rage::crFrameFilters<8,0>` (slot 4 de su vtable), requerida por `Slot4` |

Valores de las dependencias: vtables `0x00EB6F70`, `0x00EB6F88`, `0x00D52950`; `construct005133F0` = `0x005133F0` (externo sin reconstruir, this en ECX); `threadSlots` como en las demás clases.

No incluidas: slots 1 y 2 (`0x0050B6E0`, `0x0050B6F0`, comunes a la base `rage::crFrameFilter`). El iterador `0x00401020` queda como bucle dentro de `Construct`.

## Relajación de `0x00512A00` (retorno `bool`)

La original devuelve en los 24 bits altos de EAX lo que deja el último hijo. Los hijos reales comprobados (`0x0059BC80`, `0x00513360`, `0x0050ECF0`) solo escriben AL, así que esos bits salen del EAX de entrada de la llamada (dirección del hijo o primer argumento), que C++ no controla. Con hijos así: AL igual en 4000/4000, bits altos distintos en 1219.

El usuario aprobó comparar solo AL en funciones que devuelven `bool`. La relajación vale únicamente para ese retorno: traza de llamadas y memoria se siguen comparando enteras, y los otros cuatro cuerpos comparan EAX completo. El hook no admite `shadow`: llama a los hijos y repetiría sus efectos.

## Banco

```powershell
pwsh reversing/Classes/CombiningFilter/run.ps1
```

Cinco cuerpos originales contra C++, 4000 semillas cada uno: EAX (solo AL en `Slot3`), traza y 64 KB de memoria; `Slot3` con hijos que definen todo EAX y con hijos que solo escriben AL. 5/5 mutaciones detectadas. No se comparan ECX/EDX (volátiles). Objetos sintéticos; **sin probar en el juego**. A través de los hooks (todos en `off` por defecto): [reversing/Hooks](../../Hooks/README.md).
