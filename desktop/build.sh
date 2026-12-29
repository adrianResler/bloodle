#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
export CPATH="$(xcrun --show-sdk-path)/usr/include/libxml2${CPATH:+:$CPATH}"
app="$PWD/.blood/Bloodle.app/Contents"
mkdir -p "$app/MacOS" "$app/Resources"
cp desktop/Info.plist "$app/Info.plist"

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
icons="$tmp/Bloodle.iconset"
mkdir "$icons"
for size in 16 32 128 256 512; do
    sips -Z "$size" assets/bloodle.png --out "$icons/icon_${size}x${size}.png" >/dev/null
    sips -Z "$((size * 2))" assets/bloodle.png --out "$icons/icon_${size}x${size}@2x.png" >/dev/null
done
iconutil -c icns "$icons" -o "$app/Resources/Bloodle.icns"

blood build bloodle.main -o "$app/MacOS/bloodle-cli"
blood build desktop.main -o "$app/MacOS/Bloodle"
codesign --force --sign - "$app/MacOS/bloodle-cli"
codesign --force --sign - "${app%/Contents}"
# Let macOS refresh the cached icon when rebuilding an existing bundle.
touch "${app%/Contents}"
