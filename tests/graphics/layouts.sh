#!/usr/bin/env bash
# Copyright 2026 MetalSharp
# SPDX-License-Identifier: AGPL-3.0-only
#
# tests/graphics/layouts.sh: layouts.cpp with each engine: where a vertex's elements are, told by the program or left to Direct3D. A line
# for each way to make a pipeline. No window is opened. MAST names the package's command, if it is another one. LAYOUTS_DXC names a
# dxcompiler.dll by its path in Windows, as Z:\folder\dxcompiler.dll, for the two ways with shader model 6.
set -uo pipefail
cd "$(dirname "$0")/../.."
out=${OUT:-$PWD/build/tests/graphics/layouts}
mast=${MAST:-$PWD/build/mast.framework/Helpers/mast}
framework=$(cd "$(dirname "$mast")/.." && pwd)
rm -rf "${out:?}" && mkdir -p "$out"/{containers,translations,caches}
x86_64-w64-mingw32-g++ -O2 -Wall -static -fno-exceptions tests/graphics/layouts.cpp -o "$out/layouts.exe" -ld3d12 -ld3d11 -ldxgi -ldxguid -ld3dcompiler_47 || exit 1
export MAST_CONTAINERS=$out/containers MAST_TRANSLATIONS=$out/translations MAST_CACHES=$out/caches MAST_CHOICES=none MAST_LOGS=none MAST_AUDIO=null
bad=0
for engine in ${ENGINES:-Mullion D3DMetal}; do
  [ -d "$framework/Bridges/$engine" ] || { echo "layouts, $engine: not in the package"; continue; }
  [ "$engine" != D3DMetal ] || [ -d "$HOME/Library/Application Support/Mast/D3DMetal" ] || { echo "layouts, D3DMetal: not here"; continue; }
  for way in 12-told 12-appended 12-stream 12-library 12-library1 12-told6 12-appended6 11-told 11-appended; do
    MAST_BRIDGES=$engine perl -e 'alarm shift; exec @ARGV' 120 "$mast" run "$out/layouts.exe" $way ${LAYOUTS_DXC:+"$LAYOUTS_DXC"} 2> "$out/$engine-$way.err" | tr -d '\r' > "$out/$engine-$way.txt"
    if [ "${PIPESTATUS[0]}" = 0 ]; then echo "$engine, $(tail -1 "$out/$engine-$way.txt")"
    else echo "FAILED $engine, $way:"; tail -8 "$out/$engine-$way.txt"; tail -3 "$out/$engine-$way.err"; bad=1; fi
  done
done
[ $bad = 0 ] && echo "layouts: passed" || { echo "layouts: failed"; exit 1; }
