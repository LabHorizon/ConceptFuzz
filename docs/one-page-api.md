# One-Page API

## Include

```cpp
#include <conceptfuzz/conceptfuzz.hpp>
```

## Run A Suite

```cpp
auto out = cf::check<cf::ranges::input_suite>(
    "sum accepts input ranges",
    []<class tag>(tag) {
        using r = typename tag::type;
        r xs{std::array<int, 4>{1, 2, 3, 4}};
        cf::expect(sum(xs) == 10, "sum mismatch");
    });
```

## Print A Report

```cpp
std::cout << out << '\n';
std::cout << cf::format_report(out, cf::report_format::markdown);
std::cout << cf::format_report(out, cf::report_format::json);
```

## Main Suites

| Suite | Models |
|---|---|
| `cf::ranges::input_suite` | input range boundaries |
| `cf::ranges::forward_suite` | multi-pass range boundaries |
| `cf::ranges::sized_suite` | sized/non-sized and sized/non-common boundaries |
| `cf::ranges::lifetime_suite` | borrowed and non-borrowed temporary ranges |
| `cf::iterator::input_suite` | input iterator reference boundaries |
| `cf::iterator::forward_suite` | forward iterator proxy boundaries |
| `cf::iterator::random_access_suite` | random-access but non-contiguous iterator |
| `cf::iterator::output_suite` | output-only iterator behavior |
| `cf::regular::value_suite` | value copy/default/conversion/move boundaries |
| `cf::compiletime::value_suite` | literal versus runtime-only regular value boundaries |
| `cf::exception::value_suite` | nothrow copy/equality/ordering boundaries |
| `cf::container::sequence_suite` | container contiguity/copy/insertion boundaries |
| `cf::concurrency::lockable_suite` | try-lock and lock/unlock operation boundaries |
| `cf::strings::string_suite` | string-like c_str/copy/append boundaries |
| `cf::numeric::arithmetic_suite` | numeric conversion/copy/division boundaries |
| `cf::callable::invocable_suite` | callable copy/const/ref/noexcept boundaries |
| `cf::allocator::allocator_suite` | allocator equality/propagation/failure boundaries |

## Property Helpers

```cpp
auto out = cf::properties::contiguous_range<cf::container::sequence_suite>(
    "containers expose contiguous storage");
```

## Diagnostics

```cpp
cf::report_bundle bundle;
bundle.add(out);
std::cout << bundle.summary() << '\n';
std::cout << bundle.to_markdown();
```

## Adapter Macros

```cpp
CF_CHECK_SUITE(cf::callable::invocable_suite, "callable assumptions", {
    using fn = CF_MODEL_TYPE;
    CF_EXPECT(std::invocable<fn &, int>);
});
```

## Test Frameworks

```cpp
CF_CATCH2_REQUIRE_SUITE(cf::ranges::forward_suite, "ranges", {
    using r = CF_MODEL_TYPE;
    CF_EXPECT(std::ranges::forward_range<r>);
});

CF_GTEST_ASSERT_SUITE(cf::allocator::allocator_suite, "allocators", {
    using alloc = CF_MODEL_TYPE;
    CF_EXPECT((std::same_as<typename std::allocator_traits<alloc>::value_type, int>));
});
```
