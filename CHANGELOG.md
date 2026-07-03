# Changelog

## 0.1.0 (unreleased)

Initial public snapshot.

- Header-only C++20/23 library for fuzzing the type space of generic code.
- Archetype suites covering ranges, range lifetimes, iterators, regular
  values, compile-time values, exception-safety values, containers, strings,
  numerics, callables, allocators, and lockables.
- `cf::check` / `cf::expect` runner with structured failure reports and
  model-specific assumption hints.
- Text, Markdown, JSON, and JUnit XML report formats.
- Adapters for plain C++, static assertions, Catch2, and GoogleTest.
- 300-case real-world-style corpus with friendly-baseline comparisons and
  report/chart tooling.
- Installable CMake package with downstream smoke tests.
