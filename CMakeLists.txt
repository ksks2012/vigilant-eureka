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

# Common source files used by multiple executables
set(COMMON_GAME_SOURCES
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
    src/Items/TriggerSystem.cpp
    src/Items/CardManager.cpp
    src/Items/EnhancedRelicManager.cpp
    src/Config/GameConfig.cpp
    src/Config/GameSaveManager.cpp
)

# Create executables using common sources
add_executable(BingoConsole src/console_main.cpp ${COMMON_GAME_SOURCES})
add_executable(BingoDemo src/demo_main.cpp ${COMMON_GAME_SOURCES})
add_executable(BingoSimulator src/simulator_main.cpp src/Simulator/BingoSimulator.cpp ${COMMON_GAME_SOURCES})

# Testing executables
add_executable(testing_json_turn_effects testing/testing_json_turn_effects.cpp ${COMMON_GAME_SOURCES})
add_executable(testing_permanent_effects testing/testing_permanent_effects.cpp ${COMMON_GAME_SOURCES})
add_executable(testing_floor_manager_json testing/testing_floor_manager_json.cpp ${COMMON_GAME_SOURCES})

# Config checker test
add_executable(config_checker_test src/config_checker_test.cpp src/Config/ConfigChecker.cpp)

# UI config test
add_executable(ui_config_test src/ui_config_test.cpp src/Config/GameConfig.cpp)

# UI render test (SDL-based test for BingoCell and history rendering) - same config as EnhancedBingoSDL
add_executable(ui_render_test src/ui_render_test.cpp 
    ${COMMON_GAME_SOURCES} 
    ${SDL_UI_SOURCES}
    src/Items/TriggerSystem.cpp
    src/Items/CardManager.cpp
    src/Items/EnhancedRelicManager.cpp
    src/Game/EnhancedBingoGame.cpp
)
target_include_directories(ui_render_test PRIVATE 
    ${SDL2_INCLUDE_DIRS} 
    ${SDL2_TTF_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/extracted_libs/ui_framework/include
)
target_link_libraries(ui_render_test 
    ${SDL2_LIBRARIES} 
    ${SDL2_TTF_LIBRARIES}
    ui_framework
)

# Legacy relic configuration test
add_executable(testing_legacy_relic_config testing/testing_legacy_relic_config.cpp 
    src/Items/EnhancedRelicManager.cpp 
    src/Items/TriggerSystem.cpp 
    ${COMMON_GAME_SOURCES})
target_include_directories(testing_legacy_relic_config PRIVATE include)

add_executable(testing_phase2_system testing/testing_phase2_system.cpp src/Game/EnhancedBingoGame.cpp ${COMMON_GAME_SOURCES})

# Set include directories for testing executables
target_include_directories(testing_json_turn_effects PRIVATE include)
target_include_directories(testing_permanent_effects PRIVATE include)
target_include_directories(testing_floor_manager_json PRIVATE include)
target_include_directories(testing_phase2_system PRIVATE include)

# Unit tests with Catch2
set(TEST_SOURCES
    tests/test_main.cpp
    tests/test_turn_manager.cpp
    tests/test_floor_manager.cpp
    tests/test_bingo_board.cpp
    tests/test_number_drawer.cpp
    ${COMMON_GAME_SOURCES}
)

add_executable(unit_tests ${TEST_SOURCES})
target_include_directories(unit_tests PRIVATE include lib)

# Catch2 configuration handled in test_main.cpp

# Compiler-specific options
if(MSVC)
    target_compile_definitions(BingoConsole PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

# SDL version (if SDL2 is available)
if(SDL2_FOUND AND SDL2_TTF_FOUND)
    # Include UI Framework
    add_subdirectory(extracted_libs/ui_framework)
    
    # SDL-specific sources (UI components)
    set(SDL_UI_SOURCES
        src/UI/BingoUI.cpp
        src/UI/BingoEventHandler.cpp
    )
    
    # Create SDL executable
    add_executable(BingoSDL src/main.cpp ${COMMON_GAME_SOURCES} ${SDL_UI_SOURCES})
    
    # Create Enhanced SDL executable with Phase 2 features
    add_executable(EnhancedBingoSDL src/enhanced_main.cpp 
        ${COMMON_GAME_SOURCES} 
        ${SDL_UI_SOURCES}
        src/Items/TriggerSystem.cpp
        src/Items/CardManager.cpp
        src/Items/EnhancedRelicManager.cpp
        src/Game/EnhancedBingoGame.cpp
    )
    
    # Configure SDL executable
    target_include_directories(BingoSDL PRIVATE 
        ${SDL2_INCLUDE_DIRS} 
        ${SDL2_TTF_INCLUDE_DIRS}
        extracted_libs/ui_framework/include
    )
    
    target_link_libraries(BingoSDL 
        UIFramework
        ${SDL2_LIBRARIES}
        ${SDL2_TTF_LIBRARIES}
    )
    
    # Configure Enhanced SDL executable
    target_include_directories(EnhancedBingoSDL PRIVATE 
        ${SDL2_INCLUDE_DIRS} 
        ${SDL2_TTF_INCLUDE_DIRS}
        extracted_libs/ui_framework/include
    )
    
    target_link_libraries(EnhancedBingoSDL 
        UIFramework
        ${SDL2_LIBRARIES}
        ${SDL2_TTF_LIBRARIES}
    )
    
    message(STATUS "SDL2 found - building both console and SDL versions")
else()
    message(STATUS "SDL2 not found - building console version only")
endif()
