# Test Runner Documentation

## Usage

### Run all tests
```bash
./run_tests.sh
```

### Run a specific test
```bash
./run_tests.sh [test_name]
```

Where `test_name` can be:
- `boss_inheritance` - Test board persistence through BOSS stages
- `enhancer_effects` - Test Number Pool Status with enhancer effects
- `floor_board_preservation` - Test board preservation across floor transitions
- `floor_display` - Test floor transition and display issues
- `floor_inheritance` - Test floor inheritance functionality
- `json_turn_effects` - Test JSON-driven turn effect system
- `permanent_effects` - Test permanent effects for relic system
- `number_pool` - Test number pool mechanics

### Examples
```bash
# Run boss inheritance test only
./run_tests.sh boss_inheritance

# Run floor display test only
./run_tests.sh floor_display

# Run all tests
./run_tests.sh
```

## Test Files Location
All test files are located in the `testing/` directory with the naming pattern `testing_*.cpp`.

## Build Directory
Compiled test executables are stored in `build_tests/` directory.

## Individual Test Scripts
New dedicated scripts for specific testing scenarios:
- `./script/testing_json_turn_effects.sh` - JSON-driven turn effect system testing
- `./script/testing_permanent_effects.sh` - Permanent effects for relic system testing

These scripts handle:
- Automatic compilation with CMake
- Configuration file management
- Test execution with proper environment setup
- Clear success/failure reporting

## Features
- ✅ Automatic compilation with proper flags and includes
- ✅ Colored output for better readability
- ✅ Individual test execution
- ✅ Batch execution of all tests
- ✅ Compilation error reporting
- ✅ Test execution summary

## Common Dependencies
The script automatically links all necessary source files:
- BingoGame, BingoBoard, BingoCell
- NumberDrawer, FloorManager, ScoreSystem
- EnhancerManager, SimpleEnhancers
- GameConfig, GameSaveManager

## Output
- 🔵 Blue: Compilation progress
- 🟢 Green: Success messages
- 🟡 Yellow: Running status
- 🔴 Red: Error messages
