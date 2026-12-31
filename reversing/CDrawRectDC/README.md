# Banco aislado de CDrawRectDC

Compara los cuerpos originales copiados del EXE canónico (GTA IV PC 1.0.7.0), con sus dependencias redirigidas a dobles, contra la reconstrucción C++ de `source/game/renderer/DrawLists`. No se ejecuta dentro del juego.

Cuerpos propios: constructor, destructor con borrado, `Draw`, `GetSize`, `GetSlot5Value` y `ReturnFalse`. El banco compara además `CBaseDC::Add` y `CBaseDC::OperatorNew`.

Último resultado registrado (31 de diciembre de 2026, [native-summary.json](native-summary.json)): **826.112 comparaciones**, 413.056 con `/Od` y otras tantas con `/O2`, sin fallos.

Para repetirlo: `bin\tools\ReIV.Tools.exe drawrect`; después, `python reversing/HookRegistry/generate.py` y `ReIV.Tools all`. Las sustituciones opcionales se describen en [Hooks.md](../../docs/Hooks.md); este banco no las valida en el juego.
