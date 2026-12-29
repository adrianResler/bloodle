#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
export CPATH="$(xcrun --show-sdk-path)/usr/include/libxml2${CPATH:+:$CPATH}"
app="$PWD/.blood/Bloodle.app/Contents"
mkdir -p "$app/MacOS"
cp desktop/Info.plist "$app/Info.plist"
blood build bloodle.main -o "$app/MacOS/bloodle-cli"
blood build desktop.main -o "$app/MacOS/Bloodle"
codesign --force --sign - "$app/MacOS/bloodle-cli"
codesign --force --sign - "${app%/Contents}"
