# Falling Sand (C++20 / raylib)

![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)
![raylib](https://img.shields.io/badge/raylib-5.5-red.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)

A 2D **first-principles** falling sand and matter simulation built with C++20 and [raylib](https://www.raylib.com/).

Instead of hardcoded material recipes (such as `if (Water && Lava)`) or separate phase state machines, every behavior emerges from **three independent physical laws** operating on shared material constants and cell state: **Mechanics & Hydrostatic Pressure**, **Thermodynamics**, and **Combustion Chemistry**.

![Volcanic Island & Water Cycle Demo](docs/demo.gif)

## Physics Systems

### 1. Thermodynamics & Phase Transitions

- **Energy-conserving heat conduction:** Symmetric 4-way Fourier diffusion using volumetric heat capacity ($\rho \cdot c_p$) and material conductivity.
- **Temperature-driven phase changes:** Hysteresis-protected transitions (`Water ↔ Steam`, `Lava ↔ Stone`, `Obsidian → Lava`) that preserve thermal energy across transformations.
- **Natural water cycle:** Boiling water rises as steam, cools in upper air, and condenses back into falling rain.
- **Blackbody thermal glow:** Hot materials (`> 400 °C`) radiate from deep red to bright yellow-white dynamically via `Painter.hpp`.

### 2. Combustion Chemistry (Fire Triangle)

There is no `Fire` material type. Fire emerges whenever **Fuel**, **Ignition Temperature**, and an **Oxidizer (`Air`)** meet:

- Exothermic heat spreads fire organically across fuel through thermal conduction.
- Consumed oxygen spawns glowing hot smoke (`~950 °C`) that rises via convection and cools seamlessly into grey smoke.
- **Natural extinguishing:** Pouring **Sand** smothers fire by cutting off oxygen; pouring **Water** absorbs heat, boils into steam, and extinguishes flames with zero special-case code.

![Combustion: Sand Suffocation vs Water Extinguishing](docs/combustion.gif)

### 3. Mechanics, Buoyancy & Hydrostatic Pressure

- **Unified data-driven movement:** No `Phase` enum or `switch(type)`. Solids, powders, viscous liquids, and gases all emerge from `baseDensity`, `cohesion`, `friction`, `viscosity`, and `thermalExpansion`.
- **Thermal convection:** Effective density follows the Ideal Gas / thermal expansion law, making hot gases and warm fluids rise naturally.
- **Gauge hydrostatic pressure & Pascal propagation:** Computes vertical weight above atmosphere and propagates pressure horizontally through connected fluids for smooth, jitter-free leveling.
- **Sedimentation & Archimedes displacement:** Dense powders disperse when entering water and raise the water level as they settle.

![Hydrostatic Pressure, Sedimentation & Archimedes Rise](docs/fluids.gif)

## Controls

| Key / Mouse   | Action                                  |
| ------------- | --------------------------------------- |
| `1`           | Wood                                    |
| `2`           | Sand                                    |
| `3`           | Water                                   |
| `4`           | Lava                                    |
| `5`           | Stone                                   |
| `Q`           | Paint mode                              |
| `E`           | Heat / Torch mode (apply pure heat)     |
| `W` / `S`     | Increase / decrease sim speed (`1x–8x`) |
| `Space`       | Pause / resume simulation               |
| `Mouse Wheel` | Adjust brush radius                     |
| `Left Click`  | Apply active tool (Paint / Heat)        |
| `Right Click` | Erase (replace with Air)                |
| `ESC`         | Exit                                    |

## Architecture

- `src/Matter.hpp` — Material definitions split into `MechanicalProps`, `ThermalProps`, `ChemicalProps`, and color palettes
- `src/Cell.hpp` — Per-cell runtime state (`type`, `color`, `temp`, `fuel`, `life_frame`, `frame`)
- `src/Painter.hpp` — Temperature-driven blackbody thermal glow renderer
- `src/World.*` — Grid storage, pixel buffer, phase transformations, and fuel/heat helpers
- `src/Engine.*` — Independent physics passes: pressure field, unified movement, combustion, and heat diffusion
- `src/main.cpp` — Window setup, input/tool handling, sub-stepped simulation loop, and raylib rendering
- `tools/` — Headless physics verification tests (`physics_tests.cpp`) and automated GIF showcase bot (`gif_bot.cpp`, `make_gifs.py`)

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
