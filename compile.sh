#!/bin/bash

# Compile script for Social Network System
# Usage: ./compile.sh

echo "================================"
echo "Social Network System - Compiler"
echo "================================"

# Check if g++ is available
if ! command -v g++ &> /dev/null; then
    echo "Error: g++ compiler not found. Please install g++."
    exit 1
fi

# Compile the program
echo "Compiling main.cpp..."
g++ -o main main.cpp

# Check if compilation was successful
if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo ""
    echo "================================"
    echo "Running the program..."
    echo "================================"
    echo ""
    
    # Run the program
    ./main
else
    echo "Compilation failed!"
    exit 1
fi
