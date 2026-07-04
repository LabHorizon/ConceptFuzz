# Repository Map

```txt
conceptfuzzpp/
  include/conceptfuzz/
    conceptfuzz.hpp          public umbrella header
    version.hpp              version constants
    meta/                    typelist and compile-time iteration utilities
    core/                    runner, suite, config, hints, and reporting surfaces
    properties/              reusable property-check helpers
    archetypes/              concrete adversarial models
    suites/                  named concept model suites
    adapters/                test-framework integrations
  examples/                  small bug demonstrations
  tests/                     smoke and implementation tests
  docs/                      design, poster, and roadmap notes
  corpus/                    corpus evidence and downstream smoke tests
  corpus/external/           probes against pinned real-world libraries
  cmake/                     package config template
  tools/                     local developer scripts
```

Current range-specific notes live in `docs/ranges.md`. Current value-specific
notes live in `docs/values.md`. Compile-time value notes live in
`docs/compiletime.md`. Exception-safety notes live in
`docs/exceptions.md`. Container notes live in `docs/containers.md`.
Concurrency notes live in `docs/concurrency.md`. String notes live in
`docs/strings.md`. Numeric notes live in `docs/numerics.md`.
Current callable-specific notes live in
`docs/callables.md`. Current allocator-specific notes live in
`docs/allocators.md`. Current iterator-specific notes live in
`docs/iterators.md`. Adapter notes live in `docs/adapters.md`. CI/package
notes live in `docs/ci.md`. Benchmark and demo artifact notes live in
`docs/benchmarks.md`. Framework snippets live in `docs/frameworks.md`.
Fix-pattern notes live in `docs/fix-patterns.md`. The poster-ready one-page API
lives in `docs/one-page-api.md`. Report formatting notes live in
`docs/reports.md`. Diagnostics notes live in `docs/diagnostics.md`.
Property-helper notes live in `docs/properties.md`. The user guide lives in
`docs/user-guide.md`. The assumption catalog lives in
`docs/assumption-catalog.md`. The release checklist lives in
`docs/release-checklist.md`. API reference notes live in
`docs/api-reference.md`. Extension instructions live in
`docs/extension-guide.md`. Integration patterns live in
`docs/integration-patterns.md`. Known limitations live in
`docs/known-limitations.md`. The test strategy lives in
`docs/testing-strategy.md`. Glossary and troubleshooting notes live in
`docs/glossary.md` and `docs/troubleshooting.md`. Contribution notes live in
`docs/contributing.md`. Maintainer notes live in `docs/maintainer-notes.md`.
The current project status lives in `docs/status.md`. The FAQ lives in
`docs/faq.md`. CppCon submission framing lives in `docs/cppcon-submission.md`.
The poster plan lives in `docs/poster-plan.md`. The poster demo script lives
in `docs/poster-demo-script.md`. Poster hook prioritization lives in
`docs/poster-impact-hooks.md`.
