#!/usr/bin/env bash
set -euo pipefail

# Convert pure-code Steam capsule PPMs to PNGs, export 6 crisp 1920x1080 Store screenshots,
# and generate macOS AppIcon.icns inside GrainAndSteel.app!
mkdir -p steam/screenshots build/AppIcon.iconset

clang -std=c11 -O2 -Wall -Wextra -Wno-unused-function -Wno-unused-parameter -Isrc -o build/gen_steam_assets tools/gen_steam_assets.c -lm
./build/gen_steam_assets

for f in steam/*.ppm; do
  ffmpeg -hide_banner -loglevel error -y -i "$f" "${f%.ppm}.png"
  rm -f "$f"
done

# Export transparent-background Library Logo PNG (colorkey pure black matte -> alpha 0)
ffmpeg -hide_banner -loglevel error -y -i steam/library_logo_1280x720.png -vf "colorkey=0x000000:0.05:0.0,format=rgba" steam/library_logo_1280x720_tmp.png
mv steam/library_logo_1280x720_tmp.png steam/library_logo_1280x720.png

# Export 6 exact 1920x1080 nearest-neighbor Steam Store screenshots
idx=1
for src in \
  captures/v7_hk_pacific_rim_harbour.ppm \
  captures/v7_hk_central_neon_rain.ppm \
  captures/v61_missile_cancel_shield.ppm \
  captures/v61_supersonic_framed.ppm \
  captures/v7_title_7maps.ppm \
  captures/v61_night_colorblind_en.ppm; do
  if [ -f "$src" ]; then
    ffmpeg -hide_banner -loglevel error -y -i "$src" -vf "scale=1920:1080:flags=neighbor" "steam/screenshots/shot_0${idx}_1920x1080.png"
    idx=$((idx + 1))
  fi
done

# Generate macOS AppIcon.icns from our pure-code 512x512 voxel mech emblem
if command -v sips >/dev/null && command -v iconutil >/dev/null && [ -d "GrainAndSteel.app/Contents/Resources" ]; then
  for sz in 16 32 128 256 512; do
    sips -z $sz $sz steam/app_icon_512.png --out "build/AppIcon.iconset/icon_${sz}x${sz}.png" >/dev/null
    sz2=$((sz * 2))
    if [ $sz2 -le 1024 ]; then
      sips -z $sz2 $sz2 steam/app_icon_512.png --out "build/AppIcon.iconset/icon_${sz}x${sz}@2x.png" >/dev/null
    fi
  done
  iconutil -c icns build/AppIcon.iconset -o "GrainAndSteel.app/Contents/Resources/AppIcon.icns"
  rm -rf build/AppIcon.iconset
fi

ls -lh steam/*.png steam/screenshots/*.png
