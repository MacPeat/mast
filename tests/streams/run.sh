#!/usr/bin/env bash
# Copyright 2026 MetalSharp
# SPDX-License-Identifier: AGPL-3.0-only
#
# tests/streams/run.sh: the C++ stream classes of <iostream.h>, which msvcirt.dll, msvcrt20.dll and msvcrt40.dll have. streams.cpp is a program of
# Microsoft's ABI that uses them all, derives classes from them and looks into its objects. expected.txt is what it says with Microsoft's own
# msvcirt.dll 6.0.8168.0, which was only run and isn't here. That one is for 32-bit programs; the same is expected of the 64-bit one, for which
# there is no reference. MAST names another mast than build/mast.framework's.
#
# With MSVCIRT=/path/to/msvcirt.dll of Microsoft's, it makes expected.txt anew: `MSVCIRT=... tests/streams/run.sh`.
set -euo pipefail
# What the program says has bytes that are no UTF-8.
export LC_ALL=C
cd "$(dirname "$0")/../.."
here=$PWD/tests/streams out=$PWD/build/tests/streams
rm -rf "$out" && mkdir -p "$out"
mast=${MAST:-$PWD/build/mast.framework/Helpers/mast}
export MAST_TRANSLATIONS="$out/translations" MAST_CACHES="$out/caches" MAST_AUDIO=null MAST_LOGS=none MAST_CHOICES=none
llvm=/opt/homebrew/opt/llvm/bin
clang=$(command -v $llvm/clang++ || command -v clang++)
nm=$(command -v $llvm/llvm-nm || command -v llvm-nm)
dlltool=$(command -v $llvm/llvm-dlltool || command -v llvm-dlltool)
parts=(constants numbers floats texts extraction unformatted buffers calls locking finer state memory files standard predefined report)

# library NAME FILE: an import library of this DLL with the names in the file.
library() { { echo "LIBRARY $1.dll"; echo EXPORTS; cat "$2"; } > "$at/$1.def"; "$dlltool" -m $machine -d "$at/$1.def" -l "$at/lib$1.a"; }
build() { # the DLL that the classes are from
  local cpu=i686 machine=i386 entry=_entry under='^_' gcc libs
  [ "$bits" = 32 ] || { cpu=x86_64 machine=i386:x86-64 entry=entry under='^ '; }
  gcc=$cpu-w64-mingw32
  "$clang" --target=$cpu-pc-windows-msvc -O1 -fno-exceptions -fno-rtti -mno-stack-arg-probe -fno-sized-deallocation -fno-threadsafe-statics -fms-extensions \
    -Wall -Wno-inconsistent-missing-override -Wno-unused -c "$here/streams.cpp" -o "$at/streams.o"
  # The list of handlers that Windows would check, which this linker doesn't make into the image's table.
  [ "$bits" = 64 ] || $gcc-objcopy -R .sxdata "$at/streams.o"
  "$nm" -u "$at/streams.o" | awk '{print $NF}' | sed -e 's/^__imp_//' -e "s/$under//" | sort -u | grep -v '@feat' > "$at/needs"
  # The classes' names begin with ?, but for new and delete.
  grep '^?' "$at/needs" | grep -v '^??[23]@' > "$at/classes"
  grep -vFx -f "$at/classes" "$at/needs" > "$at/plain"
  if [ "$1" = msvcirt ]; then library msvcirt "$at/classes"; library msvcrt "$at/plain"; libs=("$at/libmsvcirt.a" "$at/libmsvcrt.a")
  else
    # The protected get came after Visual C++ 2.
    local later='?get@istream@@IAEAAV1@PADHH@Z'
    if [ "$1" = msvcrt20 ]; then echo "$later" > "$at/classes"; library msvcirt "$at/classes"; else : > "$at/classes"; fi
    grep -vFx -f "$at/classes" "$at/needs" > "$at/plain" || true
    library "$1" "$at/plain"
    libs=("$at"/lib*.a)
  fi
  $gcc-ld -o "$at/streams.exe" -e $entry --subsystem console "$at/streams.o" "${libs[@]}" 2>&1 | grep -v 'warning: resolving\|stdcall-fixup' || true
}
one() { # bits, the DLL
  local bits=$1 at=$out/$1-$2 part
  mkdir -p "$at/containers"
  export MAST_CONTAINERS="$at/containers"
  build "$2"
  if [ -n "${MSVCIRT:-}" ]; then perl -pi -e 's/msvcirt\.dll/msirt60.dll/g' "$at/streams.exe"; fi
  # Each part is a run of its own in a folder of its own, so that one that stops the program takes no other with it.
  for part in "${parts[@]}"; do
    mkdir -p "$at/$part"
    cp "$at/streams.exe" "$at/$part/"
    [ -z "${MSVCIRT:-}" ] || cp "$MSVCIRT" "$at/$part/msirt60.dll"
    printf '12 word rest of line\nsecond words\n' | (cd "$at/$part" && perl -e 'alarm 100; exec @ARGV' "$mast" run streams.exe $part) 2> "$at/$part.err" | tr -d '\r' > "$at/$part.txt" || echo "exit code $?" >> "$at/$part.txt"
  done
  # dbp says where the object is, which is another place in each run.
  for part in "${parts[@]}"; do cat "$at/$part.txt"; echo; done | sed 's/this=[0-9A-F]*/this=.../' > "$at/said.txt"
}
if [ -n "${MSVCIRT:-}" ]; then one 32 msvcirt; cp "$out/32-msvcirt/said.txt" "$here/expected.txt"; wc -l "$here/expected.txt"; exit; fi
# Lines with addresses, which are wider in a 64-bit program: wide.txt has what they are there.
addresses='^  address:\|(const void \*)0:\|()=0000'
runs=("32 msvcirt" "64 msvcirt" "32 msvcrt40" "32 msvcrt20")
pids=() answer=0
for r in "${runs[@]}"; do one $r > "$out/${r/ /-}.log" 2>&1 & pids+=($!); done
for i in "${!runs[@]}"; do
  wait "${pids[$i]}" || true
  name=${runs[$i]/ /-}
  if [[ $name = 64-* ]]; then { grep -v "$addresses" "$here/expected.txt"; cat "$here/wide.txt"; } > "$out/$name.expected"
    { grep -v "$addresses" "$out/$name/said.txt"; grep "$addresses" "$out/$name/said.txt"; } > "$out/$name.said" || true
  else cp "$here/expected.txt" "$out/$name.expected"; cp "$out/$name/said.txt" "$out/$name.said"; fi
  if diff "$out/$name.expected" "$out/$name.said" > "$out/$name.diff"; then echo "  ${name/-/-bit }: passed"
  else echo "  ${name/-/-bit }: FAILED"; cat "$out/$name.log"; head -40 "$out/$name.diff" 2>/dev/null | cut -c1-300; answer=1; fi
done
[ $answer = 0 ] && echo "old C++ streams: all passed" || echo "old C++ streams: FAILED"
exit $answer
