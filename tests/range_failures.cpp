#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <cassert>
#include <concepts>
#include <ranges>
#include <type_traits>

template <class range>
int sum(range &xs) {
    int out = 0;
    for (auto x : xs) {
        out += x;
    }
    return out;
}

template <class range>
int sum_twice(range &xs) {
    return sum(xs) + sum(xs);
}

int main() {
    auto multi_pass_assumption =
        cf::check<cf::ranges::input_suite>("input range can be consumed twice", []<class tag>(tag) {
            using range = typename tag::type;
            range xs{std::array<int, 4>{1, 2, 3, 4}};
            cf::expect(sum_twice(xs) == 20, "range is single-pass");
        });
    assert(!multi_pass_assumption.ok());
    assert(multi_pass_assumption.failed() == 1);

    auto common_assumption =
        cf::check<cf::ranges::input_suite>("iterator and sentinel are same type", []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::common_range<range>, "range is not common");
        });
    assert(!common_assumption.ok());
    assert(common_assumption.failed() >= 1);

    auto lvalue_ref_assumption =
        cf::check<cf::ranges::input_suite>("dereference returns lvalue reference", []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(
                std::is_lvalue_reference_v<std::ranges::range_reference_t<range>>,
                "range reference is not an lvalue reference");
        });
    assert(!lvalue_ref_assumption.ok());
    assert(lvalue_ref_assumption.failed() >= 2);

    auto copyable_assumption =
        cf::check<cf::ranges::input_suite>("range is copy constructible", []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::copy_constructible<range>, "range is move-only");
        });
    assert(!copyable_assumption.ok());
    assert(copyable_assumption.failed() >= 2);
}
