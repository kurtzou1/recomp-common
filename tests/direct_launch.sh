#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Tommy McLeroy. Part of recomp-common.
# After make launcher. Exercise the launcher from an unrelated working directory.
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
tmp=$(cd "$tmp" && pwd -P)
install="$tmp/first drive"
mkdir -p "$install/roms" "$install/user/Example Game"
cp build/launcher/example build/launcher/example-launcher "$install/"
touch "$install/portable.txt" "$install/roms/test.file"
printf '[game]\nfile=roms/test.file\n' > "$install/user/Example Game/launcher.ini"
unset EXAMPLE_HOME
export SDL_VIDEO_DRIVER=dummy SDL_RENDER_DRIVER=software
cd "$tmp"
mv "$install" 'second drive'
install="$tmp/second drive"
home="$install/user/Example Game"
"$install/example-launcher" --play-or-setup
grep -Fx "argument: $install/roms/test.file" "$home/logs/game.log"
grep -Fx "argument: $home/settings.ini" "$home/logs/game.log"
mv "$install/roms/test.file" "$tmp/moved"
"$install/example-launcher" --play-or-setup --screenshot "$tmp/setup"
test -s "$tmp/setup0.png"
if "$install/example-launcher" --play; then exit 1; fi
