#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
install_dir="${root}/build/install"
build_dir="${root}/build/downstream-corpus"
out="${root}/build/downstream-corpus-report.md"

cmake --preset debug >/dev/null
cmake --build --preset debug >/dev/null
cmake --install "${root}/build/debug" --prefix "${install_dir}" >/dev/null

rm -rf "${build_dir}"
cmake -S "${root}/corpus/downstream" -B "${build_dir}" \
    -DCMAKE_PREFIX_PATH="${install_dir}" \
    -DCMAKE_BUILD_TYPE=Debug >/dev/null
cmake --build "${build_dir}" >/dev/null

"${build_dir}/downstream_corpus" >"${out}"

printf 'Downstream corpus report written to %s\n' "${out}"
