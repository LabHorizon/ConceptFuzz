# Release Checklist

This checklist covers the local verification steps for a public ConceptFuzz++
release.

## Build

- Run `./tools/check.sh`.
- Run `./tools/verify_all.sh`.
- Confirm debug CTest passes.
- Confirm release CTest passes.
- Confirm package smoke builds from the installed package.
- Confirm demo transcript generation completes.
- Confirm benchmark generation completes.

## Public Headers

- `include/conceptfuzz/conceptfuzz.hpp` includes every public suite.
- New archetypes live under `include/conceptfuzz/archetypes/`.
- New suites live under `include/conceptfuzz/suites/`.
- New helper APIs live under an explicit namespace.
- Headers remain dependency-light and C++20-compatible.
- All public model families have `model_hint` specializations.

## Tests

- Each suite has concept-boundary tests.
- Each suite has expected-failure tests.
- Each demo target is built by the default debug preset.
- Every public helper has at least one direct test.
- Property helpers are tested against suites where they both pass and fail.
- Diagnostics helpers are tested for counts, grouping, and bundle output.

## Demos

- Each demo prints readable failures.
- Each demo failure has exactly the intended hidden-assumption message.
- Counted archetype demos print observable counters.
- `tools/capture_demos.sh` includes all public demos.
- Demo output is stable enough for screenshots.

## Documentation

- README lists every major public suite.
- `docs/one-page-api.md` lists every main suite and helper layer.
- `docs/test-matrix.md` maps models to hidden assumptions.
- Suite-specific docs exist for every newer suite family.
- `docs/assumption-catalog.md` maps assumptions to fixes.
- `docs/user-guide.md` explains the recommended workflow.
- `docs/status.md` lists implemented APIs and verified tests.
- `examples/README.md` and `tests/README.md` match CMake targets.

## Packaging

- CMake package config installs cleanly.
- External package smoke can include the umbrella header.
- Package target remains `conceptfuzzpp::conceptfuzzpp`.
- No generated build artifacts are required by consumers.
- No external runtime dependency is required for the core library.

## Evidence Quality

- A short thesis is present in README.
- A failure transcript is generated locally.
- A benchmark snapshot is generated locally.
- The project has enough suite variety to demonstrate the core thesis.
- The API surface is small enough to explain in a short overview.
- Failure reports contain model, assumption, and fix direction.

## Remaining Production Hardening

These items are not required for this release but matter for
production-grade adoption:

- broader real-world downstream examples
- compiler matrix history across more versions
- semantic versioning policy
- release packaging automation
- benchmark trend history
- richer source-location capture
- optional dependency-backed Catch2 and GoogleTest sample projects
