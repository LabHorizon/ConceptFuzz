# ConceptFuzz++: Fuzzing the Type Space of Generic C++

## Introduction

Generic C++ code is routinely tested against one friendly type. A template
that passes every unit test with `std::vector<int>` can still break on
conforming arguments: `std::vector<bool>`-style proxy references, single-pass
input ranges, random-access iterators over non-contiguous storage, move-only
callables, allocators that actually fail. C++20 concepts do not catch this,
because a concept checks that required expressions are valid, not that the
template body avoids assuming more than the concept promises.

ConceptFuzz++ is a header-only C++20/23 library (namespace `cf`, CMake package
`conceptfuzzpp`, version 0.1.0, MIT license) that treats types as fuzzing
inputs. A user writes one property; the library runs it across curated suites
of archetypes, types that satisfy the declared concept while withholding every
guarantee the concept does not make. Terminology used throughout: a case is
one named property checked across one suite, and a model evaluation is one
archetype model run under one case.

## Relevance

This is not `static_assert` and not a hand-rolled type list.
`static_assert(Concept<T>)` asks whether a type satisfies a concept;
ConceptFuzz++ asks the inverse, whether the template body survives every type
that satisfies it. Relative to prior art: Boost Concept Check-style archetypes
test whether a template compiles against minimal models; property-based
testing tools such as RapidCheck vary runtime values for a fixed type; and
standard-library implementers keep similar in-tree runtime test archetypes
(libc++'s `test_iterators.h`). ConceptFuzz++ packages that last idea as
installable, annotated suites for user code: behavioral properties run across
semantic edge-case models, catching bugs that compile cleanly and only
misbehave at run time. Each archetype is built to expose one specific
stronger-than-declared assumption, so every failure report names the model,
the archetype's targeted assumption, and a concrete fix direction, for example
cache the input range before replaying it, or require
`std::ranges::forward_range`.

The demonstration is deliberately unexotic. Each poster hook first shows
ordinary STL/value-style tests passing, then runs the same code across a
suite. In the table, results count model evaluations per case, so 10/11 means
10 of 11 archetype models passed:

| Hook | Suite | Models passed |
|---|---|---:|
| vector fuzz passes; single-pass stream fails replay | `ranges::input_suite` | 10/11 |
| pointer tests pass; random-access iterator is not contiguous | `iterator::random_access_suite` | 0/1 |
| `vector<bool>`-style proxy reference breaks address-taking | `iterator::forward_suite` | 1/2 |
| `string_view` literal passes; non-borrowed temporary dangles | `ranges::lifetime_suite` | 1/3 |
| vector iterator passes; output iterator cannot be read | `iterator::output_suite` | 0/1 |

The table shows five of the nine hook cases; some suites intentionally contain
a single targeted model, so 0/1 means the one adversarial model for that
boundary failed. The full poster-hook run covers 9 cases with 29/39 model
evaluations passing; the 10 failures are intentional and are exactly the bugs
the friendly tests missed. An 8-case friendly-baseline corpus (39/48 model
evaluations, 9 intentional failures) repeats the pattern for input ranges,
strings, numerics, allocators, lockables, containers, callables, and regular
values.

## Discussion

Suites cover ranges, iterators, regular values, compile-time values,
exception-safety values, containers, strings, numeric-like values, callables,
allocators, and lockable-like objects. Usage is one call:

```cpp
auto report = cf::check<cf::ranges::input_suite>(
    "input range consumed twice", replay_property);
```

The design favors curated, explainable archetypes over arbitrary type
generation, so failures are actionable in code review: the report says which
standard-library boundary was crossed and whether to weaken the implementation
or strengthen the constraint. "Fuzzing" here means systematic variation of the
type axis: today's suites are deterministic curated enumerations, and
generative type sampling is future work. Two further scope notes. Some suites
(strings, numeric-like values, lockables) target concept-like families rather
than standard concepts, and the lockable suite includes models that exceed the
standard contract (a throwing `unlock`, which `BasicLockable` forbids) to
probe error paths. And type-space failures that manifest as compile errors
surface at template instantiation; the runtime reports cover conforming models
whose behavior, not compilation, breaks the property.

Evidence in the repository: a deterministic self-verification corpus of 300
named scenario cases, built from roughly 100 distinct property/suite checks,
producing 1,661 model evaluations with 622 intentional failures. Every corpus
case is authored to fail on its target model, so these numbers verify the
archetypes, runner, and reports; they are not real-world discovery rates.
Additionally: 9 poster-hook cases; 8 friendly-baseline cases; 5 examples
consuming the installed CMake package; and 34/34 CTest tests passing in both
Debug and Release, with assertions kept active in Release so release runs are
real runs.

External evidence: 31 probes instantiate public template APIs of pinned
releases of {fmt} 11.1.4, nlohmann/json 3.11.3, cppitertools 2.1, and Abseil
20240722.0 with ConceptFuzz++ archetypes, with `std::ranges` as a control
group. Results, each re-reproduced and checked against the library's
documentation: 3 confirmed hidden assumptions (`fmt::format("{}", range)`
rejects the proxy-reference range that `fmt::join` formats; both
`json::parse` overloads document iterators or `begin()`/`end()` but require
legacy Cpp17 iterators, failing deep inside `input_adapter` on conforming
C++20 models); 5 documented requirements that still surface as deep
instantiation error walls rather than named constraints; 6 clean rejections;
17 passes. The constrained `std::ranges` control produced zero hidden
assumptions and zero error walls. Reproducible via
`tools/run_external_probes.sh`, which re-verifies every expected compile
failure on each run.

Limitations, stated plainly: ConceptFuzz++ does not prove generic code
correct, does not synthesize arbitrary concepts, and does not replace value
fuzzing. It is an executable assumption-testing layer for the type axis that
value fuzzers do not explore.

## Completion Status

Done: the header-only library and suites, 34/34 Debug and Release CTest runs,
the 300-case corpus with generated Markdown/JSON/CSV/SVG reports,
installed-package downstream examples, GitHub Actions CI configured for
Ubuntu (GCC, Clang), macOS (Clang), and Windows (MSVC), and the 31-probe
external-evidence run against pinned {fmt}, nlohmann/json, cppitertools, and
Abseil with a `std::ranges` control.

Before the presentation: publish the repository at
github.com/Satwik-Sinha/conceptfuzzpp with tag v0.1.0 and green public CI
runs, extend the external probes to more entry points per library, turn the
top three hooks into a polished poster panel with QR links, and write a
fixed-code walkthrough for each top hook.

## Supporting Material

Repository: github.com/Satwik-Sinha/conceptfuzzpp (public by the poster
session, tagged v0.1.0). Artifacts to link by QR code:
`docs/poster-impact-hooks.md` and `corpus/external/README.md` (external-probe
provenance and classification) plus the generated corpus, transcript,
benchmark, external-probe, and downstream reports (regenerated by
`tools/verify_all.sh` and `tools/run_external_probes.sh`, attached to the
tagged release).

Presenter contact: Satwik Sinha, singh.vais@northeastern.edu, independent.

Brief biography: Satwik Sinha is an independent C++ developer and the author of
ConceptFuzz++. His work focuses on generic programming, C++20 concepts, and
test tooling that makes template contracts executable. ConceptFuzz++ grew out
of investigating why concept-constrained code still breaks on conforming but
inconvenient types.
