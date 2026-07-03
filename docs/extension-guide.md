# Extension Guide

This guide describes how to add a new archetype family without breaking the
shape of the library.

## Design Gate

Add a suite only when it has a clear concept family and a clear hidden
assumption story.

Good suite candidates:

- ranges
- iterators
- values
- string-like objects
- numeric-like objects
- allocators
- lockable-like objects

Weak suite candidates:

- arbitrary unrelated types
- one-off bug repros
- types that do not satisfy a documented surface
- types whose failure message cannot be explained in one sentence

## Header Layout

Archetypes live here:

```txt
include/conceptfuzz/archetypes/<family>.hpp
```

Suites live here:

```txt
include/conceptfuzz/suites/<family>.hpp
```

Public inclusion happens here:

```txt
include/conceptfuzz/conceptfuzz.hpp
```

## Archetype Rules

Each archetype should:

- have a small public surface
- satisfy the intended concept or concept-like surface
- expose one major hidden assumption
- be deterministic
- avoid external dependencies
- provide enough behavior for tests and demos

Avoid:

- undefined behavior
- time-dependent behavior
- thread scheduling requirements
- random failures
- model behavior that cannot be explained in the hint

## Hints

Every model should specialize `cf::model_hint`.

Good hint:

```cpp
template <>
struct model_hint<archetypes::move_only_string> {
    static constexpr hint_text value{
        .assumption = "string-like value is movable but not copy constructible",
        .suggestion = "avoid copying string-like objects or require copy_constructible explicitly",
    };
};
```

Hints should describe:

- what friendly code probably assumed
- what the user can do about it

## Suite Names

Use short namespace names:

```cpp
namespace cf::strings {
struct string_suite_id {
    static constexpr std::string_view name = "strings::string_suite";
};
}
```

Use aliases:

```cpp
using all_suite = string_suite;
using suite = string_suite;
```

Aliases make examples easier while preserving the named suite.

## Tests

Every new family should add:

- `<family>.cpp` for concept-boundary tests
- `<family>_failures.cpp` for expected hidden-assumption failures

Boundary tests should assert:

- traits/concepts are satisfied
- suite size is expected
- archetypes can execute representative operations
- counted models count the intended operations

Failure tests should assert:

- the report fails
- failure count is expected
- the failing model is the intended model when possible

## Demos

Every major family should add:

```txt
examples/bad_<family>.cpp
```

The demo should print:

- one report per hidden assumption
- counted model output when available
- no unrelated explanation text

The report already includes the assumption and fix suggestion.

## CMake

Add example targets under `CONCEPTFUZZPP_BUILD_EXAMPLES`.

Add test targets under `CONCEPTFUZZPP_BUILD_TESTS`.

Keep target names predictable:

```txt
conceptfuzzpp_bad_strings
conceptfuzzpp_strings
conceptfuzzpp_string_failures
```

## Tooling

Update:

- `tools/capture_demos.sh`
- `tools/benchmark.sh`

The demo transcript should include every public demo executable.

The benchmark snapshot should include every public demo with meaningful runtime
behavior.

## Documentation

Update:

- README
- `docs/test-matrix.md`
- `docs/one-page-api.md`
- `docs/repo-map.md`
- `docs/status.md`
- `examples/README.md`
- `tests/README.md`
- suite-specific docs
- `docs/assumption-catalog.md`

If the suite introduces a new style of surface, add a short note to
`docs/user-guide.md`.

## Verification

Before calling the suite complete, run:

```sh
./tools/check.sh
./tools/verify_all.sh
```

The second command must regenerate:

- package smoke build
- demo transcript
- benchmark snapshot

## Review Questions

Before finalizing a new suite, answer:

- Does every model expose a distinct assumption?
- Can a user understand the failure without reading the implementation?
- Does at least one demo show the value of the suite?
- Is there an expected-failure test?
- Is the suite documented in the matrix?
- Is the model behavior deterministic?
- Does the suite avoid unnecessary dependencies?
