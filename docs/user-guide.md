# User Guide

This guide describes the intended workflow for ConceptFuzz++ as a small
header-only test library.

## Mental Model

ConceptFuzz++ varies types, not runtime inputs.

The user supplies a property:

```cpp
cf::expect(my_algorithm(model) == expected);
```

The library supplies model types:

```cpp
cf::ranges::input_suite
cf::regular::value_suite
cf::strings::string_suite
```

The runner instantiates the property for every model in the suite and produces
a structured report.

## Basic Use

Include the umbrella header:

```cpp
#include <conceptfuzz/conceptfuzz.hpp>
```

Run a suite:

```cpp
auto out = cf::check<cf::ranges::input_suite>(
    "sum accepts input ranges",
    []<class tag>(tag) {
        using range = typename tag::type;
        range xs{std::array<int, 4>{1, 2, 3, 4}};
        cf::expect(sum(xs) == 10, "sum mismatch");
    });
```

Print the result:

```cpp
std::cout << out << '\n';
```

Or choose a format:

```cpp
std::cout << cf::format_report(out, cf::report_format::markdown);
std::cout << cf::format_report(out, cf::report_format::json);
std::cout << cf::format_report(out, cf::report_format::junit);
```

## Choosing A Suite

Use ranges first when testing a generic algorithm over input data:

- `cf::ranges::input_suite`
- `cf::ranges::forward_suite`
- `cf::ranges::sized_suite`
- `cf::ranges::lifetime_suite`

Use iterators when the algorithm accepts iterators directly:

- `cf::iterator::input_suite`
- `cf::iterator::forward_suite`
- `cf::iterator::random_access_suite`
- `cf::iterator::output_suite`

Use value suites when the algorithm stores, compares, moves, or converts
element values:

- `cf::regular::value_suite`
- `cf::compiletime::value_suite`
- `cf::exception::value_suite`
- `cf::numeric::arithmetic_suite`

Use object-surface suites when the algorithm depends on richer APIs:

- `cf::container::sequence_suite`
- `cf::strings::string_suite`
- `cf::callable::invocable_suite`
- `cf::allocator::allocator_suite`
- `cf::concurrency::lockable_suite`

## Writing Properties

A good property is narrow and has one clear failure message.

Good:

```cpp
cf::expect(std::ranges::common_range<range>, "range is not common");
```

Less useful:

```cpp
cf::expect(my_algorithm(xs) == 10 && xs.size() == 4 && copied == 0);
```

Separate assumptions into separate checks when possible. Reports are clearer
when each failure maps to one hidden assumption.

## Construction Rules

Archetypes are intentionally inconvenient. Prefer explicit construction in
examples:

```cpp
text x{std::string_view{"abc"}};
number n{8};
range xs{std::array<int, 4>{1, 2, 3, 4}};
```

Avoid relying on implicit conversions inside the test itself unless the test is
specifically about conversion.

## Reports

Every failure includes:

- suite name
- model type
- case name
- failure message
- hidden-assumption hint
- suggested fix direction

The text report is for local output. Markdown is for documentation. JSON is for
tools. JUnit-style XML is for CI systems that ingest test reports.

## Bundles

Use `cf::report_bundle` when a demo or test wants to run several checks:

```cpp
cf::report_bundle bundle;
bundle.add(cf::properties::copy_constructible<cf::regular::value_suite>());
bundle.add(cf::properties::common_range<cf::ranges::input_suite>());

std::cout << bundle.summary() << '\n';
std::cout << bundle.to_markdown();
```

Bundles are summaries. Keep the individual reports if you need detailed
failure-level output.

## Property Helpers

Use property helpers for common checks:

```cpp
auto out = cf::properties::contiguous_range<cf::container::sequence_suite>();
```

Property helpers are not magic. They are named wrappers around `cf::check`.
Custom algorithm behavior should still use custom lambdas.

## Test Frameworks

Plain CTest:

```cpp
cf::adapters::plain::require(out);
```

Catch2-style:

```cpp
CF_CATCH2_REQUIRE_SUITE(cf::ranges::forward_suite, "ranges", {
    using range = CF_MODEL_TYPE;
    CF_EXPECT(std::ranges::forward_range<range>);
});
```

GoogleTest-style:

```cpp
CF_GTEST_ASSERT_SUITE(cf::allocator::allocator_suite, "allocators", {
    using alloc = CF_MODEL_TYPE;
    CF_EXPECT((std::same_as<typename std::allocator_traits<alloc>::value_type, int>));
});
```

The framework adapters are intentionally dependency-light. They provide macro
shape and failure formatting without forcing a test framework dependency into
the core package.

## CI Workflow

Recommended local check:

```sh
./tools/check.sh
```

Full release check:

```sh
./tools/verify_all.sh
```

The full verification sequence builds debug and release presets, runs CTest,
installs the package, compiles an external package smoke test, captures demo
transcripts, and records benchmark timings.

## Interpreting Failures

When a model fails, read the hint before changing concepts.

Example:

```txt
cf::archetypes::non_common_input_range<>: range is not common
  assumption: iterator and sentinel are different types
  try: use sentinel-aware range operations or require common_range explicitly
```

Two fixes are possible:

- relax the implementation to respect the weaker concept
- strengthen the public contract to match the stronger assumption

ConceptFuzz++ is useful because it forces that decision to be explicit.

## What Counts As Passing

A passing suite means the supplied property held for the current curated model
set. It does not prove the algorithm for every possible conforming type.

Use passing results as regression coverage and design feedback, not formal
verification.

## Adding A New Suite

The local pattern is:

1. Add models under `include/conceptfuzz/archetypes/`.
2. Add model hints in the same header.
3. Add a named suite under `include/conceptfuzz/suites/`.
4. Include the suite from `include/conceptfuzz/conceptfuzz.hpp`.
5. Add concept-boundary tests.
6. Add expected-failure tests.
7. Add a demo under `examples/`.
8. Wire CMake targets.
9. Update `tools/capture_demos.sh`.
10. Update `tools/benchmark.sh`.
11. Add docs and test-matrix entries.
12. Run `./tools/verify_all.sh`.

## Current Maturity

The library now has:

- core runner and report surface
- multi-format reporting
- diagnostics and report bundles
- property helpers
- static/plain/Catch2/GTest-style adapters
- range, iterator, value, compile-time, exception, container, concurrency,
  string, numeric, callable, and allocator suites
- examples and expected-failure tests for each main suite
- package smoke, transcript, benchmark, and CI tooling

All of this is exercised by the test suite in both Debug and Release builds.
Production use would still benefit from stronger versioning policy, broader
compiler matrix history, and more downstream integration examples.
