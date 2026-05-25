#!/bin/bash

# Cryptography Application Build Script

set -e

echo "Building Cryptography Application..."

# Create build directory
if [ ! -d "build" ]; then
    mkdir build
fi

cd build

# Run CMake
echo "Running CMake..."
cmake ..

# Build the project
echo "Building project..."
cmake --build . --config Release

echo "Build completed successfully!"
echo "To run the application: ./CryptographyApp"
