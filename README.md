# ConceptFuzz++

ConceptFuzz++ is a header-only C++20/23 library that fuzzes the *type space* of generic code: it instantiates your algorithm with conforming-but-inconvenient archetype types (single-pass ranges, proxy references, move-only callables, failing allocators) and reports the hidden assumption behind each failure.

Concepts check that expressions compile, not that your code respects their semantics — and friendly tests with `std::vector<int>` never exercise the types that do conform but are inconvenient.

<!-- Badge goes live once the repository is published at this URL. -->
![CI](https://github.com/Satwik-Sinha/conceptfuzzpp/actions/workflows/ci.yml/badge.svg)

## Example

This function constrains on `input_range` but silently assumes the range can be consumed twice. `std::vector<int>` passes; a conforming single-pass range does not.

```cpp
#include <conceptfuzz/conceptfuzz.hpp>
#include <array>
#include <iostream>
#include <ranges>

template <std::ranges::input_range range>
int sum_twice(range &xs) {
    int out = 0;
    for (auto x : xs) out += x;
    for (auto x : xs) out += x;  // hidden assumption: multi-pass
    return out;
}

int main() {
    std::cout << cf::check<cf::ranges::input_suite>(
        "bad assumption: input ranges are reusable",
        []<class tag>(tag) {
            using range = typename tag::type;
            range xs{std::array<int, 4>{1, 2, 3, 4}};
            cf::expect(sum_twice(xs) == 20, "single-pass range cannot be consumed twice");
        });
}
```

Output (captured verbatim from `examples/bad_ranges.cpp` in `build/demo-transcript.md`):

```txt
bad assumption: input ranges are reusable: 10/11 passed
  cf::archetypes::single_pass_input_range<>: single-pass range cannot be consumed twice
    assumption: input ranges may be single-pass and cannot be consumed twice
    try: cache the values or require std::ranges::forward_range for multi-pass algorithms
```

Every failure names the model, the failed property, the likely hidden assumption, and a fix direction. Reports also format as Markdown, JSON, and JUnit-style XML.

## Suites

| Family | Suites | What it fuzzes |
|---|---|---|
| Ranges | `cf::ranges::input_suite`, `forward_suite`, `sized_suite`, `lifetime_suite` | single-pass, non-common sentinels, proxy references, move-only, sized/non-sized, non-borrowed temporaries |
| Iterators | `cf::iterator::input_suite`, `forward_suite`, `random_access_suite`, `output_suite` | proxy references, random-access-but-non-contiguous, output-only, throwing increment |
| Values | `cf::regular::value_suite` | move-only, non-default-constructible, explicit-conversion, throwing-move values |
| Compile time | `cf::compiletime::value_suite` | literal versus runtime-only regular values |
| Exceptions | `cf::exception::value_suite` | throwing copy/equality/ordering boundaries |
| Containers | `cf::container::sequence_suite` | non-contiguous, move-only, throwing-insertion sequences |
| Strings | `cf::strings::string_suite` | missing `c_str`, move-only, throwing append |
| Numerics | `cf::numeric::arithmetic_suite` | explicit conversion, move-only, throwing division |
| Callables | `cf::callable::invocable_suite` | move-only, non-const-call, lvalue-only, throwing calls |
| Allocators | `cf::allocator::allocator_suite` | stateful, non-propagating, failing allocation |
| Concurrency | `cf::concurrency::lockable_suite` | failing `try_lock`, throwing lock/unlock |

## Install

Installed CMake package:

```cmake
find_package(conceptfuzzpp 0.1.0 REQUIRED)
target_link_libraries(my_tests PRIVATE conceptfuzzpp::conceptfuzzpp)
```

Vendored subdirectory:

```cmake
add_subdirectory(third_party/conceptfuzzpp)
target_link_libraries(my_tests PRIVATE conceptfuzzpp::conceptfuzzpp)
```

FetchContent:

```cmake
include(FetchContent)
FetchContent_Declare(conceptfuzzpp
    GIT_REPOSITORY https://github.com/Satwik-Sinha/conceptfuzzpp.git
    GIT_TAG v0.1.0)
FetchContent_MakeAvailable(conceptfuzzpp)
target_link_libraries(my_tests PRIVATE conceptfuzzpp::conceptfuzzpp)
```

## Build and test from source

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/conceptfuzzpp_poster_hooks   # friendly tests pass, then 10 intentional type-space failures
```

`./tools/verify_all.sh` runs the full local verification sequence (debug and release builds, CTest, package install smoke test, corpus runs, transcript and benchmark capture).

## Documentation

- [User guide](docs/user-guide.md) — workflow, choosing a suite, writing properties, framework adapters
- [One-page API](docs/one-page-api.md) — the whole surface on one page
- [Assumption catalog](docs/assumption-catalog.md) — the hidden assumptions each archetype targets
- [Known limitations](docs/known-limitations.md) — what ConceptFuzz++ does not claim to do

## Evidence snapshot

- A deterministic self-verification corpus: 300 named scenario cases built from roughly 100 distinct property/suite checks, producing 1,661 model evaluations with 622 intentional failures. Every corpus case is authored to fail on its target model — the numbers verify the archetypes and reports, not real-world discovery rates. (A *case* is one named property checked across one suite; a *model evaluation* is one archetype model run under one case.)
- 34/34 ctest tests pass in Debug and Release; release runs real assertions via `-UNDEBUG`.
- 9 poster-hook cases (29/39 model evaluations pass, 10 intentional failures), 8 friendly-baseline examples that pass STL-style checks before adversarial ones, 5 installed-package downstream examples.
- External evidence: 31 probes into pinned releases of {fmt}, nlohmann/json, cppitertools, and Abseil (with `std::ranges` as control) found 3 hidden assumptions and 5 diagnostic error walls, each verified against the library's documentation — see [corpus/external/README.md](corpus/external/README.md), reproducible via `tools/run_external_probes.sh`.
- CI: GitHub Actions on Ubuntu (GCC, Clang), macOS (Clang), and Windows (MSVC).

## License

MIT. Author: Satwik Sinha \<singh.vais@northeastern.edu\> (independent).
