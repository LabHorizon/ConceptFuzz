# Maintainer Notes

These notes capture the maintenance posture for the current release.

## Release Posture

The current package is suitable for:

- demos
- presentations
- local experiments
- CI proof-of-concept checks
- library design discussions

It is not yet positioned as a stable production package.

## Compatibility

The public target is C++20.

Avoid adding APIs that require C++23 unless they are guarded or isolated in a
clearly documented optional path.

## Naming

Keep public namespaces short and predictable:

- `cf::ranges`
- `cf::iterator`
- `cf::regular`
- `cf::compiletime`
- `cf::exception`
- `cf::container`
- `cf::concurrency`
- `cf::strings`
- `cf::numeric`
- `cf::callable`
- `cf::allocator`
- `cf::properties`
- `cf::adapters`

## Versioning

The project version is still early.

Before a production release, define:

- semantic versioning policy
- deprecation policy
- compiler support policy
- minimum CMake version policy
- changelog format

## CI

CI builds and tests both Debug and Release presets on:

- `ubuntu-gcc`
- `ubuntu-clang`
- `macos-clang`
- `windows-msvc`

Production hardening should add more compiler versions and version spread.

## Documentation Drift

Any public suite change should update:

- README
- API reference
- one-page API
- test matrix
- assumption catalog
- status page
- examples README
- tests README

This project depends on documentation staying aligned with the public surface.

## Demo Drift

Every demo target should remain included in:

- CMake
- transcript capture
- benchmark snapshot when meaningful

Demo output should be stable enough for screenshots.

## When To Start A New Target

Start a new project target when work no longer fits this library's scope.

Large production-grade efforts should be tracked separately so the history of
this package stays clear and auditable.
