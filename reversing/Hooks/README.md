# Bancos de las sustituciones por función

Uso, estados, cobertura y límites: [docs/Hooks.md](../../docs/Hooks.md). Todas las sustituciones están apagadas por defecto y **nunca se han probado jugando**.

```powershell
pwsh reversing/Hooks/run.ps1
```

No lanza el juego ni escribe en su carpeta; lee `GTAIV.exe` y exige el SHA-256 canónico. Necesita los fixtures de `build/` que generan los bancos de cada clase.

- `check-engine.cpp`: instala cada sitio sobre las secciones del EXE cargadas aparte.
- `hooked-*.cpp`: los bancos diferenciales existentes llamando a través del hook; varios se repiten con un enlace cambiado a propósito y deben fallar.
- Resultado: `evidence/hooks-validation.json`.
