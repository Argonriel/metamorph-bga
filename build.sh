#!/bin/bash
# Called from the project root. No installs or package-manager changes.
set -euo pipefail
compiler=${CXX:-c++}
flags=(-ffast-math -O3 -std=c++17)
libs=(-lcairo)
if [[ $(uname -s) == Darwin ]]; then
  if command -v brew >/dev/null && brew --prefix cairo >/dev/null 2>&1; then
    libs=("-L$(brew --prefix cairo)/lib" -lcairo)
  fi
  if [[ $("$compiler" --version) == *clang* ]]; then
    if command -v brew >/dev/null && [[ -f "$(brew --prefix libomp 2>/dev/null)/lib/libomp.dylib" ]]; then
      flags+=(-Xpreprocessor -fopenmp)
      libs+=("-L$(brew --prefix libomp)/lib" -lomp)
    else
      echo "Using serial rendering. Install libomp to enable parallel rendering." >&2
      flags+=(-Wno-unknown-pragmas)
    fi
  else
    flags+=(-fopenmp)
  fi
else
  flags+=(-fopenmp)
  libs=(-l:libcairo.so.2)
fi
"$compiler" "${flags[@]}" src/film.cpp -o "$1" "${libs[@]}"
