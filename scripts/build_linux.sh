#!/usr/bin/env bash
set -euo pipefail

# Build Linux x86_64 native binary for Steam Depot / standalone distribution
# Requires: gcc/clang, libsdl2-dev, make
mkdir -p build/linux

CC="${CC:-clang}"
CFLAGS="-std=c11 -O3 -ffast-math -Wall -Wextra -Wno-unused-function -Wno-unused-parameter -Isrc"
SDL_CFLAGS="$(sdl2-config --cflags)"
SDL_LIBS="$(sdl2-config --libs)"
EXTRA_FLAGS=""
EXTRA_LIBS="-lm -lpthread"

if [ "${USE_STEAMWORKS:-0}" = "1" ]; then
  EXTRA_FLAGS="-DUSE_STEAMWORKS -I${STEAM_SDK_PATH:-./steamworks}/public"
  EXTRA_LIBS="${EXTRA_LIBS} -L${STEAM_SDK_PATH:-./steamworks}/redistributable_bin/linux64 -lsteam_api -Wl,-rpath,\$ORIGIN"
fi

echo "[Linux Build] Compiling with ${CC}..."
${CC} ${CFLAGS} ${EXTRA_FLAGS} ${SDL_CFLAGS} -o build/linux/grain_and_steel src/main.c ${SDL_LIBS} ${EXTRA_LIBS}
chmod +x build/linux/grain_and_steel
echo "[Linux Build] Output: build/linux/grain_and_steel"
