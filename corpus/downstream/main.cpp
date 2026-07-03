#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <cassert>
#include <functional>
#include <iostream>
#include <memory>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {
void add_expected(cf::report_bundle &bundle, cf::report out, std::size_t min_failures) {
    assert(!out.ok());
    assert(out.failed() >= min_failures);
    bundle.add(std::move(out));
}

template <std::ranges::input_range range>
int sum_twice(range &xs) {
    int total = 0;
    for (auto value : xs) {
        total += static_cast<int>(value);
    }
    for (auto value : xs) {
        total += static_cast<int>(value);
    }
    return total;
}

template <class text>
const char *c_api_key(const text &value) {
    return value.c_str();
}

template <class alloc>
void allocate_one(alloc &a) {
    auto p = std::allocator_traits<alloc>::allocate(a, 1);
    std::allocator_traits<alloc>::deallocate(a, p, 1);
}

void friendly_downstream_tests() {
    std::vector<int> xs{1, 2, 3, 4};
    assert(sum_twice(xs) == 20);

    std::string key = "route";
    assert(std::string_view{c_api_key(key)} == "route");

    std::allocator<int> alloc;
    allocate_one(alloc);

    std::function<int(int)> fn = [](int x) {
        return x + 7;
    };
    auto copy = fn;
    assert(copy(3) == 10);

    std::vector<int> bytes{1, 2, 3};
    static_assert(std::ranges::contiguous_range<decltype(bytes)>);
}
}

int main() {
    friendly_downstream_tests();

    cf::report_bundle bundle;

    add_expected(
        bundle,
        cf::check<cf::ranges::input_suite>(
            "downstream algorithm passes vector but replays input range",
            []<class tag>(tag) {
                using range = typename tag::type;
                range xs{std::array<int, 4>{1, 2, 3, 4}};
                cf::expect(sum_twice(xs) == 20, "input range cannot be replayed");
            }),
        1);

    add_expected(
        bundle,
        cf::properties::has_c_str<cf::strings::string_suite>(
            "downstream c api bridge passes string but requires c_str"),
        1);

    add_expected(
        bundle,
        cf::check<cf::allocator::allocator_suite>(
            "downstream buffer passes std allocator but assumes allocation succeeds",
            []<class tag>(tag) {
                using alloc = typename tag::type;
                alloc a{};
                allocate_one(a);
            }),
        1);

    add_expected(
        bundle,
        cf::properties::copy_constructible<cf::callable::invocable_suite>(
            "downstream callback table passes std function but copies callable"),
        1);

    add_expected(
        bundle,
        cf::properties::contiguous_range<cf::container::sequence_suite>(
            "downstream byte upload passes vector but requires contiguous storage"),
        1);

    assert(bundle.cases() == 5);
    assert(bundle.failed() >= 5);

    std::cout << bundle.summary() << "\n\n";
    std::cout << bundle.to_markdown();
}
