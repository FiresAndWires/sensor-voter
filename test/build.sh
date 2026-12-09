#!/bin/bash
set -e
mkdir -p "$HOME/build/sensor-voter"
clang++ -shared -o "$HOME/build/sensor-voter/libvoter.dylib" test/shim.cpp firmware/src/core/voter_det.cpp
echo "built: $HOME/build/sensor-voter/libvoter.dylib"