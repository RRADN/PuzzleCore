# PuzzleCore - Requerimientos
Requerimientos funcionales y no funcionales

Módulo de registro de usuarios

| **Funcional** | **No** **funcional** |
| :---: | :---: |
| **RQF1:** ****El jugador ingresa un nombre de usuario para registrarse en el juego. | **RQNF1:** El sistema valida que el nombre no esté vacío. **RQNF2:** ****El sistema verifica que el nombre tenga entre 3 y 20 caracteres.**RQNF3:** ****El sistema valida que el nombre contenga solo caracteres ASCII alfanuméricos.**RQNF4:** ****El sistema verifica que el nombre no esté repetido entre los perfiles locales, de ser el caso lo rechaza y solicita un nombre nuevo |
| **RQF2:** ****El sistema crea un perfil local asociado al nombre registrado. | **RQNF5:** ****El sistema almacena cada perfil en un archivo local independiente. |
Módulo de generación de niveles (algoritmo)

| **Funcional** | **No** **funcional** |
| :---: | :---: |
| **RQF3:** El sistema genera la cantidad de botellas, colores y acomodo dependiendo del progreso, (siendo este el nivel del juego) a partir del nombre de usuario (con el que el jugador inició sesión) multiplicado con el numero de nivel en el que estas | **RQNF6:** El sistema obtiene la seed sumando los valores ASCII de todos los caracteres del nombre de usuario y multiplicando esa suma por el número primo más cercano a ella (si hay dos igual de cercanos, el menor).**RQNF7:** ****El sistema calcula la cantidad de botellas como (nivel ÷ 8, entero) + 4, con un máximo de 11 botellas.**RQNF8:** ****El sistema calcula la cantidad de colores como la cantidad de botellas menos 1, con un máximo de 10 colores. |
| **RQF4:** ****El sistema selecciona con la seed una botella que inicia vacía (stack vacío).El RQF4 dejo de existir para fusionarse con el RQF3 | **RQNF9:** ****El sistema verifica que exista exactamente una botella vacía al iniciar el nivel.**RQNF10** ****El Sistema escoge la botella pidiendo un numero aleatorio con la función de generación aleatoria de la librería random el numero tiene que estar en el rango de 1 a la cantidad de botellas que hay en el nivel. |
| **RQF5:** El sistema define la cantidad de segmentos por botella de cada nivel a partir de su número de nivel. | **RQNF11:** ****El sistema calcula los segmentos por botella como (nivel ÷ 20, entero) + 3, con un máximo de 6 segmentos por botella. |
| **RQF6:** El sistema distribuye con la seed la cantidad de segmentos por  botella y el color de cada segmento entre las botellas, usando un tipo de dato stack donde solo toma el dato que se encuentra en la parte superior de todos los datos que forma a la botella de acuerdo con el algoritmo del RQNF12, el RQNF9 y el RQNF10. | **RQNF12:** ****El sistema valida que cada color tenga una cantidad de segmentos de colores iguales en todas las botellas dependiendo del nivel**RQNF13:** ****El sistema valida que ninguna botella exceda la capacidad maxima que el algoritmo permite, dependiendo del nivel en el que el usuario se encuentra  |
| **RQF7:** El sistema calcula con un algoritmo de búsqueda los movimientos mínimos para resolver el nivel. | **RQNF14:** ****El algoritmo de búsqueda considera el nivel resuelto cuando ninguna botella contiene más de un color.**RQNF15:** ****El sistema verifica que el nivel tenga solución antes de mostrarlo.**RQNF16:** ****El sistema genera el nivel en un máximo de 2 segundos en un equipo con 8 de RAM**RQNF17:** sistema genera el nivel en un máximo de 2 segundos en un equipo con 8 de RAM |


| **Funcional** | **No** **funcional** |
| :---: | :---: |
| **RQF8:** El sistema genera el mismo nivel cuando recibe la misma seed y el mismo número de nivel. | **RQNF18:** El Sistema usa la librería random de C++ para generar un numero aleatorio inicializado con la seed |
Módulo de historial

| **Funcional** | **No** **funcional** |
| :---: | :---: |
| **RQF9:** El sistema marca un nivel como completado cuando ninguna botella contiene más de un color. | **RQNF19:** ****El sistema no exige que las botellas estén llenas para completar el nivel. |
| **RQF10:** El sistema registra por cada nivel completado: número de nivel, movimientos y estrellas | **RQNF20:** ****El sistema guarda el historial automáticamente al completar cada nivel.**RQNF21:** ****El sistema impide que los movimientos registrados sean negativos. |
| **RQF11:** El sistema calcula las estrellas (1 a 3) comparando los movimientos del jugador contra los movimientos mínimos. | **RQNF22:** El sistema otorga 3 estrellas si los movimientos son  mínimo × 1.2, 2 estrellas si son  mínimo × 1.5 y 1 estrella en otro caso. |
| **RQF12:** ****El jugador consulta la lista de niveles superados con sus estrellas y movimientos. | **RQNF23:** ****El sistema carga el historial en un máximo de 1 segundo. |
| **RQF13:** ****El sistema guarda la posición de la última partida al salir del juego. | **RQNF24:** ****El sistema verifica la integridad del archivo de historial al cargarlo y avisa si está corrupto (como lo puede ser datos incompletos / nulls o tipos de datos invalidos). |
| **RQF14:** ****El jugador continúa su partida desde el último nivel desbloqueado, en caso de dejar un nivel a medias, se guarda su progreso y se empieza desde donde lo dejo. | **RQNF25:** ****El sistema valida que el nivel a continuar exista en el historial del perfil. |
| **RQF15:** ****El sistema descuenta 1 movimiento del contador cuando el jugador usa el power-up "Regresar". “COMENTRIO NUESTRO: HACE FALTA CREAR UN SEGMENTO PARA REQUERIMIENTOS DE JUGABILIDAD” | **RQNF26:** ****El sistema impide que el contador de movimientos baje de 0. |
Requisitos del sistema (software de fabricación)

| **Requerimiento no** **funcional** |
| :---: |
| **RQNF27:** El sistema se desarrolla en C++17 o superior. |
| **RQNF28:** El sistema utiliza SDL 3 para el motor gráfico 2D. |
| **RQNF29:** El sistema se compila con CMake 3.20 o superior. |
| **RQNF30:** El sistema se ejecuta en Windows 10 o superior y en distribuciones Linux x86_64. |

