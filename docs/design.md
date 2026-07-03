# ConceptFuzz++ Design Map

## Problem

Generic C++ code is often tested with friendly concrete types. Those tests miss
valid types that satisfy a concept but break hidden assumptions.

Examples:

- An algorithm accepts `std::ranges::input_range` but consumes it twice.
- Code assumes iterator and sentinel are the same type.
- Code assumes dereferencing an iterator returns a real lvalue reference.
- A template accidentally requires default construction or copyability.
- A regular value is accidentally required to be literal or compile-time-oriented.
- A regular value operation is accidentally assumed to be `noexcept`.
- A sequence container is accidentally required to be contiguous, copyable, or infallibly insertable.
- A lockable helper assumes `try_lock`, `lock`, or `unlock` has friendlier behavior than its contract states.
- A callable is assumed copyable, const-callable, or noexcept.

## Non-Goals

- Do not attempt arbitrary concept introspection.
- Do not claim formal verification.
- Do not replace sanitizers, static analyzers, or ordinary value fuzzers.
- Do not require compiler plugins.

## Design Principle

The library is organized around four steps:

1. Named concept suites group related models.
2. Each suite is populated with conforming archetypes.
3. The runner evaluates user-provided properties over every model in a suite.
4. Reports name the failing model plus a model-specific hidden-assumption hint.

## Architecture

```mermaid
flowchart LR
    algo["User generic code"] --> runner["Runner"]
    runner --> suites["Concept suites"]
    suites --> ranges["Range models"]
    suites --> values["Value models"]
    suites --> containers["Container models"]
    suites --> concurrency["Concurrency models"]
    suites --> callables["Callable models"]
    suites --> allocators["Allocator models"]
    runner --> report["Report"]
    runner --> adapters["Test adapters"]
```

## Public Layers

### `meta`

Small typelist utilities and type iteration helpers.

### `core`

Runner, suite descriptors, configuration, model hints, reporting, and failure
metadata.

### `archetypes`

Concrete adversarial types that satisfy known standard concepts.

### `suites`

Curated named model sets such as `ranges::input_suite`.

### `properties`

Named property helpers such as `properties::copy_constructible` that wrap the
runner for common checks over any suite.

### `adapters`

Integration with `static_assert`, Catch2, GoogleTest, and plain CTest.

## First Suite: Ranges

Ranges are the most instructive starting point because failures are easy to
explain and C++20 users already understand the surface area.

The range models cover:

- single-pass input range
- forward range
- non-common sentinel range
- non-sized range
- sized range
- proxy-reference range
- move-only view
- borrowed range
- non-borrowed range

## Evidence Workflow

The demos and corpus artifacts show:

- friendly tests passing with `std::vector<int>`
- ConceptFuzz++ finding a failure
- the failing model type
- the hidden assumption
- the corrected concept or implementation
- compile/test time cost
