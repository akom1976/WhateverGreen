#!/bin/bash
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -f "$tmp/Lilu.zip"; rmdir "$tmp"' EXIT
curl -fsSL --retry 3 https://github.com/acidanthera/Lilu/releases/download/1.7.2/Lilu-1.7.2-DEBUG.zip -o "$tmp/Lilu.zip"
echo "e95df95d82e8b151047abf359ecd9c853755c59293e19dfcc3907da8fbd8cf89  $tmp/Lilu.zip" | shasum -a 256 -c -
test ! -e Lilu.kext
unzip -q "$tmp/Lilu.zip" 'Lilu.kext/*'
test -f Lilu.kext/Contents/Resources/Headers/kern_api.hpp
xcodebuild -version
