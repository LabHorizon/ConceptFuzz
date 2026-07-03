# Poster Demo Script

This script is intended for a live walkthrough or recorded poster video.

## Setup

Run:

```sh
./tools/verify_all.sh
```

Open:

- `build/demo-transcript.md`
- `build/benchmark/benchmark.md`
- `docs/one-page-api.md`
- `docs/assumption-catalog.md`

## Opening

State the thesis:

> Your constraints compile, but your assumptions can still be stronger than
> your concepts.

Show a friendly test:

```cpp
std::vector<int> xs{1, 2, 3};
my_algorithm(xs);
```

Explain that value fuzzing changes the numbers, while ConceptFuzz++ changes
the types.

## Hook Panel

Run:

```sh
./build/debug/conceptfuzzpp_poster_hooks
```

Point at:

- ordinary `std::vector`, `std::string`, `std::function`, pointer, and
  `std::allocator` tests pass first
- the same contracts fail against single-pass ranges, node containers,
  non-null-terminated strings, move-only callables, throwing allocators,
  non-contiguous random-access iterators, proxy references, non-borrowed
  temporaries, and output-only iterators

Use this panel as the poster opener because it directly answers why ordinary
testing and value fuzzing miss the bug class.

## Range Panel

Run or show:

```sh
./build/debug/conceptfuzzpp_bad_ranges
```

Point at:

- input range consumed twice
- non-common sentinel
- proxy reference
- move-only range

Explain the fix decision:

- support the weaker range concept
- or require the stronger concept honestly

## Value Panel

Run:

```sh
./build/debug/conceptfuzzpp_bad_values
```

Point at:

- move-only value
- non-default value
- explicit conversion
- throwing move

The message is that regular-looking values are not always scalar-looking.

## Container And String Panel

Run:

```sh
./build/debug/conceptfuzzpp_bad_containers
./build/debug/conceptfuzzpp_bad_strings
```

Point at:

- node container is not contiguous
- `data()` is not universal
- `c_str()` is not universal
- append can fail

This panel connects strongly to real application code because many generic APIs
quietly depend on `std::vector` and `std::string`.

## Numeric Panel

Run:

```sh
./build/debug/conceptfuzzpp_bad_numerics
```

Point at:

- explicit conversion
- move-only number
- throwing division
- counted operations

Use this panel to show that arithmetic-like does not mean builtin scalar.

## Callable, Allocator, Concurrency Panel

Run:

```sh
./build/debug/conceptfuzzpp_bad_callables
./build/debug/conceptfuzzpp_bad_allocators
./build/debug/conceptfuzzpp_bad_concurrency
```

Point at:

- move-only callable
- const/ref-qualified callable
- allocator propagation
- allocation failure
- `try_lock` false path
- throwing lock/unlock

This panel shows breadth.

## Diagnostics Panel

Run:

```sh
./build/debug/conceptfuzzpp_diagnostics_showcase
./build/debug/conceptfuzzpp_property_showcase
```

Explain:

- property helpers reduce boilerplate
- report bundles summarize multiple suite checks
- Markdown output can go directly into a poster or CI summary

## Benchmark Panel

Show:

```txt
build/benchmark/benchmark.md
```

Explain that the benchmark is a packaging and demo overhead snapshot, not a
microbenchmark of a user algorithm.

## Closing

Close with:

> ConceptFuzz++ does not prove generic code correct. It makes hidden concept
> assumptions executable, repeatable, and visible.

Then point to:

- one-page API
- assumption catalog
- release checklist
