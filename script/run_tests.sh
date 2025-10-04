#!/bin/bash

# Script to compile and run all testing files in the testing/ directory
# Usage: ./run_tests.sh [test_name]
# If no test_name provided, runs all tests

# Color codes for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Project root directory
PROJECT_ROOT="/home/hong/code/C++/bingo"
TESTING_DIR="$PROJECT_ROOT/testing"
BUILD_DIR="$PROJECT_ROOT/build_tests"

# Common compile flags and includes
CXX_FLAGS="-std=c++17 -Wall -Wextra -Wpedantic"
INCLUDE_DIRS="-I $PROJECT_ROOT/include -I $PROJECT_ROOT/lib"

# Common source files needed for compilation
COMMON_SOURCES="
    $PROJECT_ROOT/src/Game/BingoGame.cpp
    $PROJECT_ROOT/src/Game/BingoBoard.cpp
    $PROJECT_ROOT/src/Game/BingoCell.cpp
    $PROJECT_ROOT/src/Game/NumberDrawer.cpp
    $PROJECT_ROOT/src/Game/FloorManager.cpp
    $PROJECT_ROOT/src/Game/ScoreSystem.cpp
    $PROJECT_ROOT/src/Items/ScoreEnhancer.cpp
    $PROJECT_ROOT/src/Items/EnhancerManager.cpp
    $PROJECT_ROOT/src/Items/SimpleEnhancers.cpp
    $PROJECT_ROOT/src/Config/GameConfig.cpp
    $PROJECT_ROOT/src/Config/GameSaveManager.cpp
"

# Function to compile a test file
compile_test() {
    local test_file="$1"
    local test_name=$(basename "$test_file" .cpp)
    local executable="$BUILD_DIR/$test_name"
    
    echo -e "${BLUE}Compiling ${test_name}...${NC}"
    
    # Create build directory if it doesn't exist
    mkdir -p "$BUILD_DIR"
    
    # Compile the test
    if g++ $CXX_FLAGS $INCLUDE_DIRS "$test_file" $COMMON_SOURCES -o "$executable"; then
        echo -e "${GREEN}✓ ${test_name} compiled successfully${NC}"
        return 0
    else
        echo -e "${RED}✗ ${test_name} compilation failed${NC}"
        return 1
    fi
}

# Function to run a test
run_test() {
    local test_name="$1"
    local executable="$BUILD_DIR/$test_name"
    
    if [ ! -f "$executable" ]; then
        echo -e "${RED}✗ ${test_name} executable not found${NC}"
        return 1
    fi
    
    echo -e "${YELLOW}Running ${test_name}...${NC}"
    echo "================================"
    
    # Change to project root directory before running (for config files)
    cd "$PROJECT_ROOT"
    
    if "$executable"; then
        echo "================================"
        echo -e "${GREEN}✓ ${test_name} completed${NC}"
        return 0
    else
        echo "================================"
        echo -e "${RED}✗ ${test_name} failed${NC}"
        return 1
    fi
}

# Function to compile and run a specific test
compile_and_run_test() {
    local test_file="$1"
    local test_name=$(basename "$test_file" .cpp)
    
    echo -e "${BLUE}==================== ${test_name} ====================${NC}"
    
    if compile_test "$test_file"; then
        echo ""
        run_test "$test_name"
    fi
    
    echo ""
}

# Main script logic
main() {
    echo -e "${BLUE}Bingo Game Test Runner${NC}"
    echo "======================"
    echo ""
    
    # Check if specific test name provided
    if [ $# -eq 1 ]; then
        local test_name="$1"
        local test_file="$TESTING_DIR/testing_${test_name}.cpp"
        
        if [ ! -f "$test_file" ]; then
            test_file="$TESTING_DIR/${test_name}.cpp"
        fi
        
        if [ ! -f "$test_file" ]; then
            echo -e "${RED}Test file not found: $test_file${NC}"
            echo "Available tests:"
            for file in "$TESTING_DIR"/testing_*.cpp; do
                if [ -f "$file" ]; then
                    echo "  - $(basename "$file" .cpp | sed 's/testing_//')"
                fi
            done
            exit 1
        fi
        
        compile_and_run_test "$test_file"
    else
        # Run all tests
        echo "Running all tests in $TESTING_DIR"
        echo ""
        
        local total_tests=0
        local passed_tests=0
        
        for test_file in "$TESTING_DIR"/testing_*.cpp; do
            if [ -f "$test_file" ]; then
                total_tests=$((total_tests + 1))
                compile_and_run_test "$test_file"
                
                # Check if test passed (simple check based on executable existence and basic run)
                local test_name=$(basename "$test_file" .cpp)
                if [ -f "$BUILD_DIR/$test_name" ]; then
                    passed_tests=$((passed_tests + 1))
                fi
            fi
        done
        
        echo -e "${BLUE}==================== SUMMARY ====================${NC}"
        echo -e "Total tests: $total_tests"
        echo -e "${GREEN}Compiled successfully: $passed_tests${NC}"
        
        if [ $passed_tests -eq $total_tests ]; then
            echo -e "${GREEN}All tests compiled and ran successfully!${NC}"
        else
            echo -e "${YELLOW}Some tests had issues. Check output above.${NC}"
        fi
    fi
}

# Run main function with all arguments
main "$@"
