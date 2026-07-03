#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
out="${root}/build/demo-transcript.md"

cmake --preset debug >/dev/null
cmake --build --preset debug >/dev/null

mkdir -p "${root}/build"

cat > "${out}" <<'MD'
# ConceptFuzz++ Demo Transcript

This transcript is generated from the current demo executables.

MD

append_demo() {
    local title="$1"
    local exe="$2"
    {
        printf '## %s\n\n' "${title}"
        printf '```txt\n'
        "${exe}"
        printf '\n```\n\n'
    } >> "${out}"
}

append_demo "Range Assumptions" "${root}/build/debug/conceptfuzzpp_bad_ranges"
append_demo "Range Lifetime Assumptions" "${root}/build/debug/conceptfuzzpp_bad_range_lifetimes"
append_demo "Value Assumptions" "${root}/build/debug/conceptfuzzpp_bad_values"
append_demo "Compile-Time Value Assumptions" "${root}/build/debug/conceptfuzzpp_bad_compiletime"
append_demo "Exception-Safety Value Assumptions" "${root}/build/debug/conceptfuzzpp_bad_exceptions"
append_demo "Container Assumptions" "${root}/build/debug/conceptfuzzpp_bad_containers"
append_demo "Concurrency Assumptions" "${root}/build/debug/conceptfuzzpp_bad_concurrency"
append_demo "String Assumptions" "${root}/build/debug/conceptfuzzpp_bad_strings"
append_demo "Numeric Assumptions" "${root}/build/debug/conceptfuzzpp_bad_numerics"
append_demo "Callable Assumptions" "${root}/build/debug/conceptfuzzpp_bad_callables"
append_demo "Allocator Assumptions" "${root}/build/debug/conceptfuzzpp_bad_allocators"
append_demo "Iterator Assumptions" "${root}/build/debug/conceptfuzzpp_bad_iterators"
append_demo "Report Formats" "${root}/build/debug/conceptfuzzpp_report_formats"
append_demo "Adapter Showcase" "${root}/build/debug/conceptfuzzpp_adapter_showcase"
append_demo "Fix Patterns" "${root}/build/debug/conceptfuzzpp_fix_patterns"
append_demo "Poster Hooks" "${root}/build/debug/conceptfuzzpp_poster_hooks"
append_demo "Diagnostics Showcase" "${root}/build/debug/conceptfuzzpp_diagnostics_showcase"
append_demo "Property Showcase" "${root}/build/debug/conceptfuzzpp_property_showcase"

printf 'Transcript written to %s\n' "${out}"
