# Examples

Examples are small usage and bug-demonstration programs.

Current examples:

- `bad_ranges.cpp`: demonstrates passing properties and hidden range-assumption failures.
- `bad_range_lifetimes.cpp`: sized-range, common-range, and borrowed-lifetime assumptions.
- `bad_values.cpp`: accidental copy and default construction.
- `bad_compiletime.cpp`: regular value versus literal/compile-time-oriented assumptions.
- `bad_exceptions.cpp`: nothrow copy/equality/ordering assumptions.
- `bad_containers.cpp`: container contiguity, `data()`, copyability, and insertion-failure assumptions.
- `bad_concurrency.cpp`: try-lock, throwing lock/unlock, and counted-lock assumptions.
- `bad_strings.cpp`: string-like `c_str`, copyability, append-failure, and counted-operation assumptions.
- `bad_numerics.cpp`: numeric conversion, copyability, division-failure, and counted-operation assumptions.
- `bad_callables.cpp`: callable copy, const-call, ref-qualified-call, and noexcept assumptions.
- `bad_allocators.cpp`: allocator equality, propagation, allocation-failure, and balance assumptions.
- `bad_iterators.cpp`: iterator reference-category, contiguity, and output-only assumptions.
- `report_formats.cpp`: plain text, Markdown, JSON, and JUnit-style report output.
- `adapter_showcase.cpp`: static assertion, plain adapter, macro, and Markdown report usage.
- `fix_patterns.cpp`: buggy input-range algorithm plus two corrected implementations.
- `poster_hooks.cpp`: ordinary STL/value-style tests pass, then ConceptFuzz++ exposes the hidden assumptions.
- `diagnostics_showcase.cpp`: report bundles and aggregate Markdown summaries.
- `property_showcase.cpp`: named property helpers over several suites.
