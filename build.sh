#!/usr/bin/env bash
set -eu

cd "$(dirname "$0")"
. ./sdl2.sh

gcc -std=c11 -Wall -Wextra -g -I"$sdl/include" main.c \
    -L"$sdl/lib" -o build/raycaster.exe -lmingw32 -lSDL2main -lSDL2
cp "$sdl/bin/SDL2.dll" build/SDL2.dll
