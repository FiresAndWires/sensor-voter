#!/bin/bash
set -e
mkdir -p build
clang++ -shared -o build/libvoter.dylib test/shim.cpp firmware/src/core/voter_det.cpp
echo "built: $PWD/build/libvoter.dylib"