// ConceptFuzz++ external evidence: Abseil 20240722.0 (4447c7562e3bc702ade25105912dce503f0c4010)
// absl/algorithm/container.h -- container-algorithm wrappers probed with archetypes.
//
// Build (runnable probes only):
//   c++ -std=c++20 -I <conceptfuzz>/include -I <abseil-cpp repo root> probe_abseil.cpp
// Reproduce a non-compiling probe by adding its -DPROBE_<NAME> flag.
// Toolchain: AppleClang 17 / libc++, macOS.

#include <conceptfuzz/archetypes/iterators.hpp>
#include <conceptfuzz/archetypes/ranges.hpp>

#include "absl/algorithm/container.h"

#include <array>
#include <cstdio>

namespace arch = cf::archetypes;

// Minimal holder exposing the existing proxy_forward_iterator archetype as a range.
struct proxy_forward_range {
    std::array<int, 4> v{3, 1, 4, 2};
    arch::proxy_forward_iterator<int> begin() { return arch::proxy_forward_iterator<int>(v.data()); }
    arch::proxy_forward_iterator<int> end() {
        return arch::proxy_forward_iterator<int>(v.data() + v.size());
    }
};

// PROBE_DISTANCE_CONST_ITERATION: absl::c_distance(const C&) requires const-iterable
// containers; a conforming mutable-only input range is rejected. The rejection is a
// clean SFINAE failure at the call site (substitution failure in the declared return
// type), not a diagnostic wall. First error:
//   probe_abseil.cpp: error: no matching function for call to 'c_distance'
//   container.h:152:5: note: candidate template ignored: substitution failure
//     [with C = common_input_range<int, 4>]: no matching function for call to 'begin'
#if defined(PROBE_DISTANCE_CONST_ITERATION)
static auto probe_distance_const_iteration() {
    arch::common_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
    return absl::c_distance(r);
}
#endif

// PROBE_MIN_ELEMENT_NONCOMMON: absl::c_min_element assumes begin(c) and end(c) have
// the same type (common range) -- undeclared; errors deep inside the helper c_end,
// whose return type is hardcoded to the iterator type. First error:
//   container.h:108:10: error: no viable conversion from returned value of type
//     'decltype(__c.end())' (aka 'non_common_sentinel<ref_forward_iterator<int>>') to
//     function return type 'ContainerIter<...>' (aka 'ref_forward_iterator<int>')
#if defined(PROBE_MIN_ELEMENT_NONCOMMON)
static auto probe_min_element_noncommon() {
    arch::non_common_forward_range<int, 4> r(std::array<int, 4>{3, 1, 4, 2});
    return absl::c_min_element(r);
}
#endif

// PROBE_MIN_ELEMENT_INPUT_CATEGORY: absl::c_min_element forwards to std::min_element,
// which demands Cpp17ForwardIterator; a conforming C++20 input(-only) range is
// rejected by a static_assert two layers down, inside libc++. First error:
//   libc++ __algorithm/min_element.h:54:7: error: static assertion failed ...
//     std::min_element requires a ForwardIterator
#if defined(PROBE_MIN_ELEMENT_INPUT_CATEGORY)
static auto probe_min_element_input_category() {
    arch::proxy_input_range<int, 4> r(std::array<int, 4>{3, 1, 4, 2});
    return absl::c_min_element(r);
}
#endif

// PROBE_ACCUMULATE_CONST_ITERATION: absl::c_accumulate(const Sequence&, T&&) has no
// SFINAE guard; a mutable-only input range errors inside the function body. First error:
//   container.h:1703:26: error: no matching function for call to 'c_begin'
#if defined(PROBE_ACCUMULATE_CONST_ITERATION)
static auto probe_accumulate_const_iteration() {
    arch::common_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
    return absl::c_accumulate(r, 0);
}
#endif

// PROBE_COPY_CONST_ITERATION: absl::c_copy(const InputSequence&, OutputIterator) also
// requires const-iterability, so proxy/single-pass input ranges never reach std::copy;
// the error is in the function body. First error:
//   container.h:496:20: error: no matching function for call to 'c_begin'
#if defined(PROBE_COPY_CONST_ITERATION)
static int *probe_copy_const_iteration(int *out) {
    arch::proxy_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
    return absl::c_copy(r, out);
}
#endif

int main() {
    // c_min_element with proxy references (forward category): compiles and runs.
    {
        proxy_forward_range r;
        auto it = absl::c_min_element(r);
        int got = *it;
        std::printf("PROBE min_element_proxy_forward: %s\n",
                    got == 1 ? "ok" : "FAILED: wrong minimum");
    }
    return 0;
}
