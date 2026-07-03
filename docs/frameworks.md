# Framework Examples

ConceptFuzz++ adapters are dependency-light. The headers can be included without
Catch2 or GoogleTest, while the optional macros plug into those frameworks when
their assertion macros are already available.

## Plain CTest-Style Executable

```cpp
auto out = cf::adapters::plain::require<cf::ranges::input_suite>(
    "sum accepts input ranges",
    []<class tag>(tag) {
        using r = typename tag::type;
        r xs{std::array<int, 4>{1, 2, 3, 4}};
        cf::expect(sum(xs) == 10, "sum mismatch");
    });
```

## Catch2

```cpp
TEST_CASE("sum accepts forward ranges") {
    CF_CATCH2_REQUIRE_SUITE(cf::ranges::forward_suite, "sum forward ranges", {
        using r = CF_MODEL_TYPE;
        r xs{std::array<int, 4>{1, 2, 3, 4}};
        CF_EXPECT_MSG(sum(xs) == 10, "sum mismatch");
    });
}
```

## GoogleTest

```cpp
TEST(Sum, AcceptsForwardRanges) {
    CF_GTEST_ASSERT_SUITE(cf::ranges::forward_suite, "sum forward ranges", {
        using r = CF_MODEL_TYPE;
        r xs{std::array<int, 4>{1, 2, 3, 4}};
        CF_EXPECT_MSG(sum(xs) == 10, "sum mismatch");
    });
}
```

## Compile-Time Suite Predicates

```cpp
template <class t>
struct is_input_range : std::bool_constant<std::ranges::input_range<t>> {};

CF_STATIC_ASSERT_SUITE(cf::ranges::input_suite, is_input_range);
```

`tests/framework_macros.cpp` compile-tests the framework macro surface with
small stand-in assertion macros, so the adapter macro expansion is covered
without adding external test-framework dependencies.
