#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <memory>
#include <ranges>
#include <string>
#include <type_traits>

template <class t>
struct is_input_range : std::bool_constant<std::ranges::input_range<t>> {};

template <class t>
struct is_copy_constructible : std::bool_constant<std::copy_constructible<t>> {};

template <class t>
struct is_always_equal_allocator
    : std::bool_constant<std::allocator_traits<t>::is_always_equal::value> {};

int main() {
    static_assert(cf::adapters::static_asserts::all_models_v<cf::ranges::input_suite, is_input_range>);
    static_assert(!cf::adapters::static_asserts::all_models_v<cf::regular::value_suite, is_copy_constructible>);
    static_assert(cf::adapters::static_asserts::any_model_v<cf::regular::value_suite, is_copy_constructible>);
    static_assert(cf::adapters::static_asserts::failing_models_v<cf::regular::value_suite, is_copy_constructible> == 1);
    static_assert(cf::adapters::static_asserts::passing_models_v<cf::allocator::allocator_suite, is_always_equal_allocator> == 1);
    static_assert(cf::adapters::static_asserts::failing_models_v<cf::allocator::allocator_suite, is_always_equal_allocator> == 4);

    CF_STATIC_ASSERT_SUITE(cf::ranges::input_suite, is_input_range);
    CF_STATIC_ASSERT_ANY(cf::regular::value_suite, is_copy_constructible);

    auto ok = cf::adapters::plain::check<cf::ranges::forward_suite>(
        "forward ranges are forward ranges",
        []<class tag>(tag) {
            using r = typename tag::type;
            cf::expect(std::ranges::forward_range<r>);
        });
    assert(ok.ok());
    assert(ok.passed == 2);

    auto fail = cf::adapters::plain::check<cf::regular::value_suite>(
        "values are copy constructible",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::copy_constructible<value>, "not copy constructible");
        });
    assert(!fail.ok());
    assert(fail.failed() == 1);

    bool threw = false;
    try {
        cf::adapters::plain::require_ok(fail);
    } catch (const cf::expectation_failure &ex) {
        threw = true;
        std::string text = ex.what();
        assert(text.find("move_only_value") != std::string::npos);
    }
    assert(threw);

    auto fast = cf::check<cf::allocator::allocator_suite>(
        "stop on first allocator state failure",
        cf::config{.exhaustive = false, .stop_on_first_failure = true},
        []<class tag>(tag) {
            using alloc = typename tag::type;
            cf::expect(
                std::allocator_traits<alloc>::is_always_equal::value,
                "allocator has meaningful state");
        });
    assert(!fast.ok());
    assert(fast.total == 2);
    assert(fast.failed() == 1);

    auto macro_report = CF_CHECK_SUITE(cf::callable::invocable_suite, "macro callables", {
        using fn = CF_MODEL_TYPE;
        CF_EXPECT(std::invocable<fn &, int>);
    });
    assert(macro_report.ok());

    auto macro_fail = CF_FUZZ_ALLOCATOR("macro allocator failure", cf::allocator::allocator_suite, {
        using alloc = CF_MODEL_TYPE;
        CF_EXPECT_MSG(std::allocator_traits<alloc>::is_always_equal::value, "stateful allocator");
    });
    assert(!macro_fail.ok());
    assert(macro_fail.failed() == 4);

    auto c2 = cf::adapters::catch2::check<cf::callable::invocable_suite>(
        "catch2 shim",
        []<class tag>(tag) {
            using fn = typename tag::type;
            cf::expect(std::invocable<fn &, int>);
        });
    assert(c2.ok());

    auto gt = cf::adapters::gtest::check<cf::regular::value_suite>(
        "gtest shim",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::movable<value>);
        });
    assert(gt.ok());
}
