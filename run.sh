#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/src/modules/individual"
cp tests/json_fixture.hpp "$tmp/src/json.hpp"
cp src/modules/individual/variant_mine.hpp "$tmp/src/modules/individual/variant_mine.hpp"
cp tests/test.cpp "$tmp/test.cpp"
printf '#include "src/modules/individual/variant_mine.hpp"\n' > "$tmp/module_under_test.hpp"
g++ -std=c++17 -Wall -Wextra -pedantic "$tmp/test.cpp" -o "$tmp/test"
"$tmp/test"
