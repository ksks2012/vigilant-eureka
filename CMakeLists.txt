cmake_minimum_required(VERSION 3.10)
project(BingoConsoleGame VERSION 1.0.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable warning flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")

# Find required packages using pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_TTF REQUIRED SDL2_ttf)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/lib)

# Console version source files
set(CONSOLE_SOURCES
    src/console_main.cpp
    src/Game/BingoGame.cpp
    src/Game/BingoBoard.cpp
    src/Game/BingoCell.cpp
    src/Game/NumberDrawer.cpp
    src/Game/FloorManager.cpp
    src/Game/TurnManager.cpp
    src/Game/ScoreSystem.cpp
    src/Items/ScoreRelic.cpp
    src/Items/RelicManager.cpp
    src/Items/SimpleRelics.cpp
    src/Config/GameConfig.cpp
    src/Config/GameSaveManager.cpp
)

# Demo version source files
set(DEMO_SOURCES
    src/demo_main.cpp
    src/Game/BingoGame.cpp
    src/Game/BingoBoard.cpp
    src/Game/BingoCell.cpp
    src/Game/NumberDrawer.cpp
    src/Game/FloorManager.cpp
    src/Game/TurnManager.cpp
    src/Game/ScoreSystem.cpp
    src/Items/ScoreRelic.cpp
    src/Items/RelicManager.cpp
    src/Items/SimpleRelics.cpp
    src/Config/GameConfig.cpp
    src/Config/GameSaveManager.cpp
)

# Create console executable
add_executable(BingoConsole ${CONSOLE_SOURCES})

# Create demo executable
add_executable(BingoDemo ${DEMO_SOURCES})

# Simulator version source files
set(SIMULATOR_SOURCES
    src/simulator_main.cpp
    src/Simulator/BingoSimulator.cpp
    src/Game/BingoGame.cpp
    src/Game/BingoBoard.cpp
    src/Game/BingoCell.cpp
    src/Game/NumberDrawer.cpp
    src/Game/FloorManager.cpp
    src/Game/TurnManager.cpp
    src/Game/ScoreSystem.cpp
    src/Items/ScoreRelic.cpp
    src/Items/RelicManager.cpp
    src/Items/SimpleRelics.cpp
    src/Config/GameConfig.cpp
    src/Config/GameSaveManager.cpp
)

# Create simulator executable
add_executable(BingoSimulator ${SIMULATOR_SOURCES})

# Compiler-specific options
if(MSVC)
    target_compile_definitions(BingoConsole PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

# Build both versions
# Full SDL version (if SDL is available)
if(SDL2_FOUND AND SDL2_TTF_FOUND)
    # Include UI Framework
    add_subdirectory(extracted_libs/ui_framework)
    
    # Full SDL source files
    set(SDL_SOURCES
        src/main.cpp
        src/Game/BingoGame.cpp
        src/Game/BingoBoard.cpp
        src/Game/BingoCell.cpp
        src/Game/NumberDrawer.cpp
        src/Game/FloorManager.cpp
        src/Game/TurnManager.cpp
        src/Game/ScoreSystem.cpp
        src/Items/ScoreRelic.cpp
        src/Items/RelicManager.cpp
        src/Items/SimpleRelics.cpp
        src/UI/BingoUI.cpp
        src/UI/BingoEventHandler.cpp
        src/Config/GameConfig.cpp
        src/Config/GameSaveManager.cpp
    )
    
    # Create SDL executable (now using refactored architecture)
    add_executable(BingoSDL ${SDL_SOURCES})
    
    # Include SDL2 directories
    target_include_directories(BingoSDL PRIVATE ${SDL2_INCLUDE_DIRS} ${SDL2_TTF_INCLUDE_DIRS})
    target_include_directories(BingoSDL PRIVATE extracted_libs/ui_framework/include)
    
    # Link libraries
    target_link_libraries(BingoSDL 
        UIFramework
        ${SDL2_LIBRARIES}
        ${SDL2_TTF_LIBRARIES}
    )
    
    message(STATUS "SDL2 found - building both console and SDL versions")
else()
    message(STATUS "SDL2 not found - building console version only")
endif()
