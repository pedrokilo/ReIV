# Librerías de terceros en GTAIV.exe 1.0.7.0

[Mapa de memoria](README.md) · [Procedencia de dependencias](DependencyProvenance.md) · [Direcciones](thirdparty_ranges.csv)

Análisis solo estático del EXE de la copia de pruebas (SHA-256 `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`, verificado). No se ejecutó ni modificó el juego. RAGE (incluidos `rage::rlGamespy`, `rage::nm*`) y cualquier código tipo RenderWare son motor del juego, no terceros.

## Enlazadas estáticamente (con entradas en el catálogo)

| Librería | Versión y evidencia | Entradas a excluir | Bytes | Confianza (alta / media) |
| --- | --- | ---: | ---: | --- |
| NaturalMotion ART/euphoria (incluye NMutils) | Sin versión. RTTI `ART::*`, `NMutils::*`; `naturalmotion\fred.art` | 438 | 166,010 | 189 / 249 |
| libjpeg (IJG) | 6b, 27-Mar-1998 (cadena) | 264 | 84,613 | 221 / 43 |
| zlib | 1.2.3 (cadenas inflate/deflate) | 47 | 23,521 | 47 / 0 |
| GameSpy SDK | Sin versión. Dominios y protocolo `gamespy` | 119 | 17,675 | 33 / 86 |
| Steinberg ASIO (host) | Sin versión. `software\asio`, "No ASIO Driver" | 5 | 1,426 | 0 / 5 |
| NVIDIA NvAPI (stubs) | Sin versión. `nvapi.dll`, `nvapi_QueryInterface` | 16 | 324 | 12 / 4 |
| **Total** | | **889** | **293,569** | 502 / 387 |

## DLL y otros componentes (sin cuerpo propio en el catálogo, salvo thunks de importación)

| Componente | Evidencia | Tipo |
| --- | --- | --- |
| Bink 1.9r (`binkw32.dll`) | Importado; versión del recurso | DLL comercial |
| Games for Windows LIVE (`xlive.dll`) | 115 importaciones. En la copia, `xlive.dll` es Ultimate ASI Loader 9.5.0, no la original | DLL Microsoft, retirada |
| DirectX 9, DirectInput, DirectSound, WMVCore, ATL 8.0, API de Windows | Tabla de importaciones | Microsoft |
| SecuROM (`DFA.dll`, `Paul.dll`, `LaunchGTAIV.exe`) | Recursos de versión; el EXE no las importa | DRM comercial de Sony DADC |
| `d3d9.dll` (DXVK), `ReIV.asi`, `XLivelessAddon.asi` | Añadidos a la copia | No son del juego original |
| Rockstar Games Social Club (`RGSC\`) | Ruta en cadenas | De Rockstar, no de terceros |
| Compilador HLSL 9.26.952.2844 | Cadena dentro de sombreadores compilados | Herramienta; no es código enlazado |

No se hallaron firmas ni cadenas de libpng, Vorbis, Speex, LZO, Lua ni Scaleform. Esto no demuestra que no estén.

## Disponibilidad y sustitución

| Librería | Licencia y fuente | ¿Enlazar o reconstruir? |
| --- | --- | --- |
| zlib | Abierta (licencia zlib). <https://zlib.net/> (versiones antiguas en "fossils") | Enlazable con 1.2.3 |
| libjpeg | Abierta (licencia IJG). <https://ijg.org/> (publica la 10; buscar 6b en su archivo, no verificado) | Enlazable con 6b; revisar los adaptadores de RAGE |
| NvAPI | MIT. <https://github.com/NVIDIA/nvapi> | Enlazable; la revisión actual no es la original |
| ASIO | SDK de Steinberg, <https://www.steinberg.net/developers/>. Creo que desde 2025 admite GPLv3 además de la propietaria; la página no lo confirmó | Enlazable u omitible |
| GameSpy SDK | Comercial; el servicio cerró en 2014. No conozco fuente oficial vigente | No disponible: dejar fuera y sustituir la red en su momento |
| NaturalMotion ART | Comercial y propietaria; sin descarga pública conocida. La empresa fue adquirida por Zynga (<https://www.zynga.com/>) | No sustituible: usar el EXE o reconstruir aparte |
| Bink | Comercial, de Epic Games Tools. <https://www.radgametools.com/bnkmain.htm> | Seguir usando la DLL |

## Exclusión del recuento

Las filas con `exclude=1` de [thirdparty_ranges.csv](thirdparty_ranges.csv) (**889 entradas**) ya se excluyen de las funciones por reconstruir. En [ReversedClasses.md](../ReversedClasses.md) figuran **869** como terceros; el resto queda fuera por otro motivo (la categoría se asigna una sola vez). No suelen reconstruirse a mano: se enlazan o sustituyen si se consiguen (tabla anterior).

- 13 ya figuraban como `generado` o `helper` en `ProvenanceClasses.csv` (columna `already_group`). Ninguna coincide con CRT.
- 189 de las 889 tenían procedencia ART o NMutils; las otras 700 estaban sin identificar.
- `exclude=0`: 117 entradas (62,464 bytes) de confianza baja, dentro del bloque ART o interfaces ART implementadas por el juego. No se restan.
- Las cifras son un mínimo: solo cubren lo alcanzable por llamadas, punteros y cadenas.

## Método

- `alta`: RTTI, cadena propia o cierre de llamadas al que solo se entra por la API de la librería.
- `media`: alcanzada por llamadas o situada en el bloque de la librería. Los límites de función son los del catálogo, sin validar.
- NaturalMotion: bloque `0x005d5ff0`–`0x0060f400`; las no RTTI solo se excluyen si todos sus llamadores detectados están en el bloque.
