#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <cassert>
#include <concepts>
#include <ranges>

using common_range = cf::archetypes::common_input_range<int, 4>;
using non_common_range = cf::archetypes::non_common_input_range<int, 4>;
using value_range = cf::archetypes::value_input_range<int, 4>;
using sized_range = cf::archetypes::sized_input_range<int, 4>;
using sized_non_common_range = cf::archetypes::sized_non_common_input_range<int, 4>;
using move_only_range = cf::archetypes::move_only_input_range<int, 4>;
using single_pass_range = cf::archetypes::single_pass_input_range<int, 4>;
using proxy_range = cf::archetypes::proxy_input_range<int, 4>;
using move_only_view = cf::archetypes::move_only_input_view<int, 4>;
using borrowed_view = cf::archetypes::borrowed_input_view<int, 4>;
using non_borrowed_view = cf::archetypes::non_borrowed_input_view<int, 4>;
using common_forward_range = cf::archetypes::common_forward_range<int, 4>;
using non_common_forward_range = cf::archetypes::non_common_forward_range<int, 4>;

static_assert(std::ranges::input_range<common_range>);
static_assert(std::ranges::common_range<common_range>);
static_assert(std::ranges::input_range<non_common_range>);
static_assert(!std::ranges::common_range<non_common_range>);
static_assert(std::ranges::input_range<value_range>);
static_assert(std::ranges::input_range<sized_range>);
static_assert(std::ranges::sized_range<sized_range>);
static_assert(std::ranges::common_range<sized_range>);
static_assert(std::ranges::input_range<sized_non_common_range>);
static_assert(std::ranges::sized_range<sized_non_common_range>);
static_assert(!std::ranges::common_range<sized_non_common_range>);
static_assert(std::ranges::input_range<move_only_range>);
static_assert(!std::copy_constructible<move_only_range>);
static_assert(std::ranges::input_range<single_pass_range>);
static_assert(!std::ranges::forward_range<single_pass_range>);
static_assert(std::ranges::input_range<proxy_range>);
static_assert(!std::is_lvalue_reference_v<std::ranges::range_reference_t<proxy_range>>);
static_assert(std::ranges::input_range<move_only_view>);
static_assert(std::ranges::view<move_only_view>);
static_assert(!std::copy_constructible<move_only_view>);
static_assert(std::ranges::input_range<borrowed_view>);
static_assert(std::ranges::view<borrowed_view>);
static_assert(std::ranges::sized_range<borrowed_view>);
static_assert(std::ranges::borrowed_range<borrowed_view>);
static_assert(std::ranges::input_range<non_borrowed_view>);
static_assert(std::ranges::view<non_borrowed_view>);
static_assert(!std::ranges::borrowed_range<non_borrowed_view>);
static_assert(std::ranges::forward_range<common_forward_range>);
static_assert(std::ranges::common_range<common_forward_range>);
static_assert(std::ranges::forward_range<non_common_forward_range>);
static_assert(!std::ranges::common_range<non_common_forward_range>);
static_assert(cf::suite_size_v<cf::ranges::input_suite> == 11);
static_assert(cf::suite_size_v<cf::ranges::forward_suite> == 2);
static_assert(cf::suite_size_v<cf::ranges::sized_suite> == 4);
static_assert(cf::suite_size_v<cf::ranges::lifetime_suite> == 3);
static_assert(cf::suite_size_v<cf::ranges::all_suite> == 13);

template <class range>
int sum(range &xs) {
    int out = 0;
    for (auto x : xs) {
        out += x;
    }
    return out;
}

int main() {
    int n = 0;
    cf::for_each_model<cf::ranges::input_suite>([&]<class tag>(tag) {
        using range = typename tag::type;
        static_assert(std::ranges::input_range<range>);

        range xs{std::array<int, 4>{1, 2, 3, 4}};
        assert(sum(xs) == 10);
        ++n;
    });
    assert(n == 11);

    n = 0;
    cf::for_each_model<cf::ranges::forward_suite>([&]<class tag>(tag) {
        using range = typename tag::type;
        static_assert(std::ranges::forward_range<range>);

        range xs{std::array<int, 4>{1, 2, 3, 4}};
        assert(sum(xs) == 10);
        assert(sum(xs) == 10);
        ++n;
    });
    assert(n == 2);

    single_pass_range xs{std::array<int, 4>{1, 2, 3, 4}};
    assert(sum(xs) == 10);
    assert(sum(xs) == 0);

    sized_range sr{std::array<int, 4>{1, 2, 3, 4}};
    assert(std::ranges::size(sr) == 4);
    assert(sum(sr) == 10);

    borrowed_view bv{std::array<int, 4>{1, 2, 3, 4}};
    assert(std::ranges::size(bv) == 4);
    assert(sum(bv) == 10);
}
