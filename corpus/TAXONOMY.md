# Corpus Taxonomy

The corpus is grouped by hidden-assumption family. A case may look like an
application feature, but it should map to one concrete generic-programming
assumption.

## Assumption Families

| Family | Question The Case Asks | Main Suites |
|---|---|---|
| Range traversal | Does the code accidentally require replayable, common, sized, or borrowed ranges? | `ranges::*` |
| Iterator reference | Does the code assume dereference returns a stable lvalue reference? | `iterator::*` |
| Storage layout | Does the code assume all sequence containers are contiguous or expose `data()`? | `container::*` |
| Value regularity | Does the code require copy, default construction, implicit conversion, or nothrow moves? | `regular::*` |
| Exception boundary | Does the code assume copy, equality, ordering, or mutation cannot throw? | `exception::*` |
| String interop | Does the code assume string-like inputs expose `c_str()` or append cannot fail? | `strings::*` |
| Numeric interop | Does the code assume numeric wrappers narrow implicitly or divide safely? | `numeric::*` |
| Callable storage | Does the code assume callables are copyable, regular, const-callable, or noexcept? | `callable::*` |
| Allocator behavior | Does the code assume allocation succeeds or allocator state is irrelevant? | `allocator::*` |
| Lock behavior | Does the code assume `try_lock`, `lock`, or `unlock` cannot fail? | `concurrency::*` |
| Compile-time use | Does the code assume regular values are literal or constexpr-capable? | `compiletime::*` |

## Current Coverage

The current runner contains 300 deterministic expected-failure cases:

- 50 individually named seed cases
- 50 scaled scenario cases across ten recurring assumption families
- 50 additional cases focused on sizing, lifetime, storage, default construction,
  exception safety, append, division, const invocation, allocator equality, and
  lock acquisition
- 50 additional cases focused on multi-pass traversal, common forward ranges,
  copied range handles, iterator references, nothrow moves, container copies,
  string copies, numeric copies, and noexcept callbacks
- 100 additional cases focused on common endpoints, lifetime sizing, insertion,
  ordering, push-back, implicit conversion, rvalue invocation, allocator
  propagation, unlock guarantees, literal values, full-range forwarding,
  lvalue references, contiguous iterators, output readability, assignment,
  C interop, division guarantees, callable regularity, and copied lockables

Generated summary from the current corpus:

```txt
300 cases, 1039/1661 models passed, 622 failures
```

## Counting Rule

A corpus row counts as evidence only when it is deterministic, expected to fail
on at least one adversarial model, and mapped to one family above. Scenario-only
duplicates should not be added unless they represent a distinct application
context worth charting.
