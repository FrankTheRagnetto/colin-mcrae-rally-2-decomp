#!/bin/bash
# ./check.sh "/path/to/your disc.cue" [work folder]
# Everything from zero: gets the compilers, takes the game apart from YOUR disc (which is only read), compiles every C
# file of decomp/ and compares it with the original, word for word, addresses included. Exit 0 = all identical.
# The work folder holds bytes of the game: it stays outside this repository.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"; cue="${1:?usage: ./check.sh "/path/to/your disc.cue" [work folder]}"
name="$(basename "$here")"; work="${2:-/tmp/$name-work}"; mkdir -p "$work"
export PSXKIT_TOOLCHAINS="$here/.cache/toolchains"; TC="$PSXKIT_TOOLCHAINS"; mkdir -p "$TC"
for c in python3 git curl patch clang llvm-mc llvm-objcopy; do
  command -v $c >/dev/null || { echo "missing: $c (needs python3, git, curl, patch, clang and llvm)"; exit 1; }
done

echo "== 1/3 tools"
[ -x "$here/.venv/bin/python" ] || python3 -m venv "$here/.venv"
"$here/.venv/bin/pip" install -q --disable-pip-version-check -r "$here/requirements.txt"
OLDGCC=https://github.com/decompals/old-gcc/releases/download/0.17
if [ ! -x "$TC/binutils/as" ]; then
  mkdir -p "$TC/binutils"
  curl -fsSL https://github.com/decompals/mips-binutils-2.6/releases/download/v0.3/binutils-2.6-linux.tar.gz | tar xz -C "$TC/binutils"
fi
for g in $(sed -n 's/^gcc //p' "$here/programs.txt"); do
  d="$TC/${g%-psx}-psx"  # the folder name the kit looks for
  [ -x "$d/as" ] && continue
  mkdir -p "$d"; curl -fsSL "$OLDGCC/$g.tar.gz" | tar xz -C "$d"
  cp -n "$TC/binutils/"* "$d/"
done
MASPSX=$(sed -n 's/^maspsx //p' "$here/programs.txt")
if [ ! -f "$TC/maspsx/.ready-$MASPSX" ]; then
  rm -rf "$TC/maspsx"; git clone -q https://github.com/mkst/maspsx "$TC/maspsx"; git -C "$TC/maspsx" checkout -q "$MASPSX"
  for p in "$here"/maspsx-*.patch; do [ -e "$p" ] && patch -s -d "$TC/maspsx" -p1 < "$p"; done
  touch "$TC/maspsx/.ready-$MASPSX"
fi

echo "== 2/3 taking the game apart (each program is rebuilt too, and must come out with the sha1 of your disc)"
while read -r kind prog path base; do
  [ "$kind" = program ] || continue
  opt=(--starts "$here/split-starts/$prog.txt"); [ "$base" = - ] || opt+=(--base "$base")
  echo "-- $prog"
  "$here/bin/psx-kit" split "$cue" --disc "$path" "$work/$prog" "${opt[@]}" </dev/null | head -1
done < "$here/programs.txt"

echo "== 3/3 compiling every C file and comparing it with the original"
exec "$here/.venv/bin/python" "$here/tools/check.py" "$work"
