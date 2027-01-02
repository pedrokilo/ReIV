# Analisis por semillas

[Mapa de memoria](README.md)

> Generado por `tools/ReIV.Tools/SeedAnalysis.cs` sobre el EXE `ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c`. Solo analisis estatico. No editar a mano.

Semillas: 607 direcciones reconstruidas. Datos en [seed_analysis.csv](seed_analysis.csv). Las atribuciones no se han fusionado en `class_analysis.csv`.

| Resultado | Alta | Media | Baja |
| --- | ---: | ---: | ---: |
| Atribuidas por primera vez | 55 | 3820 | 3940 |
| Promovidas (a esta confianza) | 69 | 1095 | 0 |

Contradicen una asignacion previa (marcadas `contradice`, no aplicadas): 3. Entradas «probable» confirmadas: 0. Rondas hasta punto fijo: 6.

## Precision medida

Se ocultan funciones virtuales cuya clase es segura por RTTI (3655, pliegues no usados para calibrar) y se vuelven a deducir. «Linea» = la clase deducida es la correcta, una base o una derivada. Un nivel media solo asegura la linea de herencia.

| Metodo | Nivel | Deducidas | Exacta | Linea |
| --- | --- | ---: | ---: | ---: |
| antes | alta | 0 | - | - |
| antes | media | 18 | 44 % | 100 % |
| antes | baja | 37 | 81 % | 92 % |
| antes | total | 55 | 69 % | 95 % |
| despues | alta | 174 | 86 % | 100 % |
| despues | media | 330 | 15 % | 96 % |
| despues | baja | 23 | 70 % | 91 % |
| despues | total | 527 | 41 % | 97 % |

Limite: las funciones virtuales casi nunca se llaman directamente, asi que la cobertura sobre ellas es baja y la precision puede no trasladarse igual a las no virtuales.

## Reglas

Flujo de datos propio sobre registros y pila (this, miembros, objetos globales, punteros globales, objetos recien construidos), tipos de miembro escritos por constructores, this en ECX u otro registro, y rondas hasta punto fijo. Se descarta la clase si la funcion accede mas alla de su tamano. El nivel de cada regla sale de la calibracion: alta >= 92 % en linea y >= 75 % exacta (20 casos o mas), media >= 75 % en linea (8 o mas).

| Regla | Casos | Exacta | Linea | Nivel |
| --- | ---: | ---: | ---: | --- |
| `reenvia1_1` | 283 | 12 % | 95 % | media |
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

## Senales combinadas

Vecindad de direcciones (`V`), llamadores (`L`), llamados (`C`), datos y cadenas compartidos (`D`), campos de this que la clase ya usa (`O`, solo corrobora) y coincidencia con el flujo de this (`F` misma clase, `f` derivada de ella). El numero es la fuerza de la senal. Verdad conocida: ranuras de vtable, constructores/destructores y reconstruidas (10763). Cinco pliegues por funcion; se calibra en 0-2 y se mide en 3-4. Alta: dos senales como minimo, exacta >= 90 % en calibracion, tambien solo en no virtuales (20 y 10 casos como minimo), sin conflicto. Una combinacion con `O` tambien alcanza alta si la alcanzan las demas senales.

| Medicion (pliegues 3-4) | Nivel | Deducidas | Exacta | Linea |
| --- | --- | ---: | ---: | ---: |
| todas (4401) | alta | 44 | 98 % | 100 % |
| todas (4401) | media | 1195 | 64 % | 91 % |
| todas (4401) | baja | 1519 | 39 % | 43 % |
| todas (4401) | alta anadida por `H` | 29 | 100 % | 100 % |
| todas (4401) | alta solo flujo, sin `constructor` | 26 | 77 % | 100 % |
| todas (4401) | alta flujo + senales | 89 | 92 % | 100 % |
| no virtuales (741) | alta | 44 | 98 % | 100 % |
| no virtuales (741) | media | 146 | 38 % | 90 % |
| no virtuales (741) | baja | 255 | 58 % | 64 % |
| no virtuales (741) | alta anadida por `H` | 11 | 100 % | 100 % |
| no virtuales (741) | alta solo flujo, sin `constructor` | 1 | 0 % | 100 % |
| no virtuales (741) | alta flujo + senales | 56 | 96 % | 100 % |

Prueba dura: ocultando a la vez las 1828 no virtuales conocidas (anclas solo de vtable), las reglas de nivel alta deducen 307 con exacta 99 % y linea 99 %.

| Combinacion | Calibracion | Exacta | No virtuales | Exacta | Medicion | Exacta | Nivel |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| `V1` | 1017 | 37 % | 145 | 30 % | 648 | 36 % | baja |
| `V1_sin_this` | 724 | 24 % | 3 | 67 % | 450 | 23 % | baja |
| `C1` | 273 | 49 % | 57 | 5 % | 211 | 43 % | media |
| `C1F` | 199 | 6 % | 1 | 0 % | 164 | 4 % | media |
| `V4` | 187 | 98 % | 7 | 71 % | 168 | 99 % | media |
| `V1O1` | 132 | 66 % | 26 | 54 % | 95 | 69 % | baja |
| `V2` | 110 | 93 % | 15 | 80 % | 88 | 67 % | media |
| `L1` | 102 | 65 % | 99 | 67 % | 78 | 67 % | baja |
| `V4O1` | 92 | 99 % | 5 | 100 % | 58 | 100 % | media |
| `V4_sin_this` | 84 | 100 % | 1 | 100 % | 76 | 100 % | media |
| `V4O2` | 79 | 100 % | 3 | 100 % | 54 | 100 % | media |
| `V1O2` | 78 | 78 % | 26 | 73 % | 54 | 78 % | media |
| `D1` | 60 | 25 % | 5 | 40 % | 28 | 32 % | baja |
| `V1L1` | 44 | 98 % | 44 | 98 % | 24 | 96 % | alta |
| `V2_sin_this` | 43 | 93 % | 4 | 100 % | 13 | 100 % | media |
| `L1F` | 38 | 8 % | 4 | 50 % | 22 | 36 % | media |
| `V2O1` | 37 | 89 % | 4 | 100 % | 23 | 91 % | media |
| `C1O1` | 28 | 43 % | 0 | - | 16 | 44 % | baja |
| `C1O1_conflicto` | 27 | 85 % | 0 | - | 15 | 87 % | media |
| `C1O2` | 26 | 73 % | 0 | - | 16 | 69 % | media |
| `V1C1` | 26 | 77 % | 3 | 33 % | 19 | 68 % | media |
| `C1O2_conflicto` | 25 | 92 % | 0 | - | 7 | 100 % | media |
| `V2O2` | 25 | 96 % | 6 | 100 % | 12 | 100 % | media |
| `C1_sin_this` | 21 | 19 % | 3 | 0 % | 10 | 60 % | baja |

Grupos (mismas senales sin mirar la fuerza), usados cuando la combinacion tiene menos de 20 casos o de 10 no virtuales:

| Grupo | Calibracion | Exacta | No virtuales | Exacta |
| --- | ---: | ---: | ---: | ---: |
| `V` | 1314 | 50 % | 167 | 37 % |
| `V_sin_this` | 851 | 35 % | 8 | 88 % |
| `VO` | 443 | 85 % | 70 | 73 % |
| `C` | 282 | 48 % | 57 | 5 % |
| `CF` | 202 | 7 % | 1 | 0 % |
| `L` | 115 | 58 % | 112 | 60 % |
| `D` | 71 | 30 % | 6 | 50 % |
| `CO_conflicto` | 58 | 88 % | 1 | 0 % |
| `CO` | 56 | 57 % | 0 | - |
| `VL` | 53 | 94 % | 53 | 94 % |
| `VOf` | 47 | 87 % | 0 | - |
| `VC` | 45 | 84 % | 6 | 67 % |
| `LF` | 38 | 8 % | 4 | 50 % |
| `DO` | 33 | 67 % | 1 | 100 % |
| `LO` | 32 | 53 % | 28 | 61 % |
| `VO_conflicto` | 28 | 71 % | 10 | 60 % |
| `LOF` | 27 | 0 % | 1 | 0 % |
| `V_conflicto` | 24 | 58 % | 11 | 55 % |
| `VD` | 23 | 91 % | 4 | 100 % |
| `C_sin_this` | 21 | 19 % | 3 | 0 % |
| `VDO` | 21 | 95 % | 1 | 100 % |
| `LO_conflicto` | 20 | 55 % | 20 | 55 % |
| `VLO` | 19 | 100 % | 19 | 100 % |
| `DO_conflicto` | 18 | 83 % | 1 | 100 % |
| `CF_conflicto` | 16 | 6 % | 0 | - |
| `L_conflicto` | 14 | 0 % | 13 | 0 % |
| `D_sin_this` | 13 | 54 % | 0 | - |
| `VCF` | 13 | 69 % | 1 | 100 % |
| `VOF` | 13 | 100 % | 2 | 100 % |
| `COF` | 12 | 17 % | 2 | 100 % |
| `D_conflicto` | 12 | 25 % | 1 | 100 % |
| `VF` | 12 | 100 % | 2 | 100 % |
| `VD_sin_this` | 11 | 100 % | 0 | - |
| `L_sin_this` | 8 | 63 % | 5 | 100 % |

`H` (llamadores de clases hermanas: se propone su base comun) solo anade altas: pareja `H` + otra senal de acuerdo, exacta >= 95 % en calibracion (20 casos, 10 no virtuales). Parejas que lo cumplen: `V+H` (36, 100 %), `V+H2` (26, 100 %).

Probadas y descartadas (1 de enero de 2027, elegidas sin mirar los pliegues 3-4 salvo la ultima): objeto compartido entre llamadas, llamados poco comunes compartidos, tablas estaticas de punteros a funciones y acuerdo con la derivada que da el flujo, porque no anadian altas por encima del umbral; segunda pasada con las altas nuevas como ancla: 5 de 5 correctas en validacion cruzada de los pliegues 0-2, pero 2 de 3 en los pliegues 3-4.

55 funciones sin clase la reciben con confianza alta por senales; 5993 quedan como candidatas media o baja. 9 candidatas de `class_analysis.csv` suben a alta por senales (9 con la misma clase que ya tenian, el resto en la misma linea de herencia). Clases con funciones confirmadas por reconstruir: 2145 (2130 sin ninguna reconstruida); solo con `class_analysis.csv`: 2141 (2129).

## Externas con registro llamadas por codigo reconstruido

77 externas, llamadas por 83 funciones reconstruidas.

| VA | Clase | Registros | Bytes | Reconstruidas que la llaman | Clases que la llaman |
| --- | --- | --- | ---: | ---: | ---: |
| `0x006242d0` | rage::datBase | EDI | 822 | 6 | 6 |
| `0x006237d0` | rage::grcResourceCache | EAX/EDI | 138 | 5 | 4 |
| `0x005802a0` | rage::rmPtfxKeyframe | ESI | 93 | 4 | 8 |
| `0x005803b0` | rage::rmPtfxKeyframe | EAX | 177 | 4 | 8 |
| `0x00510d50` |  | EAX/EDI | 157 | 4 | 5 |
| `0x0055ccf0` | rage::rmPtfxKeyframe | ESI | 108 | 3 | 3 |
| `0x00584610` | rage::rmPtfxKeyframe | EDI | 74 | 3 | 3 |
| `0x0058cab0` |  | EDI | 518 | 3 | 2 |
| `0x0058d7c0` |  | EAX | 89 | 3 | 2 |
| `0x0058e1f0` |  | EDI | 303 | 3 | 2 |
| `0x005b5660` |  | EAX | 63 | 3 | 1 |
| `0x0042f5d0` | CEventStaticCountReachedMax | EAX | 169 | 2 | 83 |
| `0x009e9440` |  | EAX | 159 | 2 | 39 |
| `0x00557230` |  | EDX/EDI | 188 | 2 | 5 |
| `0x00557300` | rage::ptxDomain | ESI | 331 | 2 | 4 |
| `0x00592200` |  | EAX | 206 | 2 | 4 |
| `0x005922d0` |  | EAX | 669 | 2 | 4 |
| `0x0050cb00` |  | EAX | 53 | 2 | 3 |
| `0x00510cc0` |  | EAX | 139 | 2 | 3 |
| `0x00524c80` |  | EAX | 86 | 2 | 2 |

## Auxiliares compartidas sin reconstruir

| VA | Clase | Registros | Bytes | Clases que la llaman | Funciones que la llaman |
| --- | --- | --- | ---: | ---: | ---: |
| `0x00c28820` |  |  | 1 | 147 | 571 |
| `0x00426910` |  | ECX | 81 | 93 | 214 |
| `0x0042f5d0` | CEventStaticCountReachedMax | EAX/ECX | 169 | 83 | 246 |
| `0x00462f90` |  |  | 70 | 80 | 442 |
| `0x00d0cdb8` |  | ECX | 23 | 72 | 882 |
| `0x00441ed0` |  | ECX | 79 | 64 | 261 |
| `0x00924e80` |  |  | 27 | 61 | 278 |
| `0x00a4dbc0` |  | EAX/ECX | 142 | 57 | 146 |
| `0x00a4e400` |  |  | 113 | 50 | 113 |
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
