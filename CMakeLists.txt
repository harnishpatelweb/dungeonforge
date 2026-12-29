cmake_minimum_required(VERSION 3.16)

project(DungeonForge VERSION 0.9.0 LANGUAGES CXX)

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
    src/HazardSystem.cpp
    src/Merchant.cpp
    src/MerchantUI.cpp
    src/FallenKing.cpp
    src/AudioManager.cpp
    src/ParticleSystem.cpp
    src/VisualEffects.cpp
    src/DisplayManager.cpp
    src/Preferences.cpp
)

target_include_directories(DungeonForge PRIVATE include)

target_link_libraries(DungeonForge PRIVATE raylib)

target_compile_options(DungeonForge PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)


# Automated dungeon layout validation
enable_testing()

add_executable(LevelValidation
    tests/LevelValidation.cpp
    src/Dungeon.cpp
    src/Item.cpp
    src/FontManager.cpp
)

target_include_directories(
    LevelValidation PRIVATE include
)

target_link_libraries(
    LevelValidation PRIVATE raylib
)

target_compile_options(
    LevelValidation PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(
    NAME DungeonLayoutValidation
    COMMAND LevelValidation
)


# Automated merchant transaction validation
add_executable(MerchantValidation
    tests/MerchantValidation.cpp
    src/Merchant.cpp
)

target_include_directories(
    MerchantValidation PRIVATE include
)

target_compile_options(
    MerchantValidation PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(
    NAME MerchantTransactionValidation
    COMMAND MerchantValidation
)


# Automated adventure checkpoint validation
add_executable(AdventureValidation
    tests/AdventureValidation.cpp
    src/AdventureState.cpp
)

target_include_directories(
    AdventureValidation PRIVATE include
)

target_compile_options(
    AdventureValidation PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(
    NAME AdventureCheckpointValidation
    COMMAND AdventureValidation
)


# Automated final boss validation
add_executable(BossValidation
    tests/BossValidation.cpp
)

target_include_directories(
    BossValidation PRIVATE include
)

target_compile_options(
    BossValidation PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(
    NAME BossCombatValidation
    COMMAND BossValidation
)


# Automated settings persistence validation
add_executable(PreferencesValidation
    tests/PreferencesValidation.cpp
    src/Preferences.cpp
)

target_include_directories(
    PreferencesValidation PRIVATE include
)

target_compile_options(
    PreferencesValidation PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(
    NAME PreferencesPersistenceValidation
    COMMAND PreferencesValidation
)


# Automated responsive input validation
add_executable(InputValidation
    tests/InputValidation.cpp
)

target_include_directories(
    InputValidation PRIVATE include
)

target_link_libraries(
    InputValidation PRIVATE raylib
)

target_compile_options(
    InputValidation PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(
    NAME ResponsiveInputValidation
    COMMAND InputValidation
)


# Automated campaign progression validation
add_executable(ProgressValidation
    tests/ProgressValidation.cpp
    src/ProgressManager.cpp
)

target_include_directories(
    ProgressValidation PRIVATE include
)

target_compile_options(
    ProgressValidation PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(
    NAME CampaignProgressionValidation
    COMMAND ProgressValidation
)
