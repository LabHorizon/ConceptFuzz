#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

"${root}/tools/check.sh"

cmake --preset release
cmake --build --preset release
ctest --preset release

"${root}/tools/package_smoke.sh"
"${root}/tools/capture_demos.sh"
"${root}/tools/benchmark.sh"
"${root}/tools/run_corpus.sh"
"${root}/tools/downstream_corpus_smoke.sh"
