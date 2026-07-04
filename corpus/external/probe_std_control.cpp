// ConceptFuzz++ external probe: CONTROL GROUP -- the C++ standard library (libc++).
//
// Probes constrained std::ranges entry points (plus classic std::accumulate for
// contrast) with "conforming but inconvenient" archetypes. Baseline expectation:
// modern constrained APIs either work or reject cleanly at the concept boundary.
//
// Build:  c++ -std=c++20 -I <repo>/include corpus/external/probe_std_control.cpp
// Toolchain observed: Apple clang 17.0.0 (clang-1700.3.19.1), _LIBCPP_VERSION 200100.
// Note: std::ranges::fold_left is C++23 (__cpp_lib_ranges_fold absent at -std=c++20
// on this toolchain), so std::accumulate stands in as the fold entry point.

#include <conceptfuzz/archetypes/ranges.hpp>

#include <algorithm>
#include <array>
#include <cstdio>
#include <iterator>
#include <numeric>
#include <vector>
#include <version>

namespace arch = cf::archetypes;

static void report(const char *name, bool ok, const char *why = "") {
    std::printf("PROBE %s: %s%s\n", name, ok ? "ok" : "FAILED: ", ok ? "" : why);
}

int main() {
    std::printf("libc++ _LIBCPP_VERSION=%d\n", _LIBCPP_VERSION);

    // P1: std::ranges::distance over a range whose sentinel type != iterator type.
    {
        arch::non_common_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
        report("ranges_distance_noncommon", std::ranges::distance(r) == 4,
               "distance != 4");
    }

    // P2: std::ranges::distance over a single-pass input range; also verifies the
    // documented single-pass contract: a second begin() yields an exhausted range.
    {
        arch::single_pass_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
        auto first = std::ranges::distance(r);
        auto second = std::ranges::distance(r);  // range already consumed
        report("ranges_distance_single_pass", first == 4 && second == 0,
               "expected 4 then 0");
    }

    // P3: std::ranges::min_element over a multi-pass forward range with a
    // non-common sentinel (begin/end differ in type).
    {
        arch::non_common_forward_range<int, 4> r(std::array<int, 4>{7, 2, 9, 4});
        auto it = std::ranges::min_element(r);
        report("ranges_min_element_noncommon_forward", it != std::ranges::end(r) && *it == 2,
               "min != 2");
    }

    // P4: std::ranges::copy from a range whose iterators dereference to a proxy
    // object (proxy_ref<int>), not int&.
    {
        arch::proxy_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
        std::vector<int> out;
        std::ranges::copy(r, std::back_inserter(out));
        report("ranges_copy_proxy", out == std::vector<int>{1, 2, 3, 4},
               "copied values wrong");
    }

    // P5: classic std::accumulate (fold stand-in) over a common input range.
    {
        arch::common_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
        report("accumulate_common_input", std::accumulate(r.begin(), r.end(), 0) == 10,
               "sum != 10");
    }

    return 0;
}

// ---- probes that do NOT compile (reproduce with -DPROBE_<NAME>) ----

// P6: std::ranges::min_element requires forward_range; a single-pass input range
// is rejected CLEANLY at the constraint boundary (overload removed, the diagnostic
// names the unsatisfied constraint). First error line observed (Apple clang 17):
//   probe_std_control.cpp:91:11: error: no matching function for call to object of
//   type 'const __min_element'
// followed by:
//   note: candidate template ignored: constraints not satisfied
//   note: because 'cf::archetypes::single_pass_input_range<> &' does not satisfy 'forward_range'
//   note: because 'iterator_t<...>' (aka 'ref_input_iterator<int>') does not satisfy 'forward_iterator'
#if defined(PROBE_MIN_ELEMENT_SINGLE_PASS)
void probe_min_element_single_pass() {
    arch::single_pass_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
    (void)std::ranges::min_element(r);
}
#endif

// P7: classic std::accumulate over a non-common range (sentinel type != iterator
// type). The unconstrained pre-ranges signature accumulate(It, It, T) rejects it
// at template argument deduction -- no concept is named, but the failure is still
// at the call boundary, not inside the body. First error line observed (Apple clang 17):
//   probe_std_control.cpp:106:12: error: no matching function for call to 'accumulate'
// followed by:
//   note: candidate template ignored: deduced conflicting types for parameter
//   '_InputIterator' ('ref_input_iterator<int>' vs. 'non_common_sentinel<ref_input_iterator<int>>')
#if defined(PROBE_ACCUMULATE_NONCOMMON)
int probe_accumulate_noncommon() {
    arch::non_common_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
    return std::accumulate(r.begin(), r.end(), 0);
}
#endif
