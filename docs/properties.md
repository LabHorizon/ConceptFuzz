# Property Helpers

Property helpers are named wrappers around `cf::check`. They are useful when a
test wants to assert a common generic-code assumption without rewriting the same
lambda in every example.

## Header

```cpp
#include <conceptfuzz/conceptfuzz.hpp>
```

The umbrella header includes `conceptfuzz/properties/common.hpp`.

## Available Helpers

| Helper | Checks |
|---|---|
| `cf::properties::copy_constructible<suite>()` | every model is copy constructible |
| `cf::properties::default_initializable<suite>()` | every model is default initializable |
| `cf::properties::move_constructible<suite>()` | every model is move constructible |
| `cf::properties::nothrow_move_constructible<suite>()` | every model has nothrow move construction |
| `cf::properties::nothrow_copy_constructible<suite>()` | every model has nothrow copy construction |
| `cf::properties::common_range<suite>()` | every model is a common range |
| `cf::properties::sized_range<suite>()` | every model is a sized range |
| `cf::properties::forward_range<suite>()` | every model is a forward range |
| `cf::properties::contiguous_range<suite>()` | every model is a contiguous range |
| `cf::properties::has_data<suite>()` | every model exposes `data()` |
| `cf::properties::has_c_str<suite>()` | every model exposes `c_str()` returning `const char *` |
| `cf::properties::implicitly_convertible_to_int<suite>()` | every model converts implicitly to `int` |

Each helper accepts an optional case name:

```cpp
auto out = cf::properties::copy_constructible<cf::regular::value_suite>(
    "my algorithm copies values");
```

## Why Helpers Matter

The base `cf::check` API is the most flexible interface. Property helpers are
deliberately less flexible but easier to scan in a test file.

Good uses:

- smoke-testing a generic algorithm against known assumption classes
- building a quick demo bundle
- documenting intended concept strength
- creating regression tests for previously found hidden assumptions

Poor uses:

- replacing custom semantic properties
- claiming a helper proves algorithm correctness
- checking suites where the named property is irrelevant

## Demo

`conceptfuzzpp_property_showcase` runs five helpers across values, ranges,
containers, strings, and numeric values, then aggregates them with
`cf::report_bundle`.
