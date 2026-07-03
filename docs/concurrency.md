# Concurrency Archetypes

The concurrency suite currently focuses on lockable-like types. It is not a
race detector; it varies lock operation behavior so generic synchronization
helpers can be tested against inconvenient but valid lockable surfaces.

## Lockable Suite

`cf::concurrency::lockable_suite` currently contains:

| Model | Purpose |
|---|---|
| `regular_mutex` | friendly non-copyable lockable baseline |
| `failing_try_lock_mutex` | exposes code that ignores the false path from `try_lock` |
| `throwing_lock_mutex` | exposes code that assumes acquisition cannot throw |
| `throwing_unlock_mutex` | exposes code that assumes release cannot throw for every lockable-like model |
| `counted_mutex` | measures lock, unlock, and try-lock attempts |

`cf::concurrency::all_suite` and `cf::concurrency::suite` are aliases for
`lockable_suite`.

## Current Demo Failures

The built `conceptfuzzpp_bad_concurrency` example demonstrates:

- `try_lock` may report contention
- `lock` may throw
- `unlock` may throw for generic lockable-like models
- counted mutexes make extra acquisition and release behavior visible
