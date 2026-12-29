
<div align="center">

# DUNGEONFORGE

### Explore. Survive. Conquer.

A dark fantasy 2D dungeon crawler and real-time combat game built with modern C++ and raylib.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus)
![raylib](https://img.shields.io/badge/raylib-6.2-black?style=for-the-badge)
![CMake](https://img.shields.io/badge/CMake-Build_System-064F8C?style=for-the-badge&logo=cmake)
![Version](https://img.shields.io/badge/Version-1.0.0-gold?style=for-the-badge)
![Tests](https://img.shields.io/badge/Test_Suites-7_Passing-success?style=for-the-badge)
![Platform](https://img.shields.io/badge/Tested_on-macOS-lightgrey?style=for-the-badge&logo=apple)

<img src="screenshots/main-menu.png" width="100%" alt="DungeonForge Main Menu">

</div>

---

## Table of Contents

- [Project Overview](#project-overview)
- [Key Features](#key-features)
- [Gameplay Showcase](#gameplay-showcase)
- [Campaign](#campaign)
- [Gameplay Mechanics](#gameplay-mechanics)
- [Combat System](#combat-system)
- [Enemy AI and Pathfinding](#enemy-ai-and-pathfinding)
- [Final Boss](#final-boss)
- [Merchant and Equipment System](#merchant-and-equipment-system)
- [Environmental Hazards](#environmental-hazards)
- [Progression and Persistence](#progression-and-persistence)
- [Controls](#controls)
- [Responsive Rendering](#responsive-rendering)
- [Audio and Visual Effects](#audio-and-visual-effects)
- [Software Architecture](#software-architecture)
- [Project Structure](#project-structure)
- [Technology Stack](#technology-stack)
- [Installation and Build](#installation-and-build)
- [Automated Testing](#automated-testing)
- [Performance and Optimization](#performance-and-optimization)
- [Engineering Challenges](#engineering-challenges)
- [Future Development](#future-development)
- [License and Attribution](#license-and-attribution)
- [Author](#author)

---

## Project Overview

DungeonForge is a dark fantasy dungeon exploration and real-time combat game developed in C++17 using the raylib multimedia library.

Players take control of a knight descending through eight increasingly challenging dungeon chambers, defeating hostile enemies, collecting treasure, purchasing equipment, surviving environmental hazards, and ultimately confronting the Fallen King.

The game combines interactive gameplay with object-oriented software architecture, graph-based pathfinding, persistent campaign progression, resource management, responsive interfaces, and automated software validation.

DungeonForge was developed as a comprehensive software engineering and game development portfolio project, with particular emphasis on modularity, maintainability, algorithmic problem-solving, and incremental development.

Rather than concentrating exclusively on gameplay, the project explores the engineering challenges involved in building a complete interactive application, including rendering, input abstraction, artificial intelligence, state management, data persistence, and regression testing.

---

## Key Features

| System | Implementation |
|---|---|
| Campaign | Eight individually designed dungeon chambers |
| Combat | Real-time sword attacks and collision detection |
| Enemy AI | BFS-based obstacle-aware pathfinding |
| Final Boss | Three-phase boss encounter with 600 HP |
| Economy | Collectible gold and merchant transactions |
| Equipment | Weapon, armor, vitality, and movement upgrades |
| Environmental Hazards | Poison, ice, darkness, and advanced dungeon threats |
| Progression | Sequential chamber unlocking and completion tracking |
| Persistence | Local campaign progression and preference files |
| Display | Responsive scaling and fullscreen transitions |
| Input | Keyboard, mouse, virtual joystick, and touch-oriented controls |
| Audio | Procedurally generated music and sound effects |
| Visual Effects | Particles, camera shake, sword trails, and animated transitions |
| Settings | Persistent audio, display, and control preferences |
| Testing | Seven automated validation suites |

---

## Gameplay Showcase

### Dungeon Exploration

<table>
<tr>
<td width="50%">
<img src="screenshots/level-01-forgotten-dungeon.png" width="100%" alt="Forgotten Dungeon">
<p align="center"><b>The Forgotten Dungeon</b></p>
</td>
<td width="50%">
<img src="screenshots/level-03-forsaken-prison.png" width="100%" alt="Forsaken Prison">
<p align="center"><b>The Forsaken Prison</b></p>
</td>
</tr>
<tr>
<td width="50%">
<img src="screenshots/level-04-venomous-caverns.png" width="100%" alt="Venomous Caverns">
<p align="center"><b>The Venomous Caverns</b></p>
</td>
<td width="50%">
<img src="screenshots/level-06-shadow-labyrinth.png" width="100%" alt="Shadow Labyrinth">
<p align="center"><b>The Shadow Labyrinth</b></p>
</td>
</tr>
</table>

### Advanced Combat and Final Boss

<table>
<tr>
<td width="50%">
<img src="screenshots/level-07-infernal-sanctum.png" width="100%" alt="Infernal Sanctum">
<p align="center"><b>The Infernal Sanctum</b></p>
</td>
<td width="50%">
<img src="screenshots/level-08-fallen-king.png" width="100%" alt="The Fallen King">
<p align="center"><b>The Fallen King's Throne</b></p>
</td>
</tr>
</table>

### Campaign Progression and Merchant

<table>
<tr>
<td width="50%">
<img src="screenshots/chamber-selection.png" width="100%" alt="Chamber Selection">
<p align="center"><b>Interactive Chamber Selection</b></p>
</td>
<td width="50%">
<img src="screenshots/merchant-shop.png" width="100%" alt="Merchant Shop">
<p align="center"><b>Merchant and Equipment Upgrades</b></p>
</td>
</tr>
</table>

### Settings and Mobile Controls

<table>
<tr>
<td width="50%">
<img src="screenshots/settings.png" width="100%" alt="Settings">
<p align="center"><b>Persistent Game Settings</b></p>
</td>
<td width="50%">
<img src="screenshots/mobile-controls.png" width="100%" alt="Mobile Controls">
<p align="center"><b>Mobile Control Simulation</b></p>
</td>
</tr>
</table>

### Defeat and Victory

<table>
<tr>
<td width="50%">
<img src="screenshots/game-over.png" width="100%" alt="Game Over">
<p align="center"><b>Checkpoint Recovery</b></p>
</td>
<td width="50%">
<img src="screenshots/victory.png" width="100%" alt="Victory">
<p align="center"><b>Campaign Victory</b></p>
</td>
</tr>
</table>

---

## Campaign

DungeonForge features eight individually designed chambers, each introducing different environments, enemy arrangements, obstacles, and gameplay challenges.

| Chamber | Name | Gameplay Focus |
|---|---|---|
| 01 | The Forgotten Dungeon | Introduction to movement and combat |
| 02 | The Hollow Crypt | Enemy encounters and exploration |
| 03 | The Forsaken Prison | Obstacle navigation and combat |
| 04 | The Venomous Caverns | Poison hazards and strategic positioning |
| 05 | The Frozen Catacombs | Ice and movement challenges |
| 06 | The Shadow Labyrinth | Darkness and limited visibility |
| 07 | The Infernal Sanctum | Advanced combat and survival |
| 08 | The Fallen King's Throne | Multi-phase final boss encounter |

Chambers unlock sequentially through successful completion.

Previously unlocked chambers can be selected through the interactive chamber selection interface, while locked chambers remain inaccessible until their progression requirements have been satisfied.

---

## Gameplay Mechanics

### Core Gameplay Loop

1. Enter a dungeon chamber.
2. Explore the environment.
3. Navigate obstacles and environmental hazards.
4. Defeat hostile enemies.
5. Collect gold, health potions, and treasure.
6. Obtain the dungeon key.
7. Walk through the unlocked exit.
8. Visit the merchant or proceed directly to the next chamber.
9. Continue until the Fallen King is defeated.

### Gameplay Flow

```mermaid
flowchart TD
    A[Main Menu] --> B[Enter Dungeon]
    B --> C[Explore Chamber]
    C --> D[Combat and Collectibles]
    D --> E{Player Alive?}
    E -->|No| F[Game Over]
    F --> G[Retry Chamber]
    G --> B
    E -->|Yes| H{Enemies Defeated and Key Collected?}
    H -->|No| C
    H -->|Yes| I[Unlock Exit]
    I --> J[Level Complete]
    J --> K{Final Chamber?}
    K -->|Yes| L[Victory]
    K -->|No| M{Visit Merchant?}
    M -->|Yes| N[Purchase Equipment]
    M -->|No| O[Next Chamber]
    N --> O
    O --> B
```

### Collectible Items

Players encounter several collectible item types throughout the campaign:

- Gold coins.
- Health potions.
- Treasure chests.
- Dungeon keys.

Gold contributes to the merchant economy, while health potions support survival during combat.

Dungeon keys unlock chamber exits once the required enemies have been defeated.

---

## Combat System

The combat architecture separates player behavior, enemy behavior, damage processing, and visual feedback.

### Combat Features

- Directional player movement.
- Real-time sword attacks.
- Attack animations and sword trails.
- Attack range and collision checks.
- Enemy health and damage processing.
- Attack cooldowns.
- Equipment-dependent damage and protection.
- Enemy defeat rewards.
- Combat particles and sound effects.
- Camera shake.
- Health restoration and collectible items.

Combat updates use frame delta time to reduce dependence on rendering speed.

### Player Attributes

| Attribute | Default Value |
|---|---:|
| Maximum Health | 100 HP |
| Movement Speed | 220 |
| Sword Attack Damage | 20 |
| Starting Gold | 0 |
| Health Potion Restoration | 25 HP |
| Coin Pickup Value | 5 Gold |
| Treasure Chest Reward | 25 Gold |

Player attributes can be enhanced through merchant equipment purchases.

---

## Enemy AI and Pathfinding

DungeonForge implements Breadth-First Search (BFS) to support enemy navigation through dungeon environments.

BFS explores neighboring positions in increasing distance from the starting position, allowing enemies to search for routes around obstacles rather than relying exclusively on direct movement toward the player.

For an unweighted graph, BFS finds shortest paths in terms of the number of traversed edges.

### Pathfinding Process

```mermaid
flowchart TD
    A[Enemy Position] --> B[Determine Player Position]
    B --> C[Convert Positions to Grid Coordinates]
    C --> D[Initialize BFS Queue]
    D --> E[Explore Neighboring Positions]
    E --> F{Valid and Unvisited?}
    F -->|No| E
    F -->|Yes| G[Record Position and Parent]
    G --> H{Target Reached?}
    H -->|No| E
    H -->|Yes| I[Reconstruct Path]
    I --> J[Follow Navigation Path]
```

### Algorithmic Concepts

- Grid-based navigation.
- Queue-based graph traversal.
- Visited-position tracking.
- Obstacle-aware movement.
- Path reconstruction.
- Periodic path recalculation.
- Enemy pursuit.
- Attack behavior.

### Complexity Analysis

For a graph containing V vertices and E edges:

| Complexity | Value |
|---|---|
| Time Complexity | O(V + E) |
| Space Complexity | O(V) |

Pathfinding is integrated into the enemy behavior system and recalculated periodically rather than unnecessarily on every rendered frame.

This demonstrates the practical application of graph traversal and data structures within a real-time interactive environment.

---

## Final Boss

The Fallen King serves as the final challenge of DungeonForge.

The boss begins with 600 health and progresses through three combat phases as its remaining health decreases.

### Boss Mechanics

- Three-stage combat progression.
- Increasing movement speed.
- Increasing attack damage.
- Expanding attack radius.
- Decreasing recovery periods.
- Visual combat feedback.
- Dedicated boss health interface.
- Boss-specific background music.
- Final boss gold reward.

Players can use previously purchased equipment and healing items to improve their chances of survival.

The merchant remains accessible during gameplay, allowing players to spend collected gold without being required to complete the current chamber first.

Defeating the Fallen King and completing the final chamber unlocks the animated victory interface.

---

## Merchant and Equipment System

The merchant provides an upgrade economy using gold earned through combat, treasure, and collectible items.

### Available Equipment

| Item | Purpose |
|---|---|
| Health Potion | Restores player health |
| Greater Healing | Provides increased health restoration |
| Steel Sword | Increases attack damage |
| Enchanted Sword | Provides advanced attack damage |
| Reinforced Armor | Improves damage protection |
| Legendary Armor | Provides advanced protection |
| Vitality | Increases maximum health |
| Swift Boots | Improves movement speed |

### Transaction Validation

The merchant transaction system validates:

- Available gold.
- Equipment ownership.
- Campaign progression requirements.
- Maximum health restrictions.
- Duplicate purchases.
- Equipment tier restrictions.
- Equipment downgrades.

Players can access the merchant during gameplay or after completing a chamber.

Merchant visits are optional. Players may continue directly to the next chamber without purchasing equipment.

Health, remaining gold, and equipment are carried forward during normal sequential campaign progression.

---

## Environmental Hazards

DungeonForge introduces environmental mechanics throughout its campaign to create distinct gameplay challenges.

### Hazard Types

- Poison-based environmental damage.
- Ice-based movement effects.
- Darkness and restricted visibility.
- Advanced chamber-specific threats.

Environmental hazards are managed independently from enemy combat, allowing dungeon-specific mechanics to be integrated without tightly coupling them to player or enemy implementations.

The hazard system contributes to increasing campaign difficulty while encouraging movement, positioning, and resource management.

---

## Progression and Persistence

DungeonForge separates persistent campaign progression from the current adventure checkpoint.

### Campaign Progression

The progression system manages:

- Highest unlocked chamber.
- Highest completed chamber.
- Sequential chamber unlocking.
- Previously completed chamber replay.
- Explicit campaign resets.
- Save-file validation.
- Legacy progression migration.

### Adventure Checkpoints

The adventure state tracks the starting conditions of each chamber:

- Starting health.
- Starting gold.
- Starting equipment.
- Current chamber.

Retrying a chamber restores its starting checkpoint.

Starting a New Adventure resets the campaign to Level 1, locks later chambers, clears completion records, and resets equipment and gold.

### Restart Behavior

| Action | Behavior |
|---|---|
| Retry Chamber | Restores the current chamber checkpoint |
| Restart Level | Restarts the current chamber |
| New Adventure | Resets the complete campaign |
| Select Chamber | Starts a fresh run in an unlocked chamber |
| Resume Game | Continues the currently paused adventure |

### Local Storage

On macOS, progression and settings are stored separately:

```text
~/.dungeonforge/
├── progress.dat
└── settings.dat
```

The persistence system uses temporary-file writes and replacement to reduce the risk of partially written save files.

Invalid or inconsistent save data is rejected.

Personal audio, display, and control settings are preserved when starting a new adventure.

The persistent campaign file stores chamber progression rather than a complete mid-combat snapshot.

---

## Controls

### Desktop Controls

| Input | Action |
|---|---|
| W / A / S / D | Move |
| Arrow Keys | Move |
| Space | Sword attack |
| E | Interact |
| B | Open merchant |
| Escape | Pause or return |
| Enter | Confirm or continue |
| F2 | Toggle virtual mobile controls |
| F3 | Toggle FPS display |
| F11 | Toggle fullscreen |

On macOS, function-key shortcuts may require the Fn key.

Fullscreen and mobile controls can also be enabled directly through the Settings interface.

### Mobile-Oriented Controls

DungeonForge includes a touch-oriented input architecture featuring:

- Virtual analog joystick.
- Attack button.
- Interaction button.
- Pause button.
- Joystick dead-zone handling.
- Analog movement magnitude.
- Diagonal movement normalization.
- Touch coordinate conversion.
- Multi-touch input handling.
- Desktop mouse simulation.

Mobile controls can be enabled and disabled without restarting the application.

The mobile control interface has been tested through desktop simulation. Native Android and iOS builds have not yet been packaged or validated on physical mobile devices.

### In-Game Settings

Settings can be accessed from both the main menu and the in-game pause menu.

Available preferences include:

- Master volume.
- Music volume.
- Sound effects volume.
- Screen shake.
- FPS display.
- Animated background.
- Fullscreen mode.
- Mobile controls.
- Restore defaults.

Players can adjust settings and resume gameplay without restarting their current adventure.

---

## Responsive Rendering

DungeonForge uses a fixed internal rendering resolution of 1280 x 720 pixels.

The DisplayManager renders the game to a texture and scales the result to fit the available window while preserving its 16:9 aspect ratio.

### Rendering Features

- Resizable desktop window.
- Aspect-ratio-preserving rendering.
- Centered viewport.
- Mouse coordinate scaling.
- Touch coordinate conversion.
- Fullscreen switching.
- Fade transitions during display changes.

### Rendering Pipeline

```mermaid
flowchart LR
    A[Game State] --> B[Internal 1280 x 720 Render Texture]
    B --> C[Calculate Display Scale]
    C --> D[Calculate Centered Viewport]
    D --> E[Render to Physical Display]
    F[Mouse or Touch Input] --> G[Coordinate Conversion]
    G --> A
```

The internal game coordinate system remains independent of the physical window dimensions.

This allows existing dungeon layouts, menus, and gameplay systems to remain consistent across different display sizes.

---

## Audio and Visual Effects

DungeonForge includes original procedurally generated audio assets created using Python.

### Audio System

The audio system manages:

- Main menu music.
- Dungeon background music.
- Boss battle music.
- Sword attacks.
- Combat impacts.
- Enemy defeat sounds.
- Healing sounds.
- Coin collection.
- Merchant transactions.
- Dungeon unlocking.
- Victory and defeat sounds.
- Independent volume controls.

### Visual Effects

- Animated torches.
- Dungeon lighting.
- Environmental effects.
- Combat particles.
- Sword trails.
- Screen shake.
- Chamber transitions.
- Fullscreen fade transitions.
- Animated victory presentation.

Audio and visual effects are organized into dedicated management systems to separate presentation responsibilities from core gameplay logic.

---

## Software Architecture

DungeonForge uses a modular object-oriented architecture with responsibilities divided across gameplay, rendering, input, combat, progression, audio, and interface systems.

### High-Level Architecture

```mermaid
flowchart TD
    A[Application Entry Point] --> B[Game Controller]

    B --> C[Game State Management]
    B --> D[Gameplay]
    B --> E[Display Manager]
    B --> F[Input Manager]
    B --> G[Audio Manager]
    B --> H[Preferences]

    D --> I[Player]
    D --> J[Dungeon]
    D --> K[Combat System]
    D --> L[Item System]
    D --> M[Hazard System]
    D --> N[Merchant]
    D --> O[Adventure State]
    D --> P[Progress Manager]

    K --> Q[Enemy AI]
    K --> R[Fallen King]
    Q --> S[BFS Pathfinding]

    D --> T[Particle System]
    D --> U[Visual Effects]
```

### Major Components

| Component | Responsibility |
|---|---|
| Game | Main application loop and state transitions |
| Gameplay | Coordinates gameplay systems |
| Player | Movement, health, attacks, and equipment |
| Dungeon | Chamber layouts, obstacles, and exits |
| Enemy | Enemy behavior and navigation |
| CombatSystem | Combat interactions and rewards |
| FallenKing | Final boss behavior |
| BossRules | Boss combat configuration and phase rules |
| ItemSystem | Collectibles, potions, treasure, and keys |
| HazardSystem | Environmental threats |
| Merchant | Purchase validation and equipment transactions |
| MerchantUI | Merchant interface |
| Equipment | Player equipment and attribute calculations |
| AdventureState | Chamber checkpoints |
| ProgressManager | Persistent campaign progression |
| DisplayManager | Responsive rendering and fullscreen |
| InputManager | Keyboard, mouse, and touch-oriented input |
| InputMath | Coordinate conversion and joystick mathematics |
| AudioManager | Audio playback and resource management |
| ParticleSystem | Combat and collectible visual effects |
| VisualEffects | Camera effects and transitions |
| Preferences | Persistent application settings |
| LevelSelector | Chamber selection interface |
| FontManager | Font loading and text rendering |
| MenuBackground | Animated menu presentation |
| UI | Reusable interface components |

### Architecture Principles

- Separation of concerns.
- Encapsulation.
- Modular system design.
- Reusable components.
- Centralized configuration.
- Independent gameplay and presentation responsibilities.
- Defensive validation.
- Testable business logic.
- Incremental development.

---

## Project Structure

```text
dungeonforge/
│
├── assets/
│   ├── audio/
│   │   ├── music/
│   │   ├── sfx/
│   │   └── README.md
│   └── fonts/
│
├── include/
│   ├── AdventureState.h
│   ├── AudioManager.h
│   ├── BossRules.h
│   ├── CombatSystem.h
│   ├── Config.h
│   ├── DisplayManager.h
│   ├── Dungeon.h
│   ├── Enemy.h
│   ├── Equipment.h
│   ├── FallenKing.h
│   ├── FontManager.h
│   ├── Game.h
│   ├── GameState.h
│   ├── Gameplay.h
│   ├── HazardSystem.h
│   ├── InputManager.h
│   ├── InputMath.h
│   ├── Item.h
│   ├── ItemSystem.h
│   ├── LevelData.h
│   ├── LevelSelector.h
│   ├── MenuBackground.h
│   ├── Merchant.h
│   ├── MerchantUI.h
│   ├── ParticleSystem.h
│   ├── Player.h
│   ├── Preferences.h
│   ├── ProgressManager.h
│   ├── SpawnData.h
│   ├── Theme.h
│   ├── UI.h
│   └── VisualEffects.h
│
├── src/
│   ├── main.cpp
│   ├── AdventureState.cpp
│   ├── AudioManager.cpp
│   ├── CombatSystem.cpp
│   ├── DisplayManager.cpp
│   ├── Dungeon.cpp
│   ├── Enemy.cpp
│   ├── FallenKing.cpp
│   ├── FontManager.cpp
│   ├── Game.cpp
│   ├── Gameplay.cpp
│   ├── HazardSystem.cpp
│   ├── InputManager.cpp
│   ├── Item.cpp
│   ├── ItemSystem.cpp
│   ├── LevelSelector.cpp
│   ├── MenuBackground.cpp
│   ├── Merchant.cpp
│   ├── MerchantUI.cpp
│   ├── ParticleSystem.cpp
│   ├── Player.cpp
│   ├── Preferences.cpp
│   ├── ProgressManager.cpp
│   ├── UI.cpp
│   └── VisualEffects.cpp
│
├── tests/
│   ├── AdventureValidation.cpp
│   ├── BossValidation.cpp
│   ├── InputValidation.cpp
│   ├── LevelValidation.cpp
│   ├── MerchantValidation.cpp
│   ├── PreferencesValidation.cpp
│   └── ProgressValidation.cpp
│
├── screenshots/
│   └── Gameplay and interface screenshots
│
├── tools/
│   └── generate_audio.py
│
├── CMakeLists.txt
├── .gitignore
└── README.md
```

---

## Technology Stack

| Technology | Purpose |
|---|---|
| C++17 | Core application and gameplay logic |
| raylib 6.2 | Graphics, audio, windowing, and input |
| CMake | Build configuration |
| CTest | Automated test execution |
| Python | Procedural audio generation |
| Git | Version control |
| GitHub | Source code hosting and project documentation |
| macOS | Primary development and validation platform |

### Computer Science Concepts

DungeonForge demonstrates the practical application of:

- Object-oriented programming.
- Encapsulation and modular design.
- Finite game-state management.
- Breadth-first search.
- Graph traversal.
- Queue-based algorithms.
- Collision detection.
- Vector mathematics.
- Coordinate transformations.
- Resource lifecycle management.
- File persistence.
- Defensive input validation.
- Automated regression testing.
- Real-time application development.
- Software architecture.

---

## Installation and Build

### Requirements

- C++17-compatible compiler.
- CMake 3.16 or newer.
- raylib 6.2.
- Git.

### macOS

Install the required dependencies using Homebrew:

```bash
brew install cmake raylib
```

Clone the repository:

```bash
git clone https://github.com/vidhipatel2327/dungeonforge.git
cd dungeonforge
```

### Release Build

Configure the optimized Release build:

```bash
cmake -S . -B build-release \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH="$(brew --prefix raylib)"
```

Compile the application:

```bash
cmake --build build-release --parallel 4
```

Launch DungeonForge:

```bash
./build-release/DungeonForge
```

### Development Build

```bash
cmake -S . -B build \
    -DCMAKE_PREFIX_PATH="$(brew --prefix raylib)"

cmake --build build

./build/DungeonForge
```

Run the application from the repository root so that the bundled audio and font assets can be located correctly.

Other desktop platforms may require additional dependency or build configuration. The current release has been validated on macOS.

---

## Automated Testing

DungeonForge includes seven automated validation programs registered with CTest.

### Test Suites

| Test Suite | Validation |
|---|---|
| DungeonLayoutValidation | Chamber layouts, player spawns, enemy spawns, and item positions |
| MerchantTransactionValidation | Purchases, upgrades, and transaction restrictions |
| AdventureCheckpointValidation | Health, gold, and equipment checkpoints |
| BossCombatValidation | Boss health, damage, and phase boundaries |
| PreferencesPersistenceValidation | Settings storage, defaults, and migration |
| ResponsiveInputValidation | Scaling, coordinates, and joystick mathematics |
| CampaignProgressionValidation | Unlocking, completion, reset, and save validation |

### Run All Tests

```bash
ctest --test-dir build-release --output-on-failure
```

### Run Individual Tests

```bash
./build-release/LevelValidation
./build-release/MerchantValidation
./build-release/AdventureValidation
./build-release/BossValidation
./build-release/PreferencesValidation
./build-release/InputValidation
./build-release/ProgressValidation
```

### Verified Test Results

```text
DungeonLayoutValidation ............... Passed
MerchantTransactionValidation ......... Passed
AdventureCheckpointValidation ......... Passed
BossCombatValidation .................. Passed
PreferencesPersistenceValidation ...... Passed
ResponsiveInputValidation ............. Passed
CampaignProgressionValidation .......... Passed

100% tests passed
0 tests failed out of 7
```

The campaign progression validation uses an isolated temporary directory to avoid modifying the player's actual saved campaign.

Automated validation is complemented by manual gameplay and interface testing.

### Validation Coverage

- Player and enemy spawn validity.
- Collectible placement.
- Equipment upgrade restrictions.
- Health restoration limits.
- Merchant affordability.
- Adventure checkpoint preservation.
- Boss phase transitions.
- Boss damage and health boundaries.
- Settings persistence.
- Legacy settings migration.
- Responsive viewport calculations.
- Joystick dead zones.
- Analog movement normalization.
- Sequential chamber unlocking.
- Complete campaign reset.
- Corrupted save-file rejection.

---

## Performance and Optimization

DungeonForge targets 60 frames per second.

Initial manual observations on an Apple Silicon Mac showed approximately 58-59 FPS in the settings interface and first dungeon chamber.

### Performance-Oriented Implementation

- Release-mode compiler optimization.
- Delta-time-based gameplay updates.
- Frame-time clamping.
- Periodic enemy pathfinding.
- Managed particle storage.
- Fixed-resolution rendering.
- Centralized audio resources.
- Centralized display management.
- Controlled fullscreen transitions.
- Modular update and rendering responsibilities.

Performance varies depending on hardware, display configuration, and gameplay conditions.

---

## Engineering Challenges

### Enemy Navigation

Implemented BFS-based navigation to support enemy pursuit around dungeon obstacles.

The navigation system demonstrates how graph traversal algorithms can be applied to real-time enemy behavior.

### Persistent Campaign Progression

Separated campaign unlock records from adventure checkpoints to support replay, recovery, and explicit campaign resets without accidentally deleting saved progression during normal application startup.

### Merchant Transactions

Implemented transaction validation to prevent invalid purchases, duplicate upgrades, equipment downgrades, and purchases that exceed available gold.

### Responsive Interfaces

Separated physical display dimensions from logical game coordinates to preserve visual proportions and input alignment across different window sizes.

### Mobile Input Architecture

Abstracted movement and gameplay input to support keyboard controls, virtual joystick movement, touch-oriented action buttons, and desktop mouse simulation.

### Fullscreen Transitions

Centralized fullscreen switching and introduced fade transitions to reduce visible display-switching artifacts.

### Save-File Reliability

Implemented progression validation and temporary-file replacement to reduce the risk of inconsistent or partially written save files.

### Regression Prevention

Created dedicated automated validation programs for critical gameplay, combat, merchant, input, and persistence systems.

### Incremental Development

Developed the project through structured implementation phases, using Git commits to preserve major milestones and maintain a traceable development history.

---

## Future Development

Potential future enhancements include:

- Native Android builds.
- Native iOS builds.
- Physical touchscreen testing.
- App Store and Google Play packaging.
- Additional dungeon campaigns.
- Additional enemy types.
- Additional boss encounters.
- Gamepad support.
- Expanded accessibility options.
- Additional equipment and progression systems.
- Further performance profiling.
- Additional gameplay and visual enhancements.

These features are not claimed as part of the current desktop release.

---

## License and Attribution

### Project Source Code

The DungeonForge source code is publicly available for portfolio viewing and evaluation.

No general open-source license has been granted for the project's original source code at this time.

### Third-Party Libraries

- [raylib](https://www.raylib.com/)
- [CMake](https://cmake.org/)

Third-party components remain subject to their respective licenses.

### Fonts

DungeonForge uses the Cinzel and Lato font families.

The original font license files are preserved in the repository:

- [Cinzel License](assets/fonts/Cinzel-LICENSE.txt)
- [Lato License](assets/fonts/Lato-LICENSE.txt)

### Audio Assets

Music and sound effects were procedurally generated for DungeonForge using Python's standard library.

No third-party recordings, commercial soundtracks, or external audio samples are included.

See the [Audio Documentation](assets/audio/README.md) for additional information.

Regenerate the audio assets with:

```bash
python3 tools/generate_audio.py
```

---

<div align="center">

# DUNGEONFORGE

### Explore. Survive. Conquer.

Eight Chambers. One Knight. One Final Battle.

**Built with C++ and raylib.**

![C++](https://img.shields.io/badge/Built_with-C%2B%2B-00599C?style=flat-square&logo=cplusplus)
![Version](https://img.shields.io/badge/Release-v1.0.0-gold?style=flat-square)

</div>
