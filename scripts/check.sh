#!/usr/bin/env bash
# Compile every solution in the repo.
#   00-start-here/, dsa/, cp-templates/ -> compile and run (self-tests with assert, must exit 0)
#   competitive-programming/   -> compile only (these read from stdin)
# Usage: bash scripts/check.sh            (needs g++ with C++17)
set -u
cd "$(dirname "$0")/.."

CXX=${CXX:-g++}
FLAGS="-std=c++17 -O2 -Wall -Wextra -Wno-unused-result -Wno-sign-compare"
OUT=$(mktemp -d)
fail=0; ran=0; built=0

for f in $(find 00-start-here dsa cp-templates -name '*.cpp' | sort); do
  bin="$OUT/run"
  if ! $CXX $FLAGS "$f" -o "$bin" 2>"$OUT/err"; then
    echo "::error file=$f::compile failed"; cat "$OUT/err"; fail=1; continue
  fi
  if ! timeout 20 "$bin" >"$OUT/out" 2>&1; then
    echo "::error file=$f::self-test failed"; cat "$OUT/out"; fail=1; continue
  fi
  ran=$((ran + 1))
done

for f in $(find competitive-programming \( -name '*.cpp' -o -name '*.c' \) | sort); do
  case "$f" in
    *.c) cc=${CC:-gcc}; std="-std=c11" ;;
    *)   cc=$CXX;       std="-std=c++17" ;;
  esac
  if ! $cc $std -fsyntax-only -w "$f" 2>"$OUT/err"; then
    echo "::error file=$f::compile failed"; cat "$OUT/err"; fail=1; continue
  fi
  built=$((built + 1))
done

echo "Ran $ran self-tested programs, compiled $built contest solutions."
rm -rf "$OUT"
exit $fail
