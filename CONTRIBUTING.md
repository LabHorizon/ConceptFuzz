# Contributing

Contributions are welcome. Please read `docs/design.md` for the architecture
and `docs/extension-guide.md` for how to add new suites and archetypes.

## Ground Rules

- Keep the core library header-only until there is a clear reason not to.
- Prefer C++20 standard-library facilities.
- Avoid test-framework dependencies in the core target.
- Put framework integrations under `include/conceptfuzz/adapters`.
- Every archetype must contain `static_assert` checks proving it models the
  concept it claims to model.
- Every archetype must carry a `model_hint` naming the hidden assumption it
  exposes and a concrete fix direction.
- Every example should demonstrate one hidden generic-programming assumption.

## Workflow

1. Build and test locally: `./tools/check.sh` (or the CMake preset commands in
   the README).
2. Run the full verification sequence before larger changes:
   `./tools/verify_all.sh`.
3. Keep the strict-warning build clean: the library headers compile without
   warnings under `-Wall -Wextra -Wpedantic -Wshadow -Wconversion`.
4. Tests and corpus programs assert with `<cassert>`; the build keeps
   assertions active in all configurations, so a release ctest run is a real
   run.

## Code of Conduct

This project follows the Contributor Covenant; see `CODE_OF_CONDUCT.md`.

## License

By contributing, you agree that your contributions are licensed under the MIT
license in `LICENSE.md`.
