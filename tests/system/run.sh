#!/usr/bin/env bash
# Copyright 2026 MetalSharp
# SPDX-License-Identifier: AGPL-3.0-only
#
# tests/system/run.sh [PART...]: the functions of the system's DLLs that few programs call, see program.cpp.
# `host/build.sh` comes first. MAST_FRAMEWORK names another framework than build's, MAST_OUT another place for what this makes,
# and KIND=i686 makes the program a 32-bit one.
set -euo pipefail
cd "$(dirname "$0")/../.."
here=$PWD/tests/system out=${MAST_OUT:-$PWD/build/tests/system}
rm -rf "$out" && mkdir -p "$out"
mast=${MAST_FRAMEWORK:-$PWD/build/mast.framework}/Helpers/mast
${KIND:-x86_64}-w64-mingw32-g++ -s -O2 -Wall -Wno-missing-field-initializers -Wno-multichar -static "$here/program.cpp" -o "$out/program.exe" \
  -lws2_32 -liphlpapi -lpowrprof -lpsapi -lcredui -ldbghelp -lshlwapi -lshell32 -lole32 -luuid -lavrt -lnormaliz -lgdi32 -ladvapi32
export MAST_CONTAINERS="$out/containers" MAST_TRANSLATIONS="$out/translations" MAST_CACHES="$out/caches" MAST_AUDIO=null MAST_PASTEBOARD=mast.test.$$
export MAST_OPEN_LOG="$out/opened.txt"     # and nothing opens
${KIND:-x86_64}-w64-mingw32-gcc -s -O2 -Wall "$here/sdl.c" -o "$out/sdl.exe"
mkdir -p "$out/elsewhere" && ln -s "$out/elsewhere" "$out/caches"    # behind a link, as for caches on another disk
cd "$out"        # the program sees the folder that it was started in
parts=("$@")
[ $# != 0 ] || parts=(power sleeps atoms contexts resources volumes memory process texts paths pool crypto trustees services credentials registry adapters images shell network windows drawing sections selections icons regions capabilities glyphs old_metafiles dde barriers shown small processors sets messages settings)
failed=0
for name in "${parts[@]}"; do
  [ "$name" != sdl ] && [ "$name" != controls ] && [ "$name" != zones ] && [ "$name" != remap ] && [ "$name" != exports ] && [ "$name" != hive ] && [ "$name" != roots ] && [ "$name" != games ] || continue
  echo "$name"
  [ "$name" != sleeps ] || export MAST_POWER_EVENTS="4 18 7 10"      # as if the Mac slept, woke, and lost its mains
  if timeout 60 "$mast" run "$out/program.exe" "$name" . | tee "$out/$name.txt" && grep -q "^$name: done, 0 failed" "$out/$name.txt"; then echo "  ok"; else echo "  FAILED"; failed=$((failed + 1)); fi
  unset MAST_POWER_EVENTS
done
if [ $# = 0 ] || [[ " $* " = *" sdl "* ]]; then
  echo sdl
  if timeout 60 "$mast" run "$out/sdl.exe" | tee "$out/sdl.txt" && grep -q "^sdl: done, 0 failed" "$out/sdl.txt"; then echo "  ok"; else echo "  FAILED"; failed=$((failed + 1)); fi
fi
if [ $# = 0 ] || [[ " $* " = *" controls "* ]]; then
  echo controls
  ${KIND:-x86_64}-w64-mingw32-g++ -s -O2 -Wall -static "$here/controls.cpp" -o "$out/controls.exe" -lcomctl32 -lgdi32
  if timeout 60 "$mast" run "$out/controls.exe" | tee "$out/controls.txt" && grep -q "^controls: done, 0 failed" "$out/controls.txt"; then echo "  ok"; else echo "  FAILED"; failed=$((failed + 1)); fi
fi
if [ $# = 0 ] || [[ " $* " = *" zones "* ]]; then
  echo zones
  ${KIND:-x86_64}-w64-mingw32-gcc -s -O2 -Wall -municode "$here/zones.c" -o "$out/zones.exe" -ladvapi32
  if TZ=Europe/Berlin timeout 60 "$mast" run "$out/zones.exe" "W. Europe Standard Time" && TZ=Asia/Kolkata timeout 60 "$mast" run "$out/zones.exe" "India Standard Time"; then echo "  ok"; else echo "  FAILED"; failed=$((failed + 1)); fi
fi
if [ $# = 0 ] || [[ " $* " = *" remap "* ]]; then
  echo remap
  ${KIND:-x86_64}-w64-mingw32-gcc -s -O1 -Wall -shared -static -DREMAP_DLL "$here/remap.c" -o "$out/remap.dll"
  ${KIND:-x86_64}-w64-mingw32-gcc -s -O1 -Wall -static "$here/remap.c" -o "$out/remap.exe"
  if timeout 60 "$mast" run "$out/remap.exe" | tee "$out/remap.txt" && grep -q "by a section: ok" "$out/remap.txt"; then echo "  ok"; else echo "  FAILED"; failed=$((failed + 1)); fi
fi
if [ $# = 0 ] || [[ " $* " = *" exports "* ]]; then
  echo exports
  ${KIND:-x86_64}-w64-mingw32-gcc -s -O1 -Wall -static "$here/exports.c" -o "$out/exports.exe"
  if timeout 60 "$mast" run "$out/exports.exe"; then echo "  ok"; else echo "  FAILED"; failed=$((failed + 1)); fi
fi
if [ $# = 0 ] || [[ " $* " = *" roots "* ]]; then
  echo roots
  ${KIND:-x86_64}-w64-mingw32-gcc -s -O1 -Wall -static "$here/roots.c" -o "$out/roots.exe" -lcrypt32
  # As it is, with the Mac's service for roots without any, and with none at all the first time.
  all=$(timeout 60 "$mast" run "$out/roots.exe" | tr -d '\r') || true
  file=$(MAST_ROOTS=file timeout 60 "$mast" run "$out/roots.exe" 2> "$out/roots.txt" | tr -d '\r') || true
  late=$(MAST_ROOTS=late timeout 60 "$mast" run "$out/roots.exe" 2>> "$out/roots.txt" | tr -d '\r') || true
  echo "$all, from the file $file, late $late"
  read -r n again sum <<< "$all"
  if [ "${n:-0}" -gt 20 ] && [ "$all" = "$n $n $sum" ] && [ "$file" = "$all" ] && [ "$late" = "0 $n $sum" ] && grep -q "its file has $n" "$out/roots.txt"; then echo "  ok"; else echo "  FAILED"; failed=$((failed + 1)); fi
fi
if [ $# = 0 ] || [[ " $* " = *" games "* ]]; then
  echo games
  # Which mast-host runs a program with windows that imports nothing of a game's: by where it is, and also when another program starts it.
  own="$out/games/Library/SteamApps/common" bad=0 rosetta=
  [ "$(lipo -archs "$mast")" != x86_64 ] || rosetta=-DROSETTA      # Rosetta answers CPUID itself there, with one processor
  mkdir -p "$own/Game/bin/win64" "$own/Steamworks Shared/Setup" "$out/games/Other/Game"
  ${KIND:-x86_64}-w64-mingw32-gcc -s -O1 -Wall -static -mwindows $rosetta "$here/games.c" -o "$own/Game/bin/win64/game.exe"
  cp "$own/Game/bin/win64/game.exe" "$own/Steamworks Shared/Setup/setup.exe"
  cp "$own/Game/bin/win64/game.exe" "$out/games/Other/Game/other.exe"
  ${KIND:-x86_64}-w64-mingw32-gcc -s -O1 -Wall -static $rosetta "$here/games.c" -o "$own/Game/bin/win64/console.exe"
  # The app of the mast-host that `mast` with this number started, or of the one that that one started: a child has its parent's arguments.
  helper() { local p; p=$(pgrep -P "$1" -x mast-host | head -1); [ -z "$2" ] || [ -z "$p" ] || p=$(pgrep -P "$p" -x mast-host | head -1); [ -z "$p" ] || lsof -a -p "$p" -d txt -Fn 2>/dev/null | grep -o 'mast-host[a-z-]*\.app' | sort -u | tr '\n' ' ' || true; }
  one() { # PROGRAM WANTED [NAME-OF-THE-ONE-IT-STARTS]
    local got='' i
    "$mast" run "$1" ${3:-} > "$out/games/said.txt" 2> "$out/games/errors.txt" & local run=$!
    for i in 1 2 3 4 5 6 7 8 9 10 11 12; do got=$(helper $run "${3:-}"); [ -z "$got" ] || break; sleep 0.25; done
    local code=0; wait $run || code=$?
    echo "  $(basename "$1") ${3:-}: $got $(tr -d '\r' < "$out/games/said.txt" | tr '\n' ' ')"
    [ "$got" = "$2 " ] && [ $code = 0 ] || { echo "  FAILED: $2 was expected, and it ended with $code"; bad=1; }
  }
  one "$own/Game/bin/win64/game.exe" mast-host-game.app
  one "$own/Game/bin/win64/console.exe" mast-host.app
  one "$own/Steamworks Shared/Setup/setup.exe" mast-host.app
  one "$out/games/Other/Game/other.exe" mast-host.app
  one "$own/Game/bin/win64/console.exe" mast-host-game.app game.exe
  if [ $bad = 0 ]; then echo "  ok"; else echo "  FAILED"; failed=$((failed + 1)); fi
fi
if [ $# = 0 ] || [[ " $* " = *" hive "* ]]; then
  echo hive
  if MAST_OUT="$out/hive" "$here/hive.sh"; then echo "  ok"; else echo "  FAILED"; failed=$((failed + 1)); fi
fi
[ "$failed" = 0 ] && echo "system: passed" || { echo "system: $failed failed"; exit 1; }
