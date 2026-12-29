#!/usr/bin/env bash
# Helper for building and running sphere.
# Usage: ./run.sh [command]
#   (none) | run    build debug and run
#   release         build optimized and run
#   build           build debug only
#   cmake           build with CMake and run
#   clean           remove all build output
#   help            show this message
set -euo pipefail
cd "$(dirname "$0")"

usage() { sed -n '2,9p' "$0" | sed 's/^# \{0,1\}//'; }

case "${1:-run}" in
    run)     make -j run ;;
    release) make -j BUILD=release run ;;
    build)   make -j ;;
    cmake)
        cmake -S . -B build
        cmake --build build -j
        (cd build && ./sphere)
        ;;
    clean)   rm -rf build ;;
    help|-h|--help) usage ;;
    *) echo "Unknown command: $1" >&2; usage >&2; exit 1 ;;
esac
