#!/bin/bash

# Poysa Test Script
# Runs all tests for the Poysa cryptocurrency

set -e

echo "================================"
echo "Poysa Test Suite"
echo "================================"
echo ""

cd build

echo "Running unit tests..."
cmake --build . --target test -- VERBOSE=1

echo ""
echo "Running integration tests..."
python3 ../test/functional/test_framework.py

echo ""
echo "================================"
echo "All tests passed!"
echo "================================"
echo ""
