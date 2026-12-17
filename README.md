# Falling Sand Simulation

![Showcase](docs/images/showcase.gif)

A simple cellular automaton sandbox program written in C++ using Raylib. Follows simple rules to simulate gravity, density and material interactions between pixels on a grid.

**Writeup:** https://ostee935.github.io/FallingSandCapstone/

## Controls
- Left click: paint selected material
- Right click: erase
- Side panel: choose a material and brush size

## Building (Windows, g++)
Requires [raylib](https://www.raylib.com/) and a MinGW-w64 g++ (the raylib installer includes both).

    g++ src/main.cpp src/materials.cpp src/simulation.cpp -o FallingSandCapstone.exe ^
        -Isrc -I<raylib>/src -L<raylib>/src -lraylib -lopengl32 -lgdi32 -lwinmm

Replace `<raylib>` with your raylib install folder (for example `C:/raylib/raylib`).
List every `.cpp` file in `src/`.

## Project structure
- `main.cpp`: window, input, UI, main loop
- `grid.h`: cell storage
- `materials.*`: material table (colors, flags, densities)
- `simulation.*`: update rules