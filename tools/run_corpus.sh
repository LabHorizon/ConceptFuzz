#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
md="${root}/build/corpus-report.md"
json="${root}/build/corpus-report.json"
csv="${root}/build/corpus-report.csv"
summary="${root}/build/corpus-summary.txt"
analysis="${root}/build/corpus-analysis.md"
exe="${root}/build/debug/conceptfuzzpp_corpus_real_world"
friendly="${root}/build/debug/conceptfuzzpp_corpus_friendly_baselines"
friendly_md="${root}/build/corpus-friendly-baselines.md"

cmake --preset debug >/dev/null
cmake --build --preset debug --target conceptfuzzpp_corpus_real_world conceptfuzzpp_corpus_friendly_baselines >/dev/null

mkdir -p "${root}/build"
"${exe}" markdown >"${md}"
"${exe}" json >"${json}"
"${exe}" csv >"${csv}"
"${exe}" summary >"${summary}"
"${friendly}" >"${friendly_md}"

python3 -m json.tool "${json}" >/dev/null
python3 "${root}/tools/analyze_corpus.py" "${csv}" "${analysis}"
python3 "${root}/tools/render_corpus_charts.py" "${csv}" "${root}/build"

printf 'Corpus reports written to:\n'
printf '  %s\n' "${md}"
printf '  %s\n' "${json}"
printf '  %s\n' "${csv}"
printf '  %s\n' "${summary}"
printf '  %s\n' "${analysis}"
printf '  %s\n' "${friendly_md}"
printf '  %s\n' "${root}/build/corpus-suite-failures.svg"
printf '  %s\n' "${root}/build/corpus-family-cases.svg"
