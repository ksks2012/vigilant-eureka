#!/bin/bash

# Script to compile and run testing_permanent_effects
# Location: ./script/testing_permanent_effects.sh

echo "=== Permanent Effects Testing Script ==="

# Set paths
PROJECT_ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
BUILD_DIR="$PROJECT_ROOT/build_sdl"
TARGET_NAME="testing_permanent_effects"

echo "Project root: $PROJECT_ROOT"
echo "Build directory: $BUILD_DIR"

# Create build directory if it doesn't exist
if [ ! -d "$BUILD_DIR" ]; then
    echo "Creating build directory..."
    mkdir -p "$BUILD_DIR"
fi

# Navigate to build directory
cd "$BUILD_DIR"

# Configure CMake if needed
if [ ! -f "Makefile" ]; then
    echo "Configuring CMake..."
    cmake ..
    if [ $? -ne 0 ]; then
        echo "❌ CMake configuration failed!"
        exit 1
    fi
fi

# Compile the target
echo "Compiling $TARGET_NAME..."
make "$TARGET_NAME"
if [ $? -ne 0 ]; then
    echo "❌ Compilation failed!"
    exit 1
fi

echo "✅ Compilation successful!"

# Check if executable exists
if [ ! -f "$TARGET_NAME" ]; then
    echo "❌ Executable $TARGET_NAME not found!"
    exit 1
fi

# Ensure config files are available
CONFIG_DIR="$BUILD_DIR/config"
if [ ! -d "$CONFIG_DIR" ]; then
    echo "Creating config directory..."
    mkdir -p "$CONFIG_DIR"
fi

# Copy config files if they don't exist or are outdated
SOURCE_CONFIG="$PROJECT_ROOT/config"
for config_file in turn_effects.json game_config.json floors_config.json; do
    if [ -f "$SOURCE_CONFIG/$config_file" ]; then
        if [ ! -f "$CONFIG_DIR/$config_file" ] || [ "$SOURCE_CONFIG/$config_file" -nt "$CONFIG_DIR/$config_file" ]; then
            echo "Copying $config_file..."
            cp "$SOURCE_CONFIG/$config_file" "$CONFIG_DIR/"
        fi
    fi
done

# Run the test
echo ""
echo "🚀 Running $TARGET_NAME..."
echo "========================================"
./"$TARGET_NAME"
RESULT=$?

echo ""
echo "========================================"
if [ $RESULT -eq 0 ]; then
    echo "✅ Test completed successfully!"
else
    echo "❌ Test failed with exit code: $RESULT"
fi

exit $RESULT
