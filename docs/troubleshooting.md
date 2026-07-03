# Troubleshooting

## The Suite Does Not Compile With My Property

First check whether the property body itself assumes more than the suite
promises.

For string-like models, prefer:

```cpp
text x{std::string_view{"abc"}};
```

For range models, prefer the documented array construction shape:

```cpp
range xs{std::array<int, 4>{1, 2, 3, 4}};
```

## A Failure Seems Obvious

That is often good.

ConceptFuzz++ is useful when it turns an implicit assumption into an explicit
report. If the algorithm really needs the stronger property, make that
requirement visible in the API.

## Too Many Models Fail

The property may be checking a broad assumption.

Split it into narrower checks:

- copyability
- default construction
- contiguity
- common range
- `c_str`
- nothrow operation

Smaller checks produce clearer reports.

## No Models Fail

That can mean:

- the algorithm respects the concept
- the property is too weak
- the suite does not cover the relevant assumption yet

Add a custom archetype or a custom property if the bug class is outside the
current suite.

## Type Names Differ Across Compilers

Type spelling is compiler-specific.

Tests should prefer substring checks for model names when exact spelling may
vary. The diagnostics helpers use substring matching for this reason.

## JUnit Output Is Not Full xUnit

The XML formatter is intentionally simple. It is designed for CI systems that
consume basic testcase/failure records.

Use JSON if you need richer machine-readable failure metadata.

## A Throwing Unlock Model Looks Strange

The concurrency suite is lockable-like rather than a full standard mutex model.
It exists to expose cleanup assumptions in generic lock wrappers.

If your API requires standard mutex semantics, document that stronger contract.

## A Numeric Model Is Move-Only

Arithmetic-like does not always mean scalar-like.

The move-only numeric model exists to catch code that stores or forwards
numeric wrappers by unnecessary copy.

## A String Model Has `data()` But No `c_str()`

Contiguous character storage and null-terminated C-string access are different
contracts.

Use `data()` with `size()` when null termination is not guaranteed.

## Package Smoke Fails

Run:

```sh
./tools/package_smoke.sh
```

Check the install prefix, umbrella header, generated CMake config, and target
namespace.

## Demo Transcript Fails

Run:

```sh
./tools/capture_demos.sh
```

Check that every demo target is added to CMake and listed in the script.

## Benchmark Script Fails

Run:

```sh
./tools/benchmark.sh
```

Check that each measured executable exists under `build/debug`.

## Full Verification Fails Late

`tools/verify_all.sh` has several phases.

Use the failing phase to narrow the issue:

- debug build/test failure means implementation or tests are broken
- release failure may indicate an optimization-sensitive bug
- package smoke failure means install/package config is broken
- transcript failure means demo wiring is broken
- benchmark failure means measured target wiring is broken
