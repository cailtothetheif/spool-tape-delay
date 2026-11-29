SPOOL TAPE DELAY
A stereo tape delay plugin for Logic Pro and other DAWs that accept AU plugins.
NOTE:
This plugin has only been tested on MacOS, functionality on other operating systems is not yet supported.

INSTALL ON MACOS
1. Unzip this folder.
2. Install Apple's Xcode Command Line Tools:
      xcode-select --install
3. Install CMake:
   - Easiest with Homebrew: brew install cmake
   - Or download from https://cmake.org/download/
4. In Finder, right-click build.command and choose Open.
   If macOS asks for confirmation, choose Open.
5. The first build downloads JUCE from its official GitHub repository.
   An internet connection is needed for this first build.
6. When the script says Installed, quit and reopen DAW.
7. Add it to an audio track from:
      Audio Units > Loveless Audio > Spool Tape Delay

DEFAULT SETTING
- TIME: 360 ms
- FEEDBACK: 0.380
- MIX: 0.280
- TONE: 6.5 kHz
- WOBBLE: 0.180
- DRIVE: 0.120

CONTROLS
TIME:    Sets the delay echo interval (50–1200 ms).
FEEDBACK: Sets how much echo is sent back into the delay.
MIX:     Blends dry signal and delayed signal.
TONE:    Darkens or brightens the repeats.
WOBBLE:  Adds slow tape-like pitch movement.
DRIVE:   Adds soft saturation to the repeats.

JUCE is an open-source framework. Its license terms are available at:
https://juce.com/legal/
