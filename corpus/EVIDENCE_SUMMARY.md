# Evidence Summary

This is the current local proof snapshot for the real-world corpus work.

## Headline

ConceptFuzz++ now has a 300-case real-world-style corpus plus friendly-baseline
and downstream-installed-package proof runners.

Generated corpus summary:

```txt
300 cases, 1039/1661 models passed, 622 failures
```

Generated friendly-baseline summary:

```txt
8 cases, 39/48 models passed, 9 failures
```

Generated downstream consumer summary:

```txt
5 cases, 27/32 models passed, 5 failures
```

## Verification Gate

`./tools/verify_all.sh` currently covers:

- debug build and CTest
- release build and CTest
- installed package smoke
- demo transcript generation
- benchmark generation
- 300-case corpus artifacts
- friendly-baseline corpus artifact
- downstream installed-package corpus smoke

The current CTest suite contains 34 tests, including both in-tree corpus
executables.

## Generated Evidence Files

After `./tools/verify_all.sh`, the proof artifacts are:

- `build/corpus-summary.txt`
- `build/corpus-report.md`
- `build/corpus-report.csv`
- `build/corpus-report.json`
- `build/corpus-analysis.md`
- `build/corpus-suite-failures.svg`
- `build/corpus-family-cases.svg`
- `build/corpus-friendly-baselines.md`
- `build/downstream-corpus-report.md`
- `build/benchmark/benchmark.md`
- `build/demo-transcript.md`

## Remaining Proof Gaps

- more external/downstream projects
- false-positive tracking for user-authored expectations
- historical benchmark trend data
- CI history across compilers/platforms
- final poster figure selection from the generated CSV/SVG artifacts
