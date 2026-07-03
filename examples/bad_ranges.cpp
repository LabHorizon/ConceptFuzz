#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <iostream>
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
    std::cout << cf::check<cf::ranges::input_suite>(
        "sum input ranges",
        []<class tag>(tag) {
            using range = typename tag::type;
            static_assert(std::ranges::input_range<range>);

            range xs{std::array<int, 4>{1, 2, 3, 4}};
            cf::expect(sum(xs) == 10, "sum mismatch");
        }) << "\n\n";

    std::cout << cf::check<cf::ranges::input_suite>(
        "bad assumption: input ranges are reusable",
        []<class tag>(tag) {
            using range = typename tag::type;
            range xs{std::array<int, 4>{1, 2, 3, 4}};
            cf::expect(sum_twice(xs) == 20, "single-pass range cannot be consumed twice");
        }) << "\n\n";

    std::cout << cf::check<cf::ranges::input_suite>(
        "bad assumption: end has iterator type",
        []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::common_range<range>, "iterator and sentinel differ");
        }) << "\n\n";

    std::cout << cf::check<cf::ranges::input_suite>(
        "bad assumption: dereference returns lvalue",
        []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(
                std::is_lvalue_reference_v<std::ranges::range_reference_t<range>>,
                "dereference does not return an lvalue reference");
        }) << '\n';
}
