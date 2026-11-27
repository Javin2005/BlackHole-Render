#!/bin/sh
# Rebuild and restart the app whenever a source file changes (requires `entr`)
find src include CMakeLists.txt -name "*.cpp" -o -name "*.hpp" -o -name "CMakeLists.txt" \
  | entr -r sh -c "cmake -S . -B build && cmake --build build && ./build/blackhole3d"
