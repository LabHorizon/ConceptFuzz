# Glossary

## Archetype

A small adversarial model type that satisfies a concept or concept-like
surface while exposing one hidden assumption.

Example:

`cf::archetypes::non_common_input_range<>`

## Suite

A named set of archetypes.

Example:

`cf::ranges::input_suite`

## Property

The user-provided condition that should hold for every model in a suite.

Example:

```cpp
cf::expect(sum(xs) == 10, "sum mismatch");
```

## Case

One named property checked across one suite. A case corresponds to a single
`cf::check` call and produces one report.

The corpus headline number of 300 cases counts these.

## Model Evaluation

One archetype model run under one case. A case over a suite with five models
produces five model evaluations.

The corpus headline number of 1,661 model evaluations counts these.

## Model Hint

A model-specific explanation attached to failures.

Hints contain:

- likely hidden assumption
- suggested fix direction

## Hidden Assumption

A stronger requirement that generic code accidentally depends on even though
its public constraint says something weaker.

Example:

An algorithm accepts `input_range` but consumes the range twice.

## Friendly Type

A common type that satisfies many stronger assumptions at once.

Examples:

- `std::vector<int>`
- `std::string`
- simple copyable lambdas
- builtin integers

Friendly types are useful tests, but they often hide generic-code bugs.

## Inconvenient Type

A conforming type that is valid but less friendly.

Examples:

- move-only value
- non-common range
- proxy iterator
- throwing allocator
- explicit numeric wrapper

## Expected-Failure Test

A test that intentionally runs a bad assumption and verifies that ConceptFuzz++
reports the intended model failure.

Expected-failure tests protect the explanatory value of the suite.

## Boundary Test

A test that verifies archetypes satisfy their intended concepts or
concept-like surfaces.

Boundary tests keep the model definitions honest.

## Report

The result of one `cf::check` call.

A report contains suite name, case name, model counts, and failures.

## Failure

One failing model within a report.

A failure contains model name, failure message, hidden assumption, and suggested
fix direction.

## Report Bundle

A collection of reports with aggregate summary helpers.

Bundles are useful for demos, CI summaries, and poster snippets.

## Property Helper

A named `cf::check` wrapper for a common assumption.

Example:

`cf::properties::copy_constructible<cf::regular::value_suite>()`

## Adapter

A small integration surface for a test framework or assertion style.

Current adapter families:

- plain
- static assert
- Catch2-style
- GoogleTest-style

## Poster-Ready

The state the project reached: an implemented header-only library with suites,
adapters, tests, demos, and docs, plus a real-world-style corpus and evidence
artifacts sufficient to credibly present the library idea.

Poster-ready does not mean production-grade.

## Production-Grade

A later target that would include stronger release automation, source
locations, broader compiler history, deeper downstream examples, and stricter
versioning policy.
