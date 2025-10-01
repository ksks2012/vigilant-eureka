cmake_minimum_required(VERSION 3.10)
project(BingoConsoleGame VERSION 1.0.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Console version source files
set(CONSOLE_SOURCES
    src/console_main.cpp
    src/Game/BingoGame.cpp
    src/Game/BingoBoard.cpp
    src/Game/BingoCell.cpp
    src/Game/NumberDrawer.cpp
    src/Game/ScoreSystem.cpp
    src/Items/ScoreEnhancer.cpp
    src/Items/EnhancerManager.cpp
    src/Items/SimpleEnhancers.cpp
)

# Demo version source files
set(DEMO_SOURCES
    src/demo_main.cpp
    src/Game/BingoGame.cpp
    src/Game/BingoBoard.cpp
    src/Game/BingoCell.cpp
    src/Game/NumberDrawer.cpp
    src/Game/ScoreSystem.cpp
    src/Items/ScoreEnhancer.cpp
    src/Items/EnhancerManager.cpp
    src/Items/SimpleEnhancers.cpp
)

# Create console executable
add_executable(BingoConsole ${CONSOLE_SOURCES})

# Create demo executable
add_executable(BingoDemo ${DEMO_SOURCES})

# Compiler-specific options
if(MSVC)
    target_compile_definitions(BingoConsole PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

# Build both versions
# Full SDL version (if SDL is available)
find_package(SDL2 QUIET)
find_package(SDL2_ttf QUIET)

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
        src/Game/ScoreSystem.cpp
        src/Items/ScoreEnhancer.cpp
        src/Items/EnhancerManager.cpp
        src/Items/SimpleEnhancers.cpp
        src/UI/BingoBoardUI.cpp
        src/UI/GameUI.cpp
    )
    
    # Create SDL executable
    add_executable(BingoSDL ${SDL_SOURCES})
    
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
