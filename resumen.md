# PuzzleCore — resumen del proyecto

> Para explicar el proyecto por fuera: qué es, cómo se juega, cómo está hecho y qué queda pendiente.

## En una frase

PuzzleCore es un juego de ordenar líquidos (estilo *water sort*) escrito en C++17 sobre un motor 2D propio llamado **ADN Engine** (sobre SDL3). Ya es jugable de punta a punta: registras un jugador, juegas 5 niveles, ganas estrellas y guardas tu partida.

## 1. Qué es el juego

- **Objetivo:** ordenar los colores de las botellas. Cada botella es una pila de "segmentos" de color; puedes trasvasar la parte superior de una botella a otra hasta que se llene o se acabe ese color.
- **Victoria:** una botella queda resuelta cuando tiene un solo color, o cuando está vacía.
- **Movimientos:** cada trasvase suma 1 al contador. El botón/tecla **Regresar** deshace el último movimiento y le cuesta 1 movimiento (nunca baja de 0).
- **Estrellas:** se comparan los movimientos con el mínimo conocido del nivel: ≤ 1.2× → 3 estrellas, ≤ 1.5× → 2, y 1 en cualquier otro caso.
- **Progreso:** al completar un nivel se guarda en el historial (nivel, movimientos y estrellas) y se desbloquea el siguiente. Si sales a medias, la partida se guarda y **PLAY** la reanuda.
- **Sin red ni cuentas:** todo es local. Cada jugador es un perfil guardado en disco.

### Los 5 niveles

| # | Nombre | Capacidad (segmentos por botella) | Botellas | Colores | Movimientos mínimos |
| :--- | :--- | ---: | ---: | ---: | ---: |
| 1 | First Pour | 4 | 4 | 4 | 2 |
| 2 | Sorting Day | 4 | 5 | 4 | 5 |
| 3 | Four Colors | 4 | 6 | 4 | 8 |
| 4 | Five Deep | 5 | 7 | 5 | 16 |
| 5 | Six Shooter | 6 | 8 | 6 | 24 |

Los niveles van subiendo en dificultad: más colores, botellas más profundas y menos espacio para improvisar.

### Cómo se juega

Al arrancar, si no hay perfil, aparece la pantalla de registro. El menú tiene:

- **PLAY:** continúa la partida guardada o empieza en el último nivel desbloqueado.
- **HISTORY:** ver niveles superados, movimientos y estrellas.
- **NEW PLAYER:** crear otro perfil local.
- **EXIT:** salir.

En juego: se hace clic en una botella para seleccionarla y en otra para trasvasar; se puede re seleccionar la misma para deseleccionar. Teclas/botones: **R** o **Regresar** para deshacer, **Reiniciar** para volver al inicio del nivel, **Historial** y **MENÚ**. **Esc** guarda y vuelve al menú (en el menú, cierra el juego).

La ventana es de 1280×720, pero el diseño interno es 1920×1080, con conversión de coordenadas una sola vez en el ratón.

## 2. Cómo está hecho

```
Ratón / teclado
      ↓
Game (máquina de estados: Registro → Menú → Jugando / Historial)
      ↓
Reglas puras: Board, Bottle, GameSession, HistoryStore, ProfileStore...
      ↓
Archivos locales (./data)
      ↑
Dibujo: BoardRenderer, UIRenderer, TextRenderer, PourAnimation
```

| Capa | Dónde | Qué hace |
| :--- | :--- | :--- |
| Reglas y estado | `src/game/logic` | `Board` (botellas y trasvases), `Bottle` (pila de segmentos), `Level`/`LevelCatalog` (niveles), `GameSession` (movimientos, undo, guardado), `HistoryStore` (historial + partida en curso con checksum), `ProfileStore`/`Profile` (registro), `SaveGame` (formato de partida), `StarRating`, `StoragePaths`. No dependen de SDL, así que se testean sin pantalla. |
| Presentación y flujo | `src/game/render` + `src/game/game.cpp` | `BoardRenderer` dibuja botellas, líquido y resaltados; `UIRenderer` dibuja botones, campos de texto y estrellas; `TextRenderer` mide y dibuja texto; `PourAnimation` anima el trasvase. `Game` gestiona pantallas, entrada y transiciones. |
| Motor | `src/platform`, `src/logic/input`, `src/entities`, `src/core` | Ventana SDL3, renderer, eventos, gestión de texturas, input, entidades y colisiones. ImGui va vendido para herramientas de depuración, pero la app no lo usa en su flujo normal. |
| Build | CMake + `src/scripts/generator.py` | Compila el ejecutable `ADN_ENGINE`, los tests de lógica y el test de humo. El generador crea headers de rutas/IDs a partir de `assets/` y el build copia los assets junto al ejecutable. |

El repositorio **PuzzleCore** incluye la capa del motor ya adaptada al juego; **ADN Engine** es el repositorio origen de esa capa, en desarrollo activo. El juego funciona como "muestra vertical": demuestra que la base del motor alcanza para tener algo jugable.

**Tecnología:** C++17, CMake 3.30+ (el `CMakeLists.txt` exige 3.30; el documento de requisitos dice 3.20), SDL3 3.4.20 y SDL3_image. Licencia MIT. Probado en Linux x86_64; la ruta de Windows existe en el build pero no se ejecutó.

## 3. Guardados y datos

Todo vive en `./data` (relativo a donde se ejecuta el juego):

- `data/profiles/<nombre>.profile` — un archivo por jugador.
- `data/history/<nombre>.history` — historial de niveles completados y la partida en curso, en texto con checksum (FNV-1a) y validación estricta al cargar.
- `data/settings.txt` — perfil último abierto.

Si un archivo está corrupto, el juego lo avisa y no lo acepta en silencio; un historial corrupto se respalda antes de escribir de nuevo. Los movimientos y niveles nunca se guardan negativos o inválidos.

## 4. Cómo compilar y ejecutar

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j8
cd build && ./ADN_ENGINE
```

(`cd build` es importante: los assets se copian ahí y `data/` se crea relativo al directorio actual.)

Tests:

```sh
./build/puzzlecore_tests
ctest --test-dir build --output-on-failure
```

Hay tres blancos de build:

- `ADN_ENGINE` — el juego.
- `puzzlecore_tests` — solo lógica pura, sin SDL ni pantalla.
- `puzzlecore_smoke` — arranca la app real con el driver de video/audio "dummy" de SDL, navega por los menús y hace un clic real de trasvase en las botellas.

## 5. Estado verificado y qué falta

Estado actual: prototipo jugable de punta a punta, con 5 niveles hechos a mano.

Verificado en este entorno:

- Build limpio desde cero: correcto (g++ 16.2.1, CMake 4.5.1, SDL3 3.4.20), sin errores.
- Tests: 2/2 pasan — 22 casos, 279 comprobaciones, 0 fallos; incluye el smoke test de clic/trasvase.
- Ejecución: el juego corrió 10 segundos con video y audio dummy sin errores y siguió en el bucle principal (lo esperado, porque hay que cerrarlo a mano).

**Deliberadamente fuera de alcance:** el generador automático de niveles (requisitos RQF3–RQF8). El documento original pedía generar niveles a partir de una semilla (suma de ASCII del nombre × primo cercano, botellas = nivel/8 + 4, etc.) y validar que tienen solución; no está implementado. Los 5 niveles son hechos a mano, pero cumplen la misma estructura y reglas que usaría uno generado.

**Queda por hacer:** más niveles y el generador; probar/empaquetar Windows; mejoras de render (cámara, batching de dibujo); más pruebas de interfaz; documentación y package de releases.

## 6. Tres cosas que conviene saber si se pregunta por qué

- **¿Por qué un motor propio?** Es el objetivo del proyecto: aprender y probar una base 2D en C++ con SDL3 en vez de usar un motor comercial. PuzzleCore es el juego que demuestra que la base funciona.
- **¿Por qué solo 5 niveles?** Porque el generador estaba fuera de alcance en esta versión; los niveles hechos a mano son más fiables y muestran las reglas completas.
- **¿Por qué todo es local?** El requisito del proyecto es registro y progreso por perfiles locales, sin servidor ni red.

## 7. Diagramas de clases

Hay tres vistas en `docs/classes/`:

- `puzzlecore-class-diagrams.html` — las tres de una vez, para abrir en el navegador.
- `puzzlecore-classes-1-core.png` — `Game`, `GameSession`, `Board`, `Bottle`, `Level` y `LevelCatalog`.
- `puzzlecore-classes-2-persistence.png` — `HistoryStore`, `SaveGame`, `HistoryEntry`, `Profile`, `ProfileStore`, `StarRating` y `StoragePaths`.
- `puzzlecore-classes-3-app-rendering.png` — `ADN_ENGINE`, `Game`, `Input`, `TextRenderer`, `UIRenderer` y `BoardRenderer`.

Los diagramas son simplificados: muestran las relaciones principales, no todos los miembros de cada clase.