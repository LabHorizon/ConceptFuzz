# Exception-Safety Archetypes

The exception suite focuses on hidden assumptions that regular values also have
`noexcept` copy, equality, or ordering operations.

## Value Suite

`cf::exception::value_suite` currently contains:

| Model | Purpose |
|---|---|
| `noexcept_value` | friendly value with nothrow copy, equality, and ordering |
| `throwing_copy_value` | exposes nothrow-copy assumptions |
| `throwing_equality_value` | exposes nothrow-equality assumptions |
| `throwing_less_value` | exposes nothrow-ordering assumptions |
| `counted_exception_value` | measures copies, assignments, equality checks, and ordering checks |

`cf::exception::all_suite` and `cf::exception::suite` are aliases for
`value_suite`.

## Current Demo Failures

The built `conceptfuzzpp_bad_exceptions` example demonstrates:

- copy construction is not always `noexcept`
- copy assignment is not always `noexcept`
- equality comparison is not always `noexcept`
- ordering comparison is not always `noexcept`
- counted exception values make copy and comparison behavior visible
