# Corpus Methodology

This folder is the bridge between the library and empirical proof.

## Current Claim

ConceptFuzz++ can run a 300-case local corpus of realistic generic-code
assumptions and deterministically expose hidden requirements across range,
iterator, value, container, string, numeric, callable, allocator, compile-time,
exception, and lockable archetypes.

Current generated result:

```txt
300 cases, 1039/1661 models passed, 622 failures
```

## What This Proves

- The runner can scale past one-off demos.
- The suites exercise more than one thousand model instantiations quickly.
- Every current corpus case has an expected hidden-assumption failure.
- The output is available as Markdown, JSON, CSV, and one-line summary text.
- The same corpus is part of CTest and `tools/verify_all.sh`.
- A separate downstream CMake consumer verifies the installed-package path.

## What This Does Not Yet Prove

- Bug discovery rate in unrelated downstream repositories.
- False positive rate when users write their own expectations.
- Comparison against other generic-code testing strategies.
- Compiler/platform stability beyond the local and configured CI matrix.

## Evidence Package

To regenerate the evidence artifacts:

```sh
./tools/verify_all.sh
```

Then use:

- `corpus/EVIDENCE_SUMMARY.md` for the current proof summary
- `build/corpus-summary.txt` for the headline metric
- `build/corpus-report.md` for the case table
- `build/corpus-report.csv` for plots
- `build/corpus-report.json` for reproducible analysis
- `build/corpus-analysis.md` for suite/family breakdowns
- `build/corpus-suite-failures.svg` for a poster-ready failure chart
- `build/corpus-family-cases.svg` for a poster-ready coverage chart
- `build/corpus-friendly-baselines.md` for examples that pass ordinary STL-style checks
- `build/downstream-corpus-report.md` for installed-package consumer evidence
- `build/benchmark/benchmark.md` for overhead context
- `build/demo-transcript.md` for readable failure examples

## Next Evidence Milestones

| Milestone | Target | Meaning |
|---|---:|---|
| Local poster proof | 300 cases | enough local examples for category charts |
| External seed proof | 3-5 small downstream examples | shows the adapter story outside this repo |
| Strong proof | 300+ local cases plus downstream projects | supports a stronger empirical claim |
| Production proof | recurring CI, trend charts, external failures | supports long-term maintenance claims |

## Suggested Plots

- cases by assumption family
- failures by suite
- model evaluations by suite
- failure density per suite
- benchmark time for build, tests, corpus, and demos

The CSV output is intentionally simple so those plots can be generated with any
spreadsheet or plotting tool.
