#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <concepts>
#include <iostream>
#include <ranges>

template <std::ranges::input_range range>
int sum_once(range &xs) {
    int out = 0;
    for (auto x : xs) {
        out += x;
    }
    return out;
}

template <std::ranges::input_range range>
int buggy_sum_twice(range &xs) {
    return sum_once(xs) + sum_once(xs);
}

template <std::ranges::forward_range range>
int fixed_sum_twice(range &xs) {
    return sum_once(xs) + sum_once(xs);
}

int main() {
    auto buggy = cf::check<cf::ranges::input_suite>(
        "buggy: input range consumed twice",
        []<class tag>(tag) {
            using range = typename tag::type;
            range xs{std::array<int, 4>{1, 2, 3, 4}};
            cf::expect(buggy_sum_twice(xs) == 20, "input range is not reusable");
        });

    auto fixed_once = cf::check<cf::ranges::input_suite>(
        "fixed: input range consumed once",
        []<class tag>(tag) {
            using range = typename tag::type;
            range xs{std::array<int, 4>{1, 2, 3, 4}};
            cf::expect(sum_once(xs) == 10, "single-pass sum failed");
        });

    auto fixed_stronger = cf::check<cf::ranges::forward_suite>(
        "fixed: multi-pass algorithm requires forward_range",
        []<class tag>(tag) {
            using range = typename tag::type;
            range xs{std::array<int, 4>{1, 2, 3, 4}};
            cf::expect(fixed_sum_twice(xs) == 20, "forward range sum failed");
        });

    std::cout << buggy << "\n\n";
    std::cout << fixed_once << "\n\n";
    std::cout << fixed_stronger << '\n';
}
