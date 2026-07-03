# Tests

This directory contains 32 single-file test programs. Each `tests/*.cpp` file
builds as its own executable and registers as a CTest target.

Behavior tests:

- `smoke.cpp`: public umbrella header and version smoke test.
- `meta.cpp`: typelist, type iteration, suite iteration, and type-name smoke test.
- `ranges.cpp`: first input-range archetypes and `cf::ranges::input_suite`.
- `values.cpp`: value archetype concept boundaries and `cf::regular::value_suite`.
- `compiletime.cpp`: compile-time value archetype boundaries and `cf::compiletime::value_suite`.
- `exceptions.cpp`: exception-safety value archetype boundaries and `cf::exception::value_suite`.
- `containers.cpp`: sequence container archetype boundaries and `cf::container::sequence_suite`.
- `concurrency.cpp`: lockable archetype boundaries and `cf::concurrency::lockable_suite`.
- `strings.cpp`: string-like archetype boundaries and `cf::strings::string_suite`.
- `numerics.cpp`: arithmetic-like archetype boundaries and `cf::numeric::arithmetic_suite`.
- `callables.cpp`: callable archetype concept boundaries and `cf::callable::invocable_suite`.
- `allocators.cpp`: allocator archetype trait boundaries and `cf::allocator::allocator_suite`.
- `adapters.cpp`: static assertion helpers, plain adapter, config, and macro helpers.
- `framework_macros.cpp`: Catch2-style and GoogleTest-style suite macros (`CF_CATCH2_*_SUITE`, `CF_GTEST_*_SUITE`).
- `iterators.cpp`: iterator archetype concept boundaries and iterator suites.
- `runner.cpp`: `cf::check`, `cf::expect`, and structured failure reports.
- `report.cpp`: report summaries, string formatting, and assumption hints.
- `formats.cpp`: Markdown, JSON, and JUnit-style report formatting.
- `diagnostics.cpp`: report stats, grouping, failed-model lookup, and report bundles.
- `properties.cpp`: named property helpers over values, ranges, containers, strings, and numerics.

Expected-failure tests (each verifies that a suite deterministically exposes
hidden-assumption failures):

- `range_failures.cpp`: verifies expected hidden-assumption failures.
- `range_lifetimes.cpp`: verifies sized, common, and borrowed-range hidden-assumption failures.
- `value_failures.cpp`: verifies copy, default-construction, implicit-conversion, and noexcept-move failures.
- `compiletime_failures.cpp`: verifies literal-type versus regular-value hidden-assumption failures.
- `exception_failures.cpp`: verifies nothrow copy, equality, and ordering hidden-assumption failures.
- `container_failures.cpp`: verifies contiguity, `data()`, copyability, and insertion-failure assumptions.
- `concurrency_failures.cpp`: verifies try-lock, throwing lock, and throwing unlock assumptions.
- `string_failures.cpp`: verifies `c_str`, copyability, and append-failure assumptions.
- `numeric_failures.cpp`: verifies implicit conversion, copyability, and division-failure assumptions.
- `callable_failures.cpp`: verifies copy, const-call, rvalue-call, and noexcept-call failures.
- `allocator_failures.cpp`: verifies always-equal, propagation, and allocation-failure assumptions.
- `iterator_failures.cpp`: verifies proxy-reference, contiguity, and output-only iterator assumptions.

CTest runs 34 targets in total: these 32 unit tests plus the two corpus runners
defined in the top-level `CMakeLists.txt` (`conceptfuzzpp_corpus_real_world`
and `conceptfuzzpp_corpus_friendly_baselines`).
