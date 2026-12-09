# ADN engine
<p align="center"> 
    <img src="./assets/ADNengineBlack.svg" width="200" alt="Mi logo">
</p>

## 2D Game Engine
ADN engine is a C++ game engine, made for easy low level game development, packed with simple yet powerfull base tools 

## Current Status

The engine is currently in active development.

## Contributing

The project is still in an early stage.

Contributions, suggestions and bug reports are welcome.


## PuzzleCore game

The repository also contains the PuzzleCore liquid-sort game built on the
engine: local registration, five hand-authored levels (the level generator is
intentionally not implemented), checksummed history/profiles, undo/Regresar,
and the SDL3 UI/render layer.

Build and test:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j8
./build/puzzlecore_tests
```

Class documentation: `docs/classes/README.md` (one page per class).

## License

This project is licensed under the MIT License.