# Benchmarks And Demo Artifacts

ConceptFuzz++ includes lightweight local tooling for poster and CI evidence.

## Benchmark Snapshot

Run:

```sh
./tools/benchmark.sh
```

The script writes:

- `build/benchmark/benchmark.md`
- one per-step log file under `build/benchmark`

Measured steps currently include:

- debug configure
- debug build
- debug test run
- range demo
- range lifetime demo
- compile-time value demo
- exception value demo
- container demo
- concurrency demo
- string demo
- numeric demo
- iterator demo
- report format demo
- adapter showcase demo
- fix patterns demo
- poster hooks demo
- diagnostics showcase demo
- property showcase demo
- corpus runner
- friendly baseline corpus

This is not a microbenchmark of a user algorithm. It is a packaging benchmark
for compile/test/demo overhead in the current repository.

## Demo Transcript

Run:

```sh
./tools/capture_demos.sh
```

The script builds the debug preset and writes `build/demo-transcript.md`, which
captures the current output of all public demo executables.

The transcript is intended for poster screenshots, README excerpts, and CI
artifacts.

## Corpus Report

Run:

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

These files summarize the real-world-style corpus cases under `corpus/`.

## Downstream Corpus Smoke

Run:

```sh
./tools/downstream_corpus_smoke.sh
```

The script installs the package, configures `corpus/downstream/` as a separate
CMake consumer, and writes `build/downstream-corpus-report.md`.
