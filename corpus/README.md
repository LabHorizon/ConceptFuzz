# ConceptFuzz++ Real-World Corpus

This folder is for evidence-building examples, separate from the small public
demo programs under `examples/`.

It contains a 300-case corpus of realistic generic-code cases.

## Current Scope

`real_world_examples.cpp` is the main corpus runner. It contains 300 representative
checks modeled after common library/application patterns:

- ETL-style range processing
- parser/token stream assumptions
- container storage assumptions
- value object construction and movement
- exception-safety boundaries
- string normalization and C interop
- numeric scoring and division
- callable storage/invocation assumptions
- allocator propagation and allocation failure
- lock acquisition and cleanup assumptions
- iterator category/reference assumptions

`friendly_baselines.cpp` adds a smaller proof-oriented runner. Each case first
passes an ordinary STL-style baseline, then runs the same assumption against a
ConceptFuzz++ suite.

`downstream/` is a separate CMake consumer used by
`tools/downstream_corpus_smoke.sh`. It finds the installed package and writes a
small downstream report.

## Corpus Method

Each case should have:

- a realistic scenario name
- a ConceptFuzz++ suite
- an expected hidden-assumption failure
- a minimum expected failure count
- a clear report message

The corpus is not a replacement for external validation. It is the local harness
that makes larger validation possible.

## Corpus Size

The corpus has reached 300 cases, grouped by assumption family, with stable
aggregate Markdown, JSON, and CSV reports. Future growth could extend the
corpus beyond 300 cases and add more externally sourced examples.

## Running

```sh
./tools/run_corpus.sh
```

The script writes:

- `build/corpus-report.md`
- `build/corpus-report.json`
- `build/corpus-report.csv`
- `build/corpus-summary.txt`
- `build/corpus-analysis.md`
- `build/corpus-suite-failures.svg`
- `build/corpus-family-cases.svg`
- `build/corpus-friendly-baselines.md`

Run `./tools/downstream_corpus_smoke.sh` to regenerate
`build/downstream-corpus-report.md`, or run `./tools/verify_all.sh` to
regenerate every proof artifact in one pass.

The corpus executables are also wired into CTest as
`conceptfuzzpp_corpus_real_world` and
`conceptfuzzpp_corpus_friendly_baselines`.

Related files:

- `downstream/`
- `EVIDENCE_SUMMARY.md`
- `MANIFEST.md`
- `SCORING.md`
- `TAXONOMY.md`
- `METHODOLOGY.md`
