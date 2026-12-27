
# DungeonForge

DungeonForge is a 2D dungeon exploration and combat game
developed in C++ using the raylib graphics library.

The project focuses on real-time game development,
object-oriented programming, modular architecture,
collision detection, enemy behavior, and resource management.

## Technology Stack

- C++17
- raylib
- CMake
- Git

## Planned Features

- Interactive main menu
- Dungeon exploration
- Player movement and sword combat
- Enemy AI and boss battles
- Collision detection
- Collectible items and health potions
- Multiple dungeon levels
- Score tracking
- Pixel-art graphics and sound effects

## Build and Run

### macOS

Install dependencies:

```bash
brew install cmake raylib
```

Configure and compile:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix raylib)"
cmake --build build
```

Launch the application:

```bash
./build/DungeonForge
```

## Development Status

Currently in development.
