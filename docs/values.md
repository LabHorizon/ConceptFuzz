# Value Archetypes

The current value suite focuses on assumptions generic code often inherits from
friendly tests with `int`.

## Value Suite

`cf::regular::value_suite` currently contains:

| Model | Purpose |
|---|---|
| `regular_value` | friendly baseline value |
| `move_only_value` | exposes accidental copy requirements |
| `no_default_value` | exposes accidental default-construction requirements |
| `explicit_value` | exposes accidental implicit-conversion requirements |
| `throwing_move_value` | exposes incorrect `noexcept` move assumptions |
| `counted_copy_value` | measures unintended copies and assignments |

`cf::regular::boundary_suite` is currently an alias for `value_suite`.

## Current Demo Failures

The built `conceptfuzzpp_bad_values` example demonstrates:

- values are not always copy constructible
- values are not always default constructible
- values are not always implicitly convertible to scalar types
- move construction is not always `noexcept`
- copy-counted values make accidental copies visible
