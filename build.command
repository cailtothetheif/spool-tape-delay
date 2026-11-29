#!/bin/bash
set -e
cd "$(dirname "$0")"

echo "SPOOL TAPE DELAY — BUILD & INSTALL"
echo
if ! xcode-select -p >/dev/null 2>&1; then
  echo "Xcode Command Line Tools are required. Run: xcode-select --install"
  read -r -p "Press Return to close..."
  exit 1
fi
if ! command -v cmake >/dev/null 2>&1; then
  echo "CMake is required. Install it from https://cmake.org/download/ or with Homebrew: brew install cmake"
  read -r -p "Press Return to close..."
  exit 1
fi

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0
cmake --build build --config Release --target SpoolTapeDelay_AU -j 4

AU_PATH="$(find build -name 'Spool Tape Delay.component' -type d -print -quit)"
if [ -z "$AU_PATH" ]; then
  echo "Build finished, but the Audio Unit bundle could not be located."
  exit 1
fi

mkdir -p "$HOME/Library/Audio/Plug-Ins/Components"
rm -rf "$HOME/Library/Audio/Plug-Ins/Components/Spool Tape Delay.component"
cp -R "$AU_PATH" "$HOME/Library/Audio/Plug-Ins/Components/"
echo
echo "Installed: ~/Library/Audio/Plug-Ins/Components/Spool Tape Delay.component"
echo "Quit and reopen Logic Pro, then look under Audio Units > Loveless Audio > Spool Tape Delay."
read -r -p "Press Return to close..."
