# Contributing

The canonical contribution guide is [`/CONTRIBUTING.md`](../CONTRIBUTING.md)
at the repository root. It covers the ground rules, the `./tools/check.sh` and
`./tools/verify_all.sh` workflow, warning hygiene, the code of conduct, and
licensing. This page only records project-internal detail the root guide does
not repeat.

## Development workflow details

Scope a change to one of these categories and avoid unrelated refactors:

- new archetype model
- new suite
- new expected-failure demo
- report or diagnostics improvement
- adapter improvement
- documentation for an existing public surface
- verification tooling

Style points beyond the root guide:

- Keep headers self-contained.
- Keep archetypes deterministic.
- Keep model behavior small enough to explain in one hint.
- Add comments only where the behavior is not obvious.

Every new model needs a clear hidden assumption, a representative operation, a
model hint, a boundary test, an expected-failure test, and demo coverage when
it belongs to a public suite.

Every new suite needs a suite id with a stable name, a `typelist` of models,
`all_suite` and `suite` aliases when appropriate, umbrella header inclusion,
CMake targets, and entries in the test matrix and assumption catalog.

New public APIs need documentation in at least one of the README, the one-page
API, the API reference, the suite-specific docs, the user guide, or the
assumption catalog, explaining what assumption is exposed and what a user
should do with the failure.

A change is ready when it compiles in debug and release, CTest passes, package
smoke passes, demos still run, docs match the public surface, and the new
failure mode is understandable from the report alone.
