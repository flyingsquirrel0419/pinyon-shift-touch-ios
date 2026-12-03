#!/usr/bin/env bash
set -euo pipefail
ulimit -c 0
root=$(cd "$(dirname "$0")/.." && pwd)
src=$(cd "${1:?usage: tests/run.sh /path/to/patched-ios-port}" && pwd)
out=$(mktemp -d)
trap 'rm -rf -- "$out"' EXIT
c++ -std=c++20 -Wall -Wextra -Werror -I"$root/tests/fake" -I"$src/src" \
  "$src/src/ui/touch_pad.cpp" "$root/tests/touch_editor_test.cpp" -o "$out/test"
"$out/test" "$out/layout.txt"
