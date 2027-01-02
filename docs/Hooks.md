# Sustituciones por función (hooks)

Cada función reconstruida se puede sustituir en el juego por separado, al estilo
del `RH_ScopedInstall` de ReSA. **Nada se activa por sí solo**: sin el archivo de
configuración, `ReIV.asi` no escribe un solo byte del juego por esta vía.

## Estados

| Estado | Qué hace |
|---|---|
| `off` (por defecto) | No se instala nada; se ejecuta la original. |
| `shadow` | Se ejecutan la nuestra y la original con las mismas entradas y se comparan. El juego usa lo de la original. |
| `replace` | Se ejecuta la nuestra. |

## Configuración

Crear `ReIV.hooks.ini` junto a `ReIV.asi`. Una línea por grupo (clase) o por
función; la línea individual manda sobre la de grupo, en cualquier orden.

```ini
; todo CPed sustituido, salvo una ranura en sombra y otra apagada
CPed=replace
CPed.GetField7C4=shadow
CPed.ProcessSlot65=off
rage.atStringHash=shadow
```

Grupos: `CPed`, `CPlayerPed`, `CDrawRectDC`, `CDrawSpriteDC`, `CBaseDC`, `rage` y, de la
[tanda 1](../reversing/Batch1/README.md), `ptxTimeLine`, `rageShaderMaterialGroup`,
`ExpressionFilter`, `crWeightSet`, `crmtMotionTree`, `crmtFrameBufferDynamic`,
`AgentComponentsManager`, `AssetManager`, `CMediaStreamReaderCallback`; y de
[reversing/Classes](../reversing/Classes), `CPostFX`, `crmtComposerOptimizedData`,
`crmtComposerData`, `CombiningFilter`, `crFrameFilters80` (padre `rage::crFrameFilters<8,0>`),
`crmtObserverFunctor`, `crmtObserver`, `crFrame`, `rmPtfxShader`, `grmShaderPreset`,
`ptxRulePropList`, `crCreatureComponentExtraDofs`, `crmtRequest`, `crmtRequestSource1`,
`crmtRequestFrame`, `crmtRequestExtrapolate`, `rageShaderMaterialTemplate`, `CHtmlNode`,
`crmtRequestAddSubtract`, `crmtRequestSource2`, `crmtRequestBlend`, `crmtRequestAnimation`, `SkyDome`, `rageShaderMaterialUserData`,
`CEventGroup`, `ptxDomain`, `ptxSpriteRulePropList`, `ptxModelRulePropList`, `CPedIntelligenceNY`,
`CPedIntelligence`, `fragTuneStruct`, `rageShaderMaterial`, `parStream`, `parStreamOutXml`, `CReplayWidget`,
`CReplayButton`, `ptxDomainVortex`, `ptxDomainSphere`, `crCreatureComponentBlendShapes`, `crCreatureComponent`, `phSleep`, `phRopeContact`, `parStreamOutRbf`, `parStreamInXml`, `pgBasicScheduler`, `grcIndexBufferD3D` y
`ProceduralTextureVerletWater`; y de la base del motor ([plan](MemoryMap/EngineBase.md)), `engineMemory`,
`datBase`, `CPool`, `ReferenceList`, `cString`, `atStringBuffer`, `atStringMap`, `atHashTable`,
`atStringArray`, `atNamedTable`, `datResourceMap`, `datResource`, `pgBase`, `datBitStream`, `fiStream` y
`atDelegate`; y `audWrapperSound`, `audVariableCurveSound`, `fragDrawable`, `CVehicleFactoryNY`,
`CAnimPlayer`, `audRandomizedSound`, `audMultitrackSound`, `sysTimeManager` y `grcVertexBufferD3D`.
Los nombres son los del registro ([hooks.csv](hooks.csv)). Las ranuras que
`CPlayerPed` hereda de `CPed` comparten dirección: hay un solo hook y se llama
`CPed.<nombre>`. El destructor que el enlazador fundió para `CDrawRectDC` y
`CDrawSpriteDC` es `CDrawRectDC.DeletingDestructor`; el `return false` común es
`CPed.ReturnFalseSlot9`.

La configuración se lee una vez, al arrancar. Para cambiarla hay que reiniciar el
juego; para quitarlo todo, borrar el archivo.

## Registro

`ReIV.hooks.log`, junto a la ASI:

- al arrancar, cada sitio instalado, o el motivo por el que se quedó en `off`, y
  las líneas de configuración que no se reconocieron;
- cada diez segundos (si cambió algo) y al salir, por cada sitio instalado:
  llamadas, comparaciones y diferencias;
- las primeras cinco diferencias de cada función, con el desplazamiento y los dos
  valores.

## Cobertura

607 direcciones registradas:

| | Sitios |
|---|---|
| Instalables en `replace` | 602 |
| De ellos, admiten `shadow` | 85 |
| No instalables | 5 |

**Shadow** solo se ofrece donde la original no llama a nada, así que se sabe todo
lo que escribe: las que solo leen se ejecutan dos veces sobre el estado real; las
que escriben, la nuestra trabaja sobre una copia (del objeto y, donde toca, del
global) y después se comparan. Ningún efecto se aplica dos veces. Las demás llaman
a otras funciones del juego: ejecutarlas dos veces duplicaría sus efectos, así que
pedir `shadow` las deja en `off` y lo anota.

**No instalables.** Cinco de CPlayerPed (`CPlayerPed.UpdateIsolated`, `AdjustValueIsolated`,
`SelectInputIsolated`, `ActInRangeIsolated`, `RequestActionIsolated`): sus cuerpos
usan variables propias como copia por valor de globales del juego. Enlazarlas
exige reescribirlas para que reciban punteros.

## Puentes

Todo sitio instalado entra por `ReIVBridge` (`source/hooks/Bridge.cpp`). Es, con
`RegCall` del mismo archivo, el único ensamblador de `source/`; el código de juego
sigue siendo C++ puro.

- **Registros que se conservan.** Muchas originales no tocan `ECX`, `EDX`, `EAX` o
  `XMM0-7` y el compilador del juego lo aprovechó: `CPlayerPed.ReturnZeroSlot48`
  (`0x007BDC00`, `xor eax,eax; ret`, cuerpo compartido) la llama `0x00B93090`
  contando con que `ECX` sobrevive; con el detour `__fastcall` directo el juego
  caía en `0x00B930A4`. El puente devuelve `ECX`, `XMM0-7`, `EBX`, `ESI`, `EDI` y
  `EBP` como llegaron; `EAX` y `EDX` solo los cambia si el tipo de retorno los usa.
  Vale para `replace` y `shadow`.
- **Convenciones por registro.** Los sitios cuya original recibe `this` o argumentos
  en `EAX`, `ESI`, `EDI`, `ECX`/`EDX`, o devuelve en `XMM0`, tienen un manejador que
  lee del estado de entrada y escribe solo las salidas de la original. Las llamadas
  de la reconstrucción a originales con esa convención pasan por `RegCall`
  (`ReplacementDeps*.cpp`). Cada convención está leída del ejecutable.
- Los cinco sitios con salto corto en el prólogo no admiten `shadow` (el
  trampolín no es válido); en `replace` no usan el trampolín.

## Cómo se valida

```powershell
pwsh reversing/Hooks/run.ps1
```

Sin lanzar el juego. Evidencia en `reversing/Hooks/evidence/hooks-validation.json`.

- `check-engine`: carga las secciones de `GTAIV.exe` en memoria propia e instala
  cada sitio sobre esa copia. Comprueba que `off` no toca nada, que `replace` y
  `shadow` solo escriben el salto, el trampolín, la restauración exacta y el
  rechazo de bytes distintos. En los 84 sitios con `shadow` ejecuta además los tres
  estados y mete un impostor en el trampolín: `replace` no debe cambiar y `shadow`
  debe verlo.
- `check-engine` comprueba además, en cada sitio con `shadow`, que los registros que
  conserva la original siguen intactos a través del hook, y que saltar sin puente
  al detour sí los estropea.
- `hooked-*`: los bancos diferenciales, con la reconstrucción llamada a través de su
  hook (salto, puente y enlaces a las direcciones del juego, resueltas hacia los
  stubs del banco). Varios bancos se repiten con un enlace cambiado a propósito y
  deben fallar; los que tienen convenciones por registro se repiten además con un
  externo por registro desviado y, donde hay manejadores, con `EAX`/`ECX` y
  `ESI`/`EDI` intercambiados a la entrada.

De los 602 instalables, 600 se ejecutan a través de su hook: 590 en los bancos
`hooked-*` y el resto en las pruebas de comportamiento de `check-engine`.
`CPlayerPed.Destroy` y `CPlayerPed.UpdateCounter` solo tienen la comprobación de
estructura: los bancos entran por `DestroyDeleting` y `UpdateSlot73`, que llaman a
las mismas reconstrucciones con los mismos enlaces.

## Prueba en el juego

Todos los grupos en `replace`, 90 s desde el arranque con el personaje parado: el
juego sigue respondiendo. Con la base del motor (P1 a P6) se instalan 547 y el arranque aguanta igual; 272 reciben alguna llamada. De P5 y P6 solo `fiStream.Read`, `Write`, `Flush` y `atDelegate.Bind`. En esta pasada no se jugó, y los sitios que no llegan a llamarse en ese
rato siguen sin ejercitar en el juego. Los cinco `*Isolated` no se instalan, y
`rage.atStringHash` queda en `off` porque la ASI ya lo sustituye por otra vía (sus
bytes de entrada no coinciden). Una segunda pasada con
`grcIndexBufferD3D.DeletingDestructor=off` cubre el manejador de `Destructor`.

La primera pasada con todos los hooks cerraba el juego por
`grcIndexBufferD3D`: la reconstrucción pasaba al juego `0x019AF3A8` y `0x00D49250`
sin reubicar (el ejecutable usa ASLR). Ahora llegan como dependencias traducidas
con `Map`. **Toda dirección del ejecutable que salga de `source/` debe pasar por
`Map`**; los bancos usan para ellas un valor distinto del literal.

Con `audWrapperSound`, `audVariableCurveSound`, `fragDrawable`, `CVehicleFactoryNY` y
`CAnimPlayer` (22 sitios, sin `shadow`) se instalan 569 en `replace` y reciben alguna llamada 289;
de los nuevos, 14: tres de `audWrapperSound`, dos de `fragDrawable`, los cinco de
`CVehicleFactoryNY` y cuatro de `CAnimPlayer`. La pasada en `shadow` instala 84 sitios, llama 44 y
no registra diferencias. Nada de esto se jugó.

Con `audRandomizedSound`, `audMultitrackSound`, `sysTimeManager` y `grcVertexBufferD3D` (32 sitios, sin
`shadow`) se instalan 601 en `replace` y reciben alguna llamada 300 en 90 s (las llamadas varían entre
arranques). `audMultitrackSound.Initialise` no tiene hook: está pendiente de aprobación. Un arranque
anterior, con ese hook y una pasada con `grcVertexBufferD3D.Constructor`, `DeletingDestructor`,
`ResourceConstructor` y `Restore` en `off`, dejó que la original llamara a los manejadores de registro
y ejercitó además `Destructor`, `Create` y `LockNoWait`. La pasada en `shadow` instala 84 sitios, llama
44 y no registra diferencias. Nada de esto se jugó.

### Partida jugada (2027-01-01)

Primera partida con todos los hooks en `replace` (`98dc58b5`), unos 15 minutos desde una partida
guardada: 547 sitios instalados, 292 llamados (unos 895 millones de llamadas) y el juego cerró
desde el menú sin error. El jugador no notó nada raro. Es una comprobación a ojo: no compara
resultados, no se confirmó punto por punto qué se probó y los 255 sitios sin llamadas siguen sin
ejercitar.

## Límites

- El puente conserva los registros que la original recibe; no imita restos que la
  original deje escritos en registros volátiles.
- Jugando solo hay una partida corta, revisada a ojo («Partida jugada»).
- `CombiningFilter.Slot3` (`0x00512A00`) devuelve `bool`: se compara solo `AL` y no
  admite `shadow`.
- `crmtObserverFunctor.Slot3` (`0x0050B8C0`) solo garantiza al functor sus tres
  argumentos `cdecl`; la original le deja además `ECX`, `EDX` y `EAX`, y no se han
  revisado todos los invocadores. Confirmarlo antes de activarlo.
- Se comparan los resultados que la original define. Registros que la original deja
  con restos (por ejemplo `EAX` en funciones sin valor de retorno) no se imitan.
- Las diferencias aceptadas de CPed (bytes que la original nunca calcula, locales
  comparados por contenido y los 3 bytes de registro de `8A7D70`) valen también en
  `replace`.
- En `shadow`, si otro hilo cambia el objeto entre las dos ejecuciones puede
  aparecer una diferencia que no es de la reconstrucción.
- El salto se escribe al arrancar sin suspender hilos; en las entradas alineadas a 8 bytes es una
  sola escritura atómica. Un hilo detenido a mitad del prólogo seguiría sin estar cubierto.
- Las reconstrucciones y los hooks se compilan optimizados. Sin optimizar, el
  compilador deja en la palabra de estado x87 banderas que la original no deja.
- Solo 1.0.7.0 con el SHA-256 canónico; además, cada sitio verifica sus bytes de
  entrada. Si otra modificación ya escribió ahí, ese sitio se queda en `off`.

## Añadir una función

En `source/hooks/`: el enlace de sus dependencias en `ReplacementDeps*.cpp` y su
sitio (bytes de entrada) y detour en `ReplacementDetours*.cpp`. Después, `run.ps1`;
`check-engine` falla si un sitio con `shadow` no tiene prueba de comportamiento.
