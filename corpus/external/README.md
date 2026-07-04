# External Evidence Probes

These probes instantiate public template APIs of real, pinned open-source
libraries with ConceptFuzz++ archetypes and record exactly what happens.
`tools/run_external_probes.sh` fetches the pinned dependencies, runs every
runtime probe, and verifies that every expected compile failure still fails
(each lives behind a `-DPROBE_<NAME>` guard with the observed first error
line in a comment). Output: `build/external-report.md`.

Pinned targets:

| Target | Version | Probe file |
|---|---|---|
| {fmt} | 11.1.4 (`1239137`) | `probe_fmt.cpp` |
| nlohmann/json | v3.11.3 (`9cca280`) | `probe_json.cpp` |
| cppitertools | v2.1 (`539a5be`) | `probe_cppitertools.cpp` |
| Abseil | 20240722.0 (`4447c75`) | `probe_abseil.cpp` |
| C++ standard library (control) | Apple libc++ (`_LIBCPP_VERSION` printed at run time) | `probe_std_control.cpp` |

## Outcome classification

31 probes total: 17 pass, 14 do not. Every non-pass finding was re-reproduced
and then checked against the library's official documentation before
classification:

- **Hidden assumption** — the documentation or declared interface promises
  less than the implementation requires.
- **Error wall** — the requirement is documented, but a conforming C++20 type
  fails deep inside the implementation with an instantiation error instead of
  a named constraint at the API boundary.
- **Clean rejection** — a declared constraint or signature rejects the type at
  the boundary. This is the well-constrained behavior the control group shows.

| Library | Finding | Class |
|---|---|---|
| {fmt} | `fmt::format("{}", range)` selects the element formatter from the range's reference type, so a conforming proxy-reference input range is rejected — while `fmt::join` formats the same range fine | hidden assumption |
| nlohmann/json | `json::parse(first, last)` documents "a compatible iterator type" but requires legacy `std::iterator_traits` typedefs; a conforming C++20 proxy input iterator erupts inside `detail::input_adapter` | hidden assumption |
| nlohmann/json | `json::parse(range)` documents `begin()`/`end()` as sufficient; a conforming C++20 single-pass, non-common range fails deep in the body | hidden assumption |
| nlohmann/json | iterator-pair constructor, `insert`, and `CompatibleType` conversion reject foreign/move-only types by documented signature | clean rejection (3) |
| cppitertools | `iter::unique_everseen` needs `std::hash` for the element type; documented in the README but surfaces as an instantiation wall | error wall |
| Abseil | `absl::c_min_element` on non-common and C++20-input-only ranges, `absl::c_accumulate` and `absl::c_copy` on mutable-only ranges: documented as thin wrappers over legacy `std::` algorithms, but failures surface inside `c_end`/the algorithm body | error wall (4) |
| Abseil | `absl::c_distance` rejects a mutable-only range cleanly at its declared `const&` boundary | clean rejection |
| std (control) | `std::ranges::min_element` rejects a single-pass range by its declared `forward_range` constraint; `std::accumulate` requires same-type first/last by declared signature | clean rejection (2) |

The control group (`std::ranges`) produced no hidden assumptions and no error
walls across the same archetypes: constrained modern interfaces either work or
reject cleanly. Passing probes (17) include notable positives worth reporting
honestly: fmt handles single-pass, non-common, and move-only-element ranges;
cppitertools handles single-pass ranges across five entry points; nlohmann's
`basic_json` works with a stateful counted allocator.

Each probe's evidence line (runtime output or verbatim first compiler error)
is in the corresponding probe file next to the code that produced it.
