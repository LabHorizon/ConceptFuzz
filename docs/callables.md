# Callable Archetypes

The callable suite focuses on assumptions generic code often makes about
function objects beyond basic invocation.

## Invocable Suite

`cf::callable::invocable_suite` currently contains:

| Model | Purpose |
|---|---|
| `regular_callable` | friendly copyable const-callable baseline |
| `move_only_callable` | exposes accidental callable copy requirements |
| `mutable_callable` | exposes incorrect const-invocation requirements |
| `lvalue_only_callable` | exposes forced rvalue-invocation requirements |
| `throwing_callable` | exposes incorrect `noexcept` invocation assumptions |
| `counted_callable` | measures unintended copies, moves, assignments, and calls |

`cf::callable::callable_suite`, `cf::callable::all_suite`, and
`cf::callable::suite` are currently aliases for `invocable_suite`.

## Current Demo Failures

The built `conceptfuzzpp_bad_callables` example demonstrates:

- callables are not always copy constructible
- callables are not always invocable through `const`
- callables are not always invocable as rvalues
- callable invocation is not always `noexcept`
- counted callables make accidental copies and calls visible
