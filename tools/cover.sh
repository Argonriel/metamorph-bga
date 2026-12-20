#!/usr/bin/env bash
# Run from any directory. Keep all title artwork out of the film itself.
set -euo pipefail
cd "$(dirname "$0")/.."
root=$PWD
mkdir -p work renders
work=$(mktemp -d "$root/work/cover.XXXXXX")
trap 'rm -rf "$work"' EXIT
cp -R src "$work/src"
cp takes/B/whorl.h "$work/src/"
cp tools/cover.h "$work/src/run.h"
(cd "$work" && bash "$root/build.sh" "$work/still")
export BUBBLES="" SHAPE=2 SURGE=A BIRD=3 WING=3 DUET=3
unset METAMORPH_INK
"$work/still" artwork/metamorph.png renders/Metamorph_Ginkgo_Still_4K.png renders/Metamorph_Ginkgo_Cover_4K.png
printf 'Saved %s\n' renders/Metamorph_Ginkgo_{Still,Cover}_4K.png
