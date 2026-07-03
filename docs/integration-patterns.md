# Integration Patterns

ConceptFuzz++ can be used at several levels of strictness.

## Local Exploration

Use direct reports while developing an algorithm:

```cpp
auto out = cf::check<cf::ranges::input_suite>("sum", property);
std::cout << out << '\n';
```

This is the fastest workflow when the algorithm is still changing.

## CTest Regression

Use `cf::adapters::plain::require_ok` in a normal executable:

```cpp
int main() {
    auto out = cf::properties::common_range<cf::ranges::input_suite>();
    cf::adapters::plain::require_ok(out);
}
```

`require_ok` throws `cf::expectation_failure` with the formatted report when
the suite fails, so the executable exits non-zero and CTest reports failure.
To run a property and check it in one step, use
`cf::adapters::plain::require<suite>(name, fn)` instead.

This keeps the test framework dependency-free.

## Static Assertions

Use static helpers when the property is purely type-level:

```cpp
template <class tag>
struct is_forward_model {
    using type = typename tag::type;
    static constexpr bool value = std::ranges::forward_range<type>;
};
```

Static checks are useful for validating suite definitions and adapter macros.

## Catch2-Style Tests

Use the Catch2 adapter macros when the surrounding project already uses Catch2:

```cpp
CF_CATCH2_REQUIRE_SUITE(cf::ranges::forward_suite, "forward ranges", {
    using range = CF_MODEL_TYPE;
    CF_EXPECT(std::ranges::forward_range<range>);
});
```

The adapter is dependency-light. It mirrors Catch2 assertion style but does not
force Catch2 into the core package.

## GoogleTest-Style Tests

Use the GoogleTest adapter macros in GTest projects:

```cpp
CF_GTEST_ASSERT_SUITE(cf::allocator::allocator_suite, "allocators", {
    using alloc = CF_MODEL_TYPE;
    CF_EXPECT((std::same_as<typename std::allocator_traits<alloc>::value_type, int>));
});
```

## CI Reports

Use JUnit-style output when CI can ingest XML:

```cpp
auto out = cf::properties::contiguous_range<cf::container::sequence_suite>();
std::cout << cf::to_junit(out);
```

Use JSON when a custom dashboard will parse failures:

```cpp
std::cout << cf::to_json(out);
```

Use Markdown when a CI summary or pull request comment should be readable:

```cpp
std::cout << cf::to_markdown(out);
```

## Demo Bundles

Use `cf::report_bundle` for demos:

```cpp
cf::report_bundle bundle;
bundle.add(cf::properties::copy_constructible<cf::regular::value_suite>());
bundle.add(cf::properties::has_c_str<cf::strings::string_suite>());
std::cout << bundle.to_markdown();
```

Bundle summaries are compact and stable, which makes them good poster assets.

## Project Adoption Path

1. Add one ConceptFuzz++ executable to an existing test suite.
2. Start with `cf::ranges::input_suite` or `cf::regular::value_suite`.
3. Add one property for a real algorithm.
4. Fix or document any failures.
5. Convert the check into a regression test.
6. Add property helpers for known recurring assumptions.
7. Add framework adapter macros only after direct reports are useful.

## Failure Triage

When a failure appears:

1. Read the model name.
2. Read the hidden-assumption hint.
3. Decide whether the implementation should be weaker or the contract stronger.
4. Add a focused regression test.
5. Avoid weakening the test to silence the model.

The most common mistake is to add a stronger concept requirement without asking
whether the algorithm actually needed it.
