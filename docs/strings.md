# String Archetypes

The string suite targets generic code that accepts string-like objects but
quietly assumes the full `std::string` surface.

## Suite

`cf::strings::string_suite` currently contains:

| Model | Purpose |
|---|---|
| `plain_string` | friendly string-like baseline with `data()` and `c_str()` |
| `non_null_terminated_string` | contiguous character storage without `c_str()` |
| `move_only_string` | string-like value that cannot be copied |
| `throwing_append_string` | append and push-back operations may throw |
| `counted_string` | tracks iteration, size checks, data access, `c_str()`, and appends |

`cf::strings::all_suite` and `cf::strings::suite` are aliases for
`string_suite`.

## Hidden Assumptions

The current suite is designed to catch:

- assuming every string-like type exposes `c_str()`
- assuming contiguous character storage is null-terminated
- copying string-like objects unnecessarily
- assuming append/growth always succeeds
- repeatedly scanning or converting string-like inputs without noticing cost

## Typical Check

```cpp
auto out = cf::check<cf::strings::string_suite>(
    "normalizer accepts string-like inputs",
    []<class tag>(tag) {
        using text = typename tag::type;
        text x{std::string_view{"abc"}};
        cf::expect(normalize(x).size() == 3);
    });
```

Use `std::string_view` in generic tests when constructing these models. That
avoids accidental overload selection against boolean control constructors on
the throwing model.

## Demo

`conceptfuzzpp_bad_strings` demonstrates:

- `c_str()` is not a universal string-like operation
- string-like objects are not always copy constructible
- append can fail
- counted strings reveal repeated observation and mutation
