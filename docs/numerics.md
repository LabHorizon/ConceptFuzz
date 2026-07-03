# Numeric Archetypes

The numeric suite targets arithmetic-like types used by generic algorithms.
It is not a replacement for arbitrary precision libraries or numeric analysis;
it exists to make hidden arithmetic assumptions visible in tests.

## Suite

`cf::numeric::arithmetic_suite` currently contains:

| Model | Purpose |
|---|---|
| `regular_number` | friendly arithmetic-like baseline |
| `explicit_number` | arithmetic value that does not implicitly convert to `int` |
| `move_only_number` | arithmetic value that cannot be copied |
| `throwing_division_number` | division may fail even with a nonzero denominator |
| `counted_number` | tracks arithmetic operations, comparisons, and conversions |

`cf::numeric::all_suite` and `cf::numeric::suite` are aliases for
`arithmetic_suite`.

## Hidden Assumptions

The current suite is designed to catch:

- converting arithmetic-like objects to `int` implicitly
- copying numeric objects unnecessarily
- assuming division by a nonzero denominator cannot throw
- accidentally performing extra arithmetic, comparisons, or conversions
- treating all numeric-like types as builtin scalar values

## Typical Check

```cpp
auto out = cf::check<cf::numeric::arithmetic_suite>(
    "score accepts arithmetic-like values",
    []<class tag>(tag) {
        using number = typename tag::type;
        number a{8};
        number b{2};
        cf::expect(static_cast<int>(score(a, b)) == 10);
    });
```

Prefer explicit casts in tests when an integer value is needed for assertions.
The suite intentionally includes a model that rejects implicit conversion.

## Demo

`conceptfuzzpp_bad_numerics` demonstrates:

- implicit integer conversion is not guaranteed
- arithmetic-like values may be move-only
- division can fail outside the divide-by-zero path
- counted numbers reveal operation and conversion volume
