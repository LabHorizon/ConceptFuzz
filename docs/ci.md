# CI And Package Verification

The CI workflow builds the project across a small compiler/platform matrix:

| Job | Compiler |
|---|---|
| `ubuntu-gcc` | `g++` |
| `ubuntu-clang` | `clang++` |
| `macos-clang` | `clang++` |
| `windows-msvc` | MSVC (`cl`) |

Each Unix matrix job runs:

1. `cmake --preset debug`
2. `cmake --build --preset debug`
3. `ctest --preset debug`
4. `cmake --preset release`
5. `cmake --build --preset release`
6. `ctest --preset release`
7. `./tools/package_smoke.sh`
8. `./tools/capture_demos.sh`
9. `./tools/benchmark.sh`

The generated artifacts are uploaded from each Unix matrix job:

- `build/demo-transcript.md`
- `build/benchmark/benchmark.md`

The `windows-msvc` job builds and tests the Debug and Release configurations
with the default Visual Studio generator (`ctest -C <config>`); the shell-based
tooling steps are Unix-only.

## Package Smoke Test

`tools/package_smoke.sh` installs ConceptFuzz++ into `build/install`, creates a
separate tiny CMake project under `build/package-smoke`, and verifies:

- `find_package(conceptfuzzpp CONFIG REQUIRED)`
- linking against `conceptfuzzpp::conceptfuzzpp`
- including `<conceptfuzz/conceptfuzz.hpp>`
- running a small `cf::ranges::forward_suite` check from the installed package

## Framework Macro Smoke

`tests/framework_macros.cpp` compile-tests the Catch2 and GoogleTest adapter
macros using small local assertion stand-ins. This verifies the macro expansion
without adding test-framework dependencies to the base CI matrix.

## Local Full Verification

Run:

```sh
./tools/verify_all.sh
```

This executes the debug check script, release preset build/test, package smoke,
demo transcript capture, and benchmark snapshot generation.
