#!/usr/bin/env bash
# Copyright 2026 MetalSharp
# SPDX-License-Identifier: AGPL-3.0-only
#
# tests/oldcrt/run.sh: the C runtimes of the nineties, crtdll.dll, msvcrt20.dll and msvcrt40.dll. A 32-bit program for each starts with it as its only
# C runtime, and one in each width calls what the Universal runtime left out. MAST names another mast than build/mast.framework's.
set -euo pipefail
cd "$(dirname "$0")/../.."
here=$PWD/tests/oldcrt out=$PWD/build/tests/oldcrt
rm -rf "$out" && mkdir -p "$out"
mast=${MAST:-$PWD/build/mast.framework/Helpers/mast}
export MAST_TRANSLATIONS="$out/translations" MAST_CACHES="$out/caches" MAST_AUDIO=null MAST_LOGS=none MAST_CHOICES=none
run() { (cd "$at" && perl -e 'alarm 100; exec @ARGV' "$mast" run "$@") 2>&1 | tr -d '\r' || true; }
said() { if [[ $got == "$1: "*" checks, 0 failed" ]]; then echo "  $bits-bit $1: passed"; else printf '  %s-bit %s: FAILED\n%s\n' "$bits" "$1" "$got"; failed=1; fi; }
one() {
  local bits=$1 at=$out/$1 failed=0 got gcc=x86_64-w64-mingw32-gcc d
  [ "$bits" = 64 ] || gcc=i686-w64-mingw32-gcc
  export MAST_CONTAINERS="$at/containers"
  mkdir -p "$at"
  $gcc -O1 -Wall -Wno-incompatible-pointer-types "$here/old.c" -o "$at/old.exe"
  got=$(printf 'a line\n\n' | run old.exe); said old
  [ "$bits" = 64 ] || for d in crtdll msvcrt20 msvcrt40; do
    $gcc -O1 -Wall -fno-builtin -nostdlib -DNAME="\"$d\"" $([ $d != crtdll ] || echo -DCRTDLL) "$here/start.c" -o "$at/$d.exe" -l$d -lkernel32
    got=$(run "$d.exe" first "and second"); said $d
  done
  return $failed
}
one 64 > "$out/64.log" 2>&1 & first=$!
one 32 > "$out/32.log" 2>&1 & second=$!
answer=0
wait $first || answer=1
wait $second || answer=1
cat "$out/64.log" "$out/32.log"
[ $answer = 0 ] && echo "old C runtimes: all passed" || echo "old C runtimes: FAILED"
exit $answer
