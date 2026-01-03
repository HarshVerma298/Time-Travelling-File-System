#!/bin/bash

# This script compiles all the C++ source files for the project.

echo "Compiling Time-Travelling File System..."

# This is the main compilation command.

g++ main.cpp File.cpp Analytics.cpp -std=c++11 -o tfs

echo "Compilation successful! Run the program with: ./tfs"