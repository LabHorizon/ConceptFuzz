#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="${root}/build/benchmark"
out="${build_dir}/benchmark.md"

mkdir -p "${build_dir}"

measure() {
    local name="$1"
    shift
    local start end elapsed log
    log="${build_dir}/$(printf '%s' "${name}" | tr ' /' '__').log"
    start="$(python3 - <<'PY'
import time
print(time.perf_counter())
PY
)"
    if ! "$@" >"${log}" 2>&1; then
        cat "${log}"
        return 1
    fi
    end="$(python3 - <<'PY'
import time
print(time.perf_counter())
PY
)"
    elapsed="$(python3 - <<PY
start = float("${start}")
end = float("${end}")
print(f"{end - start:.3f}")
PY
)"
    printf '| %s | %s |\n' "${name}" "${elapsed}" >> "${out}"
}

cat > "${out}" <<'MD'
# ConceptFuzz++ Benchmark Snapshot

| Step | Seconds |
|---|---:|
MD

measure "configure debug preset" cmake --preset debug
measure "build debug preset" cmake --build --preset debug
measure "ctest debug preset" ctest --preset debug
measure "range demo" "${root}/build/debug/conceptfuzzpp_bad_ranges"
measure "range lifetime demo" "${root}/build/debug/conceptfuzzpp_bad_range_lifetimes"
measure "compile-time value demo" "${root}/build/debug/conceptfuzzpp_bad_compiletime"
measure "exception value demo" "${root}/build/debug/conceptfuzzpp_bad_exceptions"
measure "container demo" "${root}/build/debug/conceptfuzzpp_bad_containers"
measure "concurrency demo" "${root}/build/debug/conceptfuzzpp_bad_concurrency"
measure "string demo" "${root}/build/debug/conceptfuzzpp_bad_strings"
measure "numeric demo" "${root}/build/debug/conceptfuzzpp_bad_numerics"
measure "iterator demo" "${root}/build/debug/conceptfuzzpp_bad_iterators"
measure "report format demo" "${root}/build/debug/conceptfuzzpp_report_formats"
measure "adapter showcase demo" "${root}/build/debug/conceptfuzzpp_adapter_showcase"
measure "fix patterns demo" "${root}/build/debug/conceptfuzzpp_fix_patterns"
measure "poster hooks demo" "${root}/build/debug/conceptfuzzpp_poster_hooks"
measure "diagnostics showcase demo" "${root}/build/debug/conceptfuzzpp_diagnostics_showcase"
measure "property showcase demo" "${root}/build/debug/conceptfuzzpp_property_showcase"
measure "corpus runner" "${root}/build/debug/conceptfuzzpp_corpus_real_world"
measure "friendly baseline corpus" "${root}/build/debug/conceptfuzzpp_corpus_friendly_baselines"

printf '\nBenchmark written to %s\n' "${out}"
