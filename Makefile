CC := clang
CFLAGS := -std=c11 -O3 -mcpu=native -ffast-math -Wall -Wextra -Wno-unused-function -Wno-unused-parameter -Isrc
SDL_CFLAGS := $(shell sdl2-config --cflags)
SDL_LIBS := $(shell sdl2-config --libs)
LIBS := -lm -lpthread

.PHONY: all fast clean test_world test_models verify soak app

all: build/grain_and_steel

fast: src/main.c src/engine/*.h src/world/*.h src/models/*.h src/fx/*.h src/audio/*.h src/game/*.h src/platform/*.h | build
	$(CC) -std=c11 -O2 -Wall -Wextra -Wno-unused-function -Wno-unused-parameter -Isrc $(SDL_CFLAGS) -o build/grain_and_steel src/main.c $(SDL_LIBS) $(LIBS)
	$(CC) -std=c11 -O2 -Wall -Wextra -Wno-unused-function -Wno-unused-parameter -Isrc -o build/verify_all tests/verify_all.c $(LIBS)

soak: tests/soak_test.c src/engine/*.h src/world/*.h src/models/*.h src/fx/*.h src/audio/*.h src/game/*.h src/platform/*.h | build
	$(CC) -std=c11 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -Wall -Wextra -Wno-unused-function -Wno-unused-parameter -Isrc -o build/soak_test tests/soak_test.c $(LIBS)

build:
	mkdir -p build captures

build/grain_and_steel: src/main.c src/engine/*.h src/world/*.h src/models/*.h src/fx/*.h src/audio/*.h src/game/*.h | build
	$(CC) $(CFLAGS) $(SDL_CFLAGS) -o $@ src/main.c $(SDL_LIBS) $(LIBS)

build/test_world: tests/test_world.c src/engine/*.h src/world/*.h src/models/materials.h | build
	$(CC) $(CFLAGS) -o $@ tests/test_world.c $(LIBS)

build/test_models: tests/test_models.c src/engine/*.h src/world/*.h src/models/*.h | build
	$(CC) $(CFLAGS) -o $@ tests/test_models.c $(LIBS)

build/verify_all: tests/verify_all.c src/engine/*.h src/world/*.h src/models/*.h src/fx/*.h src/audio/*.h src/game/*.h | build
	$(CC) $(CFLAGS) -o $@ tests/verify_all.c $(LIBS)

app: build/grain_and_steel
	rm -rf "GrainAndSteel.app"
	mkdir -p "GrainAndSteel.app/Contents/MacOS" "GrainAndSteel.app/Contents/Resources"
	cp build/grain_and_steel "GrainAndSteel.app/Contents/MacOS/GrainAndSteel"
	printf '<?xml version="1.0" encoding="UTF-8"?>\n<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">\n<plist version="1.0"><dict><key>CFBundleName</key><string>Grain &amp; Steel</string><key>CFBundleExecutable</key><string>GrainAndSteel</string><key>CFBundleIconFile</key><string>AppIcon</string><key>CFBundleIdentifier</key><string>com.grainandsteel.voxelmech</string><key>CFBundleVersion</key><string>1.6.2</string><key>CFBundlePackageType</key><string>APPL</string><key>NSHighResolutionCapable</key><true/></dict></plist>\n' > "GrainAndSteel.app/Contents/Info.plist"
	@echo "Built macOS app bundle: GrainAndSteel.app"

reel: build/grain_and_steel
	./build/grain_and_steel --reel build/reel.rgb build/reel.wav 15
	ffmpeg -hide_banner -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 640x360 -r 60 -i build/reel.rgb -i build/reel.wav \
	  -vf "scale=1920:1080:flags=neighbor,format=yuv420p" \
	  -c:v libx264 -crf 20 -tune animation -preset medium -c:a aac -b:a 192k -movflags +faststart -shortest captures/grain_and_steel_trailer_1080p60.mp4
	cp captures/grain_and_steel_trailer_1080p60.mp4 steam/steam_trailer_1080p60.mp4
	rm -f build/reel.rgb build/reel.wav
	@echo "Rendered 1080p60 trailer: captures/grain_and_steel_trailer_1080p60.mp4 -> steam/steam_trailer_1080p60.mp4"

web: src/web_main.c src/engine/*.h src/world/*.h src/models/*.h src/fx/*.h src/audio/*.h src/game/*.h src/platform/*.h
	emcc -std=gnu11 -O3 -ffast-math -Isrc src/web_main.c \
	  -s MODULARIZE=1 -s EXPORT_NAME=createGrainAndSteel \
	  -s ALLOW_MEMORY_GROWTH=1 -s INITIAL_MEMORY=100663296 -s STACK_SIZE=2097152 \
	  -s EXPORTED_RUNTIME_METHODS='["HEAPU8","HEAPF32"]' \
	  -o web/grain_and_steel.js
	ls -lh web/grain_and_steel.js web/grain_and_steel.wasm

clean:
	rm -rf build captures/*.ppm "GrainAndSteel.app"
