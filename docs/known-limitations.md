# Known Limitations

ConceptFuzz++ is intentionally scoped. This document lists what it does not
attempt to solve.

## No Formal Verification

The library does not prove generic algorithms correct.

It checks user-provided properties against curated archetypes. Passing results
are useful regression evidence, but they are not mathematical proof.

## No Arbitrary Concept Synthesis

The library does not generate arbitrary models for arbitrary C++ concepts.

Instead, it provides named suites for important standard-library-adjacent
families:

- ranges
- iterators
- values
- containers
- strings
- numerics
- callables
- allocators
- lockable-like objects

## No Random Runtime Input Generation

The library does not replace value fuzzers.

Pair it with value fuzzing when an algorithm has both type-space and
input-space risk.

## Limited Framework Integration

Catch2 and GoogleTest adapters are dependency-light and macro-shaped. They are
not full downstream sample projects with real framework dependencies.

## Limited Compiler Matrix History

The project has local and CI-oriented tooling, but production adoption would
benefit from a longer compiler/version history across GCC, Clang, AppleClang,
and MSVC.

## No Source-Location Capture Yet

Failures report suite, case, model, message, assumption, and suggestion.

They do not yet capture source file and line of the failing expectation.

## No Exhaustive Standard Library Coverage

The suites cover many high-value assumption classes, but they do not cover every
standard-library named requirement or concept family.

Missing or shallow areas include:

- associative containers
- views and range adaptors
- executor-like types
- senders/receivers
- atomics
- polymorphic allocators
- formatting ranges
- coroutine handles

## Some Suites Are Concept-Like Rather Than Standard Concepts

C++20 has standard concepts for ranges and iterators. It does not have equally
direct concepts for every surface this project tests.

Suites such as strings, numerics, containers, and lockable-like objects are
curated concept-family suites rather than exact standard concepts.

## Demo Benchmarks Are Packaging Benchmarks

`tools/benchmark.sh` measures configure/build/test/demo overhead for this
repository. It is not a microbenchmark of user algorithms.

## Header-Only Tradeoff

The header-only design keeps adoption simple but means template-heavy checks can
increase compile time. The benchmark snapshot exists to keep that cost visible.
