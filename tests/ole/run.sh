#!/usr/bin/env bash
# Copyright 2026 MetalSharp
# SPDX-License-Identifier: AGPL-3.0-only
#
# tests/ole/run.sh [PROGRAM...]: COM, OLE, automation, property values, RPC, accessibility and media: the programs beside it, or those
# named. `host/build.sh` comes first; MAST is the package's command, if it is another one. BITS=32 builds the programs
# for 32-bit Windows, where types.cpp has nothing to test: no type library is made there.
set -euo pipefail
cd "$(dirname "$0")/../.."
here=$PWD/tests/ole out=$PWD/build/tests/ole${BITS:-}
# With --kill-at a function that a 32-bit program exports has its plain name, by which it is asked for, without the size of its arguments.
[ "${BITS:-64}" = 32 ] && compiler="i686-w64-mingw32-g++ -Wl,--kill-at" || compiler=x86_64-w64-mingw32-g++
mast=${MAST:-$PWD/build/mast.framework/Helpers/mast}
rm -rf "$out" && mkdir -p "$out"
export MAST_CONTAINERS="$out/containers" MAST_TRANSLATIONS="$out/translations" MAST_CACHES="$out/caches" MAST_AUDIO=null
cd "$out"        # the programs write files where they are started
failed=0
[ $# != 0 ] || set -- $(cd "$here" && ls *.cpp | sed 's/\.cpp$//' | { [ "${BITS:-64}" = 32 ] && grep -v '^types$' || cat; })
for name in "$@"; do
  $compiler -O2 -Wall -Wno-missing-field-initializers -static "$here/$name.cpp" -o "$out/$name.exe" -lpropsys -loleaut32 -lole32 -lrpcrt4 -lruntimeobject -luuid -loleacc -luiautomationcore -lmfplat -lmf -lmfreadwrite -lmfuuid -ldxva2 -lesent -lfontsub -lwinusb -lgdi32 -lshlwapi -liphlpapi
  # remote.exe has a DLL of proxies, which its manifest names, and beside it there are one without a manifest and both for the other kind of processor.
  if [ "$name" = remote ]; then
    mkdir -p "$out/other"
    for bits in 64 32; do
      [ $bits = 32 ] && c="i686-w64-mingw32-g++ -Wl,--kill-at" r=i686-w64-mingw32-windres || { c=x86_64-w64-mingw32-g++; r=x86_64-w64-mingw32-windres; }
      [ $bits = "${BITS:-64}" ] && to=$out || to=$out/other
      echo '1 24 "manifest.xml"' > "$to/remote.rc" && $r -I "$here/remote" "$to/remote.rc" "$to/manifest.o"
      $c -O2 -Wall -static -shared "$here/remote/ps.cpp" -o "$to/remote_ps.dll" -lole32 -lrpcrt4 -luuid
      $c -O2 -Wall -static "$here/remote.cpp" "$to/manifest.o" -o "$to/remote.exe" -lole32 -loleaut32 -luuid
      $c -O2 -Wall -static "$here/remote.cpp" -o "$to/plain.exe" -lole32 -loleaut32 -luuid
    done
  fi
  echo "$name"
  timeout 120 "$mast" run "$out/$name.exe" > "$out/$name.txt" 2>&1 || true
  cat "$out/$name.txt"
  want=$(sed -n 's/^static const Test tests\[\] = //p' "$here/$name.cpp" | grep -o '{ "' | wc -l | tr -d ' ')
  if [ "$(grep -c ': done, 0 failed' "$out/$name.txt")" = "$want" ]; then echo "  ok"; else echo "  FAILED"; failed=$((failed + 1)); fi
done
[ "$failed" = 0 ] && echo "ole: passed" || { echo "ole: $failed failed"; exit 1; }
