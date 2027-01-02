# Analisis por semillas

[Mapa de memoria](README.md)

> Generado por `tools/ReIV.Tools/SeedAnalysis.cs` sobre el EXE `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`. Solo analisis estatico. No editar a mano.

Semillas: 553 direcciones reconstruidas. Datos en [seed_analysis.csv](seed_analysis.csv). Las atribuciones no se han fusionado en `class_analysis.csv`.

| Resultado | Alta | Media | Baja |
| --- | ---: | ---: | ---: |
| Atribuidas por primera vez | 0 | 1230 | 581 |
| Promovidas (a esta confianza) | 60 | 1100 | 0 |

Contradicen una asignacion previa (marcadas `contradice`, no aplicadas): 3. Entradas «probable» confirmadas: 0. Rondas hasta punto fijo: 6.

## Precision medida

Se ocultan funciones virtuales cuya clase es segura por RTTI (3655, pliegues no usados para calibrar) y se vuelven a deducir. «Linea» = la clase deducida es la correcta, una base o una derivada. Un nivel media solo asegura la linea de herencia.

| Metodo | Nivel | Deducidas | Exacta | Linea |
| --- | --- | ---: | ---: | ---: |
| antes | alta | 0 | - | - |
| antes | media | 18 | 44 % | 100 % |
| antes | baja | 33 | 79 % | 91 % |
| antes | total | 51 | 67 % | 94 % |
| despues | alta | 174 | 86 % | 100 % |
| despues | media | 327 | 14 % | 96 % |
| despues | baja | 23 | 70 % | 91 % |
| despues | total | 524 | 41 % | 97 % |

Limite: las funciones virtuales casi nunca se llaman directamente, asi que la cobertura sobre ellas es baja y la precision puede no trasladarse igual a las no virtuales.

## Reglas

Flujo de datos propio sobre registros y pila (this, miembros, objetos globales, punteros globales, objetos recien construidos), tipos de miembro escritos por constructores, this en ECX u otro registro, y rondas hasta punto fijo. Se descarta la clase si la funcion accede mas alla de su tamano. El nivel de cada regla sale de la calibracion: alta >= 92 % en linea y >= 75 % exacta (20 casos o mas), media >= 75 % en linea (8 o mas).

| Regla | Casos | Exacta | Linea | Nivel |
| --- | ---: | ---: | ---: | --- |
| `reenvia1_1` | 279 | 11 % | 95 % | media |
| `constructor` | 231 | 90 % | 100 % | alta |
| `this_1` | 82 | 15 % | 96 % | media |
| `this_hermanas_3` | 27 | 89 % | 100 % | alta |
| `this_linea_3_mixta` | 17 | 12 % | 100 % | media |
| `this_hermanas_2` | 15 | 87 % | 100 % | media |
| `reenvia1_linea_2_mixta` | 13 | 0 % | 100 % | media |
| `objeto_global_linea_2_mixta` | 11 | 0 % | 100 % | media |
| `reenvia2_1` | 8 | 75 % | 100 % | media |
| `this_linea_2` | 4 | 25 % | 100 % | baja |
| `this_hermanas_3_mixta` | 3 | 33 % | 100 % | baja |
| `this_linea_3` | 3 | 100 % | 100 % | baja |
| `objeto_local_1` | 3 | 100 % | 100 % | baja |
| `reenvia1_hermanas_2_mixta` | 2 | 0 % | 100 % | baja |
| `objeto_global_1` | 2 | 50 % | 100 % | baja |
| `miembro_embebido_2` | 1 | 0 % | 0 % | baja |
| `objeto_local_hermanas_2` | 1 | 0 % | 0 % | baja |
| `objeto_local_linea_2_mixta` | 1 | 0 % | 100 % | baja |
| `objeto_local_3` | 1 | 100 % | 100 % | baja |
| `this_2` | 1 | 100 % | 100 % | baja |
| `reenvia1_1_generica` | 1 | 0 % | 100 % | baja |
| `objeto_local_linea_3_mixta` | 1 | 100 % | 100 % | baja |

Reglas sin casos de calibracion: baja, salvo `constructor_reg` (escribe la vtable en `[EAX/ESI/EDI]`): media, revisada por muestreo. No se asignan nombres. Los registros de entrada son una sobreaproximacion.

## Externas con registro llamadas por codigo reconstruido

67 externas, llamadas por 72 funciones reconstruidas.

| VA | Clase | Registros | Bytes | Reconstruidas que la llaman | Clases que la llaman |
| --- | --- | --- | ---: | ---: | ---: |
| `0x005802a0` | rage::rmPtfxKeyframe | ESI | 93 | 4 | 8 |
| `0x005803b0` | rage::rmPtfxKeyframe | EAX | 177 | 4 | 8 |
| `0x00510d50` |  | EAX/EDI | 157 | 4 | 5 |
| `0x0055ccf0` | rage::rmPtfxKeyframe | ESI | 108 | 3 | 3 |
| `0x00584610` | rage::rmPtfxKeyframe | EDI | 74 | 3 | 3 |
| `0x0058cab0` |  | EDI | 518 | 3 | 2 |
| `0x0058d7c0` |  | EAX | 89 | 3 | 2 |
| `0x0058e1f0` |  | EDI | 303 | 3 | 2 |
| `0x005b5660` |  | EAX | 63 | 3 | 1 |
| `0x0042f5d0` | CEventStaticCountReachedMax | EAX | 169 | 2 | 82 |
| `0x009e9440` |  | EAX | 159 | 2 | 39 |
| `0x006242d0` | rage::datBase | EDI | 822 | 2 | 6 |
| `0x00557230` |  | EDX/EDI | 188 | 2 | 5 |
| `0x00557300` | rage::ptxDomain | ESI | 331 | 2 | 4 |
| `0x006237d0` | rage::grcResourceCache | EAX/EDI | 138 | 2 | 4 |
| `0x0050cb00` |  | EAX | 53 | 2 | 3 |
| `0x00510cc0` |  | EAX | 139 | 2 | 3 |
| `0x00592200` |  | EAX | 206 | 2 | 3 |
| `0x005922d0` |  | EAX | 669 | 2 | 3 |
| `0x00524c80` |  | EAX | 86 | 2 | 2 |

## Auxiliares compartidas sin reconstruir

| VA | Clase | Registros | Bytes | Clases que la llaman | Funciones que la llaman |
| --- | --- | --- | ---: | ---: | ---: |
| `0x00c28820` |  |  | 1 | 147 | 571 |
| `0x00426910` |  | ECX | 81 | 93 | 214 |
| `0x0042f5d0` | CEventStaticCountReachedMax | EAX/ECX | 169 | 82 | 246 |
| `0x00462f90` |  |  | 70 | 80 | 442 |
| `0x00d0cdb8` |  | ECX | 23 | 71 | 882 |
| `0x00441ed0` |  | ECX | 79 | 64 | 261 |
| `0x00924e80` |  |  | 27 | 61 | 278 |
| `0x00a4dbc0` |  | EAX/ECX | 142 | 57 | 146 |
| `0x00a4e400` |  |  | 113 | 49 | 113 |
| `0x00401020` |  |  | 50 | 46 | 216 |
| `0x009a9cf0` |  | ECX | 56 | 46 | 139 |
| `0x00426850` |  | ECX | 188 | 39 | 115 |
| `0x009e9440` |  | EAX/ECX | 159 | 39 | 135 |
| `0x009ea460` | CEntity | ECX | 77 | 37 | 130 |
| `0x0096d520` |  | ECX | 114 | 35 | 110 |

## Siguientes objetivos

Sin red, terceros ni audio; base pendiente <= 400 B; maximo 2 por base. Puntos = bytes + 25*x87 + 20*externas + bases/4 + 150*registros.

| # | Clase | Funciones | Alta | Bytes | x87 | Externas | Con registro | Bases pend. (B) | Puntos |
| ---: | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | CIntermezzoEvent | 4 | 4 | 158 | 0 | 2 | 0 | 0 | 198 |
| 2 | rage::miniheapAllocator | 4 | 4 | 155 | 0 | 1 | 0 | 103 | 200 |
| 3 | rage::crAnimChannelStaticInt | 4 | 4 | 153 | 0 | 0 | 0 | 237 | 212 |
| 4 | CEventDeath | 5 | 5 | 154 | 0 | 2 | 0 | 109 | 221 |
| 5 | CCamCinematography | 4 | 3 | 171 | 0 | 3 | 0 | 33 | 239 |
| 6 | rage::ShaderFragment | 4 | 4 | 244 | 0 | 0 | 0 | 0 | 244 |
| 7 | CTaskSimpleSetPedAsAutoDriver | 6 | 6 | 161 | 0 | 3 | 0 | 128 | 253 |
| 8 | CCustomShaderEffectPedProp | 6 | 6 | 171 | 0 | 4 | 0 | 30 | 258 |
| 9 | CSetCurrentViewportDC | 3 | 3 | 174 | 0 | 4 | 0 | 41 | 264 |
| 10 | CParseNetworkObject | 3 | 3 | 208 | 0 | 3 | 0 | 0 | 268 |
| 11 | CTaskSimpleTogglePedThreatScanner | 4 | 4 | 205 | 0 | 2 | 0 | 128 | 277 |
| 12 | CEventSwitch2NM | 6 | 5 | 212 | 0 | 2 | 0 | 109 | 279 |
| 13 | rage::crmtNodeFrame | 5 | 5 | 216 | 0 | 1 | 0 | 229 | 293 |
| 14 | CCamCutscene | 6 | 5 | 219 | 0 | 4 | 0 | 33 | 307 |
| 15 | CEventCallForCover | 5 | 5 | 226 | 0 | 2 | 0 | 172 | 309 |
