# Falling Sand (C++20 / raylib)

![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)
![raylib](https://img.shields.io/badge/raylib-5.5-red.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)

A 2D cellular automata-based falling sand and matter simulation built with C++20 and [raylib](https://www.raylib.com/).

![Falling Sand Demo](docs/demo.gif)

## Features (For Now)

- **Phase-based physics engine:** Solid, powder, liquid, and gas behaviors
- **Density system:** Heavier materials sink through lighter liquids and gases
- **Viscosity:** Dense liquids like lava flow more slowly
- **Lifetime & fading:** Steam particles gradually fade out and dissipate over time
- **Material reactions:**
  - Water → Lava: **Obsidian** + **Steam**
  - Lava → Water: **Stone** + **Steam**
- **Randomized color palettes** for natural-looking surface textures

## Controls

| Key / Mouse   | Action                 |
| ------------- | ---------------------- |
| `1`           | Sand                   |
| `2`           | Water                  |
| `3`           | Steam                  |
| `4`           | Stone                  |
| `5`           | Lava                   |
| `Left Click`  | Draw selected material |
| `Right Click` | Erase                  |
| `ESC`         | Exit                   |

## Architecture

- `src/Matter.hpp` — Material types, phases, and static physical property table
- `src/Cell.hpp` — Cell data structure and creation helper
- `src/World.*` — Grid and pixel buffer management
- `src/Engine.*` — Simulation loop, gravity, flow, and material reactions
- `src/main.cpp` — Window setup, input handling, and raylib render loop

## Build & Run

**Prerequisites:** CMake 3.20+, a C++20-compatible compiler, and Git (`raylib 5.5` is automatically downloaded via CMake `FetchContent`).

> **Note (Linux):** Ensure the required X11/OpenGL development packages are installed (see [raylib Linux dependencies](https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux)).

```bash
git clone https://github.com/celalgurlek0/falling-sand.git
cd falling-sand
cmake -B build
cmake --build build --config Release
```

Run:

```bash
# Windows (MSVC)
.\build\Release\falling_sand.exe

# Linux / macOS
./build/falling_sand
```

## License

This project is licensed under the [MIT License](LICENSE).
