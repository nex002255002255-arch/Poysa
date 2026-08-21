#!/bin/bash

# Poysa Build Script
# Builds the Poysa cryptocurrency from source

set -e

echo "================================"
echo "Poysa Cryptocurrency Build Script"
echo "================================"
echo ""

# Check for required tools
echo "Checking for required tools..."
command -v cmake >/dev/null 2>&1 || { echo "CMake is required but not installed. Aborting."; exit 1; }
command -v g++ >/dev/null 2>&1 || { echo "G++ compiler is required but not installed. Aborting."; exit 1; }

echo "✓ CMake found"
echo "✓ G++ compiler found"
echo ""

# Create build directory
echo "Creating build directory..."
mkdir -p build
cd build

# Configure
echo "Configuring CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release -DBUILD_GUI=ON

# Build
echo "Building Poysa..."
make -j$(nproc)

# Install
echo "Installing binaries..."
sudo make install

echo ""
echo "================================"
echo "Build completed successfully!"
echo "================================"
echo ""
echo "Installed binaries:"
echo "  - poysad (daemon)"
echo "  - poysa-cli (command-line client)"
echo "  - poysa-tx (transaction utility)"
echo "  - poysa-wallet (wallet utility)"
echo "  - poysa-qt (GUI wallet)"
echo ""
echo "Start the daemon with: poysad"
echo "Use the CLI with: poysa-cli <command>"
echo ""
