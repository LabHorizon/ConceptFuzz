# Adapters And API Helpers

ConceptFuzz++ ships dependency-light adapters for direct tests and optional
test-framework integration.

## Static Assertions

`include/conceptfuzz/adapters/static_assert.hpp` provides:

| API | Purpose |
|---|---|
| `all_models_v<suite, pred>` | true when every model satisfies a predicate |
| `any_model_v<suite, pred>` | true when at least one model satisfies a predicate |
| `passing_models_v<suite, pred>` | number of passing models |
| `failing_models_v<suite, pred>` | number of failing models |
| `CF_STATIC_ASSERT_SUITE(suite, pred)` | compile-time all-model assertion |
| `CF_STATIC_ASSERT_ANY(suite, pred)` | compile-time any-model assertion |

A predicate is a class template with one type parameter. The helpers
instantiate it once per model type in the suite as `pred<model>`, and each
instantiation must expose a static constexpr `value` convertible to `bool`.
The usual pattern derives from `std::bool_constant`:

```cpp
template <class t>
struct is_input_range : std::bool_constant<std::ranges::input_range<t>> {};

CF_STATIC_ASSERT_SUITE(cf::ranges::input_suite, is_input_range);
```

## Plain Adapter

`cf::adapters::plain::check` returns a `cf::report`.

`cf::adapters::plain::require` and `require_ok` throw `cf::expectation_failure`
with the formatted report when a suite fails. This works well with CTest and
simple executable tests.

## Catch2 And GoogleTest Shims

`cf::adapters::catch2` and `cf::adapters::gtest` expose the same dependency-free
`check` and `require` functions.

The headers also define optional macros:

| Macro | Purpose |
|---|---|
| `CF_CATCH2_CHECK_SUITE` | Catch2 non-fatal suite check |
| `CF_CATCH2_REQUIRE_SUITE` | Catch2 fatal suite check |
| `CF_GTEST_EXPECT_SUITE` | GoogleTest non-fatal suite check |
| `CF_GTEST_ASSERT_SUITE` | GoogleTest fatal suite check |

These macros expect the corresponding framework macros to be available at the
call site.

## Concise Suite Macros

`include/conceptfuzz/core/macros.hpp` provides:

| Macro | Purpose |
|---|---|
| `CF_CHECK_SUITE` | run `cf::check` with a body block |
| `CF_CHECK_SUITE_WITH_CONFIG` | run `cf::check` with an explicit config |
| `CF_EXPECT` | expectation with stringized expression |
| `CF_EXPECT_MSG` | expectation with explicit message |
| `CF_MODEL_TYPE` | current model type inside a suite body |
| `CF_FUZZ_RANGE` | range-oriented alias for `CF_CHECK_SUITE` |
| `CF_FUZZ_VALUE` | value-oriented alias for `CF_CHECK_SUITE` |
| `CF_FUZZ_CALLABLE` | callable-oriented alias for `CF_CHECK_SUITE` |
| `CF_FUZZ_ALLOCATOR` | allocator-oriented alias for `CF_CHECK_SUITE` |
