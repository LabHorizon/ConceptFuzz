# Testing Strategy

ConceptFuzz++ tests its own surface in layers.

## Layer 1: Header Smoke

`tests/smoke.cpp` verifies that the public umbrella header compiles and exposes
version information.

This catches:

- missing public includes
- circular include mistakes
- accidental dependency leaks

## Layer 2: Meta And Core

`tests/meta.cpp`, `tests/runner.cpp`, `tests/report.cpp`, and `tests/formats.cpp`
validate the infrastructure.

These tests cover:

- typelist utilities
- type iteration
- suite iteration
- runner pass/fail behavior
- expectation failures
- report summaries
- text formatting
- Markdown formatting
- JSON formatting
- JUnit-style XML formatting

## Layer 3: Archetype Boundaries

Each suite has a direct boundary test:

- `ranges.cpp`
- `values.cpp`
- `compiletime.cpp`
- `exceptions.cpp`
- `containers.cpp`
- `concurrency.cpp`
- `strings.cpp`
- `numerics.cpp`
- `callables.cpp`
- `allocators.cpp`
- `iterators.cpp`

These tests assert that each archetype satisfies the intended surface and that
the suite size is stable.

## Layer 4: Expected Failures

Expected-failure tests verify that each suite catches the intended hidden
assumptions.

Examples:

- `range_failures.cpp`
- `container_failures.cpp`
- `string_failures.cpp`
- `numeric_failures.cpp`
- `callable_failures.cpp`

These tests are important because a suite that compiles but does not fail in
the intended way is not useful.

## Layer 5: Helpers

Helper APIs have dedicated tests:

- `adapters.cpp`
- `framework_macros.cpp`
- `diagnostics.cpp`
- `properties.cpp`

These tests protect the user-facing convenience layer.

## Layer 6: Demos

Demo executables are compiled by default.

`tools/capture_demos.sh` runs them and writes a transcript. This makes examples
part of the verification path rather than stale documentation.

## Layer 7: Package Smoke

`tools/package_smoke.sh` installs the package and builds a separate tiny CMake
consumer.

This catches:

- install layout errors
- missing installed headers
- broken CMake package config
- target namespace mistakes

## Layer 8: Full Verification

`tools/verify_all.sh` runs:

- debug check
- release configure
- release build
- release CTest
- package smoke
- demo transcript generation
- benchmark generation
- corpus report generation
- downstream corpus smoke

That is the most complete local verification run. Run it before publishing
changes.

## Layer 9: Real-World-Style Corpus

`conceptfuzzpp_corpus_real_world` and
`conceptfuzzpp_corpus_friendly_baselines` run the separate corpus under
`corpus/`.

The corpus is intentionally different from unit tests:

- unit tests verify library correctness
- corpus cases model realistic user-code assumptions
- expected failures are evidence points
- aggregate output becomes proof material

The current corpus contains 300 cases producing 1,661 model evaluations with
622 expected failures. `tools/run_corpus.sh`
writes Markdown, JSON, CSV, one-line summary, and suite/family analysis
artifacts into `build/`. The friendly-baseline runner also writes a separate
Markdown artifact showing cases that pass ordinary STL-style checks before
adversarial models expose hidden assumptions.

`tools/downstream_corpus_smoke.sh` builds `corpus/downstream/` as an external
CMake consumer against the installed package and writes
`build/downstream-corpus-report.md`.

## Why Expected-Failure Tests Matter

The library is not only a collection of types. It is a collection of explained
failure modes.

Expected-failure tests make sure the explanations stay true as implementations
change.

## What To Add Next

Future production work should add:

- downstream sample projects with real Catch2 and GoogleTest dependencies
- compiler matrix history
- source-location tests once source locations are added
- larger package smoke examples
- documentation link checks
- benchmark trend comparisons
