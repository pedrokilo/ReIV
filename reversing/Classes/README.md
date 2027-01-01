# Clases integradas por separado

| Clase | Funciones | Sin hook (bloqueadas) | Notas |
| --- | ---: | ---: | --- |
| [`rage::CPostFX`](CPostFX/README.md) | 3 | 0 | |
| [`rage::crmtComposerOptimizedData`](crmtComposerOptimizedData/README.md) | 6 | 2 | una es del padre `crmtComposerData`; `0x00514500` no tiene clase atribuida |
| [`rage::crmtComposerOptimized::CombiningFilter`](CombiningFilter/README.md) | 5 | 0 | una es del padre `crFrameFilters<8,0>`; `0x00512A00` compara solo `AL` (retorno `bool`) |
| [`rage::crmtObserverFunctor`](crmtObserverFunctor/README.md) | 9 | 3 | una es del padre `crmtObserver` |

23 direcciones, ninguna de NaturalMotion ni de otra librería de terceros (todas cuentan como motor/juego). Los cuerpos compartidos (`0x005129D0`, `0x0050B8C0`) se registran una vez. En `ReIV.asi`, todos los hooks en `off`; **nada probado en el juego**.

Cada banco: `pwsh reversing/Classes/<clase>/run.ps1`. A través de los hooks: `pwsh reversing/Hooks/run.ps1`.

## Cifras

Reconstruidas 198 → 221; con clase asignada 12.322 → 12.328 (confianza baja 808 → 807). Las 6 nuevas asignaciones vienen del propio registro (`registro_previo`), no de evidencia independiente. Las candidatas confirmadas de `catalog`/`review` no cambian (16.080 y 1.060).
