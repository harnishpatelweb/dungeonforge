cmake_minimum_required(VERSION 3.16)

project(DungeonForge VERSION 0.7.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(raylib REQUIRED)

add_executable(DungeonForge
    src/main.cpp
    src/Game.cpp
    src/UI.cpp
    src/MenuBackground.cpp
    src/FontManager.cpp
    src/Player.cpp
    src/Gameplay.cpp
    src/Dungeon.cpp
    src/LevelSelector.cpp
    src/Enemy.cpp
    src/CombatSystem.cpp
    src/Item.cpp
    src/ItemSystem.cpp
    src/InputManager.cpp
    src/ProgressManager.cpp
    src/AdventureState.cpp
)

target_include_directories(DungeonForge PRIVATE include)

target_link_libraries(DungeonForge PRIVATE raylib)

target_compile_options(DungeonForge PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
