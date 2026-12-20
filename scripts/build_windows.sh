#!/usr/bin/env bash
set -euo pipefail

# Cross-compile Windows x86_64 executable for Steam Depot / standalone distribution
# Requires: mingw-w64 (x86_64-w64-mingw32-gcc) + SDL2 MinGW dev package
mkdir -p build/windows

MINGW_CC="${MINGW_CC:-x86_64-w64-mingw32-gcc}"
SDL2_DIR="${SDL2_MINGW_DIR:-/usr/x86_64-w64-mingw32}"
EXTRA_FLAGS=""
EXTRA_LIBS="-lm"

if [ "${USE_STEAMWORKS:-0}" = "1" ]; then
  EXTRA_FLAGS="-DUSE_STEAMWORKS -I${STEAM_SDK_PATH:-./steamworks}/public"
  EXTRA_LIBS="${EXTRA_LIBS} -L${STEAM_SDK_PATH:-./steamworks}/redistributable_bin/win64 -lsteam_api64"
fi

echo "[Windows Build] Compiling with ${MINGW_CC}..."
${MINGW_CC} -std=c11 -O3 -ffast-math -mwindows -Wall -Wextra -Wno-unused-function -Wno-unused-parameter \
  -Isrc -I"${SDL2_DIR}/include/SDL2" ${EXTRA_FLAGS} \
  -o build/windows/GrainAndSteel.exe src/main.c \
  -L"${SDL2_DIR}/lib" -lmingw32 -lSDL2main -lSDL2 ${EXTRA_LIBS}

echo "[Windows Build] Output: build/windows/GrainAndSteel.exe"
