#include <conceptfuzz/conceptfuzz.hpp>

#include <concepts>
#include <iostream>
#include <ranges>
#include <type_traits>

template <class t>
struct is_input_range : std::bool_constant<std::ranges::input_range<t>> {};

template <class t>
struct is_movable : std::bool_constant<std::movable<t>> {};

int main() {
    CF_STATIC_ASSERT_SUITE(cf::ranges::input_suite, is_input_range);
    CF_STATIC_ASSERT_SUITE(cf::regular::value_suite, is_movable);

    auto ok = cf::adapters::plain::require<cf::iterator::forward_suite>(
        "forward iterator models satisfy forward_iterator",
        []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(std::forward_iterator<it>, "not a forward iterator");
        });
    std::cout << ok.summary() << "\n\n";

    auto out = CF_FUZZ_ALLOCATOR("allocator state assumptions", cf::allocator::allocator_suite, {
        using alloc = CF_MODEL_TYPE;
        CF_EXPECT_MSG(
            std::allocator_traits<alloc>::is_always_equal::value,
            "allocator has meaningful state");
    });

    std::cout << cf::format_report(out, cf::report_format::markdown);
}
