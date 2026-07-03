# Poster Plan

## Main Claim

ConceptFuzz++ fuzzes the type space of generic C++ and exposes hidden
assumptions that normal tests with friendly STL types miss.

## Evidence Line

The current verified snapshot has 300 real-world-style corpus cases, 1,661
model evaluations, 622 expected failures, 8 friendly-baseline examples, and 5
installed-package downstream consumer examples.

## Poster Panels

1. Problem: value fuzzing is not enough for generic C++.
2. Core idea: run one property over many conforming archetypes.
3. Range example: `std::vector<int>` passes, input range model fails.
4. Failure report: model, suite, hidden assumption, fix.
5. Breadth: ranges, iterators, values, containers, strings, numerics,
   callables, allocators, and lockable-like models.
6. Results: corpus failures, friendly-baseline contrast, compile/test cost.
7. Boundaries: not formal verification, not random input fuzzing, not arbitrary
   concept synthesis.

## CppCon PDF Section Mapping

The submission PDF must present the four sections CppCon requires. They map to
this plan as follows:

- Introduction: the main claim and the value-fuzzing gap (panels 1-2).
- Relevance: familiar C++ traps that working generic-code authors hit, drawn
  from the impact hooks and the range example (panels 3 and 5).
- Discussion: failure-report anatomy, fix directions, and the scoped
  boundaries (panels 4 and 7).
- Completion Status: the verified evidence line — corpus cases, model
  evaluations, expected failures, and passing test runs (panel 6).

Hard constraints: a single PDF attachment, at most three pages, full contact
information and a brief biography inside the same PDF, and a submission
deadline of 15 July 2026.

## Demo Cases

- poster hook: ordinary STL/value-style tests pass before ConceptFuzz++ reports
  the hidden type assumptions
- range consumed twice
- non-common sentinel assumption
- proxy reference assumption
- output iterator read assumption
- non-borrowed temporary range assumption
- accidental copy/default construction
- literal versus runtime-only regular value assumptions
- exception guarantee assumptions for copy/equality/ordering
- container contiguity, `data()`, copyability, and insertion-failure assumptions
- try-lock and lock/unlock operation assumptions
- callable const/ref/noexcept assumptions
- allocator state and propagation assumptions
- iterator proxy/contiguity/output assumptions
- borrowed range lifetime assumptions
- buggy versus fixed input-range algorithm

## Submission Assets

- final repository QR code
- one-page API example
- impact-hook ranking from `docs/poster-impact-hooks.md`
- poster hook transcript from `./build/debug/conceptfuzzpp_poster_hooks`
- benchmark table from `tools/benchmark.sh`
- failing-test transcript from `tools/capture_demos.sh`
- corrected implementation diff
- framework adapter snippets
- one limitation slide/panel with the scoped claims
