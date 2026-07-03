# Range Archetypes

The current range suite focuses on assumptions common in generic algorithms.

## Input Suite

`cf::ranges::input_suite` currently contains:

| Model | Purpose |
|---|---|
| `common_input_range<>` | friendly baseline input range |
| `non_common_input_range<>` | exposes iterator/sentinel type assumptions |
| `value_input_range<>` | exposes lvalue-reference assumptions |
| `sized_input_range<>` | exposes sized input ranges that are still not forward ranges |
| `sized_non_common_input_range<>` | exposes that `sized_range` does not imply `common_range` |
| `move_only_input_range<>` | exposes copyability assumptions |
| `single_pass_input_range<>` | exposes accidental multi-pass use |
| `proxy_input_range<>` | exposes proxy-reference assumptions |
| `move_only_input_view<>` | exposes view/copyability assumptions |
| `borrowed_input_view<>` | exposes temporary ranges whose iterators can outlive the range object |
| `non_borrowed_input_view<>` | exposes temporary ranges whose iterators can dangle |

## Forward Suite

`cf::ranges::forward_suite` currently contains:

| Model | Purpose |
|---|---|
| `common_forward_range<>` | reusable forward-range baseline |
| `non_common_forward_range<>` | forward range with distinct sentinel type |

## All Suite

`cf::ranges::all_suite` concatenates the input and forward suites.

## Sized Suite

`cf::ranges::sized_suite` contains:

| Model | Purpose |
|---|---|
| `common_input_range<>` | non-sized baseline |
| `sized_input_range<>` | sized common input range |
| `sized_non_common_input_range<>` | sized range with distinct sentinel type |
| `borrowed_input_view<>` | sized borrowed view |

## Lifetime Suite

`cf::ranges::lifetime_suite` contains:

| Model | Purpose |
|---|---|
| `borrowed_input_view<>` | borrowed temporary range model |
| `non_borrowed_input_view<>` | non-borrowed temporary range model |
| `move_only_input_view<>` | move-only non-borrowed view model |

## Current Demo Failures

The built `conceptfuzzpp_bad_ranges` example demonstrates:

- input ranges cannot always be consumed twice
- not all ranges are common ranges
- dereference does not always return an lvalue reference

The built `conceptfuzzpp_bad_range_lifetimes` example demonstrates:

- input ranges are not always sized
- sized ranges are not always common ranges
- temporary ranges are not always borrowed ranges
- lifetime-focused APIs do not always have cheap size
