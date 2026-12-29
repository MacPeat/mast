#!/usr/bin/env bash
# Copyright 2026 MetalSharp
# SPDX-License-Identifier: AGPL-3.0-only
#
# tests/processes/logs.sh: the logs of a game that a person watches stay small, whatever it writes: the beginning and the end of a
# process's file stay, an engine's own file gives the disk its middle back, and a full folder takes no more files.
set -uo pipefail
cd "$(dirname "$0")/../.."
out=${OUT:-$PWD/build/tests/logs}
rm -rf "${out:?}" && mkdir -p "$out/lib/One"
out=$(realpath "$out")
export MAST_CONTAINERS="$out/containers" MAST_TRANSLATIONS="$out/translations" MAST_CACHES="$out/caches" MAST_AUDIO=null MAST_LOGS=none
unset MAST_BRIDGES MAST_LOG_MOST
mast=${MAST:-$PWD/build/mast.framework/Helpers/mast} bad=0
x86_64-w64-mingw32-gcc -O2 -Wall -static tests/processes/logs.c -o "$out/lib/One/game.exe" && x86_64-w64-mingw32-gcc -O2 -static tests/processes/options.c -o "$out/start.exe" || exit 1
# NAME MOST ARGUMENTS...: watches the program, whose files are in $out/NAME then.
watch() {
  local name=$1 most=$2; shift 2
  mkdir -p "$out/$name" "$out/of $name"
  printf 'choices 1\nlibrary %s\n\nnext 5\nlogs %s\n' "$out/lib" "$out/$name" > "$out/of $name/choices.conf"
  [ "$(cd "$out" && MAST_CHOICES="$out/of $name/choices.conf" MAST_LOG_MOST=$most perl -e 'alarm 100; exec @ARGV' "$mast" run start.exe start 'D:\lib\One\game.exe' "$@" 2> "$out/$name.errors" | tr -d '\r')" = done ] || { echo "$name: the program didn't finish"; bad=1; }
}
fail() { echo "$1"; bad=1; }
# NAME: the file was shortened and has its first and last line. A process that only asks what the Mac can do leaves an empty one beside it.
whole() {
  local f; f=$(ls -S "$out/$1"/game.exe-*.txt | head -1); local size; size=$(stat -f %z "$f")
  [ "$size" -lt $((40 << 20)) ] || fail "$1: $size bytes"
  grep -aq 'the first line' "$f" || fail "$1: no first line"; tail -c 4000 "$f" | grep -aq 'the last line' || fail "$1: no last line"
  [ "$(grep -ac 'bytes are left out here, for the log was too long' "$f")" = 1 ] || fail "$1: no word of what is left out"
  [ "$(tr -dc '\0' < "$f" | wc -c)" -eq 0 ] || fail "$1: zeros in it"
}
watch debug 4 debug 60 & watch raise 4 raise 60 & watch short 4 debug 1 & wait
whole debug; whole raise
f=$(ls -S "$out"/short/game.exe-*.txt | head -1); grep -aq 'left out' "$f" && fail "short: shortened"; [ "$(grep -ac again "$f")" = 13107 ] || fail "short: $(grep -ac again "$f") lines"
watch engine 4 file 60 "D:\\engine\\engine.log" & watch full 4 debug 1 & wait
f="$out/engine/engine.log"; [ "$(stat -f %z "$f")" = 62914560 ] || fail "engine: $(stat -f %z "$f") bytes"
[ $(($(stat -f %b "$f") * 512)) -lt $((8 << 20)) ] || fail "engine: $(($(stat -f %b "$f") * 512)) bytes on the disk"
head -c 80 "$f" | grep -q '^0 ' && tail -c 80 "$f" | grep -q '^786431 ' || fail "engine: the beginning or the end is gone"
mkdir -p "$out/more"; for i in 1 2 3; do head -c 4000000 /dev/urandom > "$out/more/$i.txt"; done
watch more 1 debug 1
ls "$out"/more/game.exe-* > /dev/null 2>&1 && fail "more: a full folder took another file"
[ $bad = 0 ] && echo "logs: they stay small, with their beginning and end"
exit $bad
