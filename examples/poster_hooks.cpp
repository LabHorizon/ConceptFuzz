#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <cassert>
#include <concepts>
#include <functional>
#include <iostream>
#include <iterator>
#include <memory>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace {
void add_expected(cf::report_bundle &bundle, cf::report out, std::size_t min_failures) {
    assert(!out.ok());
    assert(out.failed() >= min_failures);
    bundle.add(std::move(out));
}

template <std::ranges::input_range rng>
int replay_checksum(rng &xs) {
    int out = 0;
    for (auto value : xs) {
        out += static_cast<int>(value);
    }
    for (auto value : xs) {
        out += static_cast<int>(value);
    }
    return out;
}

template <class buf>
auto raw_payload(buf &xs) {
    return std::ranges::data(xs);
}

template <class text>
std::string_view c_key(const text &value) {
    return std::string_view(value.c_str());
}

template <class fn>
int copy_and_dispatch(fn callback, int value) {
    auto saved = callback;
    return saved(value);
}

template <class alloc>
void allocate_packet(alloc &a) {
    auto p = std::allocator_traits<alloc>::allocate(a, 1);
    std::allocator_traits<alloc>::deallocate(a, p, 1);
}

void ordinary_tests_pass() {
    std::vector<int> stream{1, 2, 3, 4};
    assert(replay_checksum(stream) == 20);

    std::vector<int> bytes{7, 8, 9};
    assert(raw_payload(bytes)[0] == 7);

    std::vector<bool> flags{true, false};
    assert(flags[0]);

    std::string route = "route";
    assert(c_key(route) == "route");

    std::string_view literal_view = "literal";
    assert(*literal_view.begin() == 'l');

    std::function<int(int)> callback = [](int value) {
        return value + 1;
    };
    assert(copy_and_dispatch(callback, 4) == 5);

    std::allocator<int> alloc;
    allocate_packet(alloc);

    static_assert(std::contiguous_iterator<int *>);
    static_assert(std::is_lvalue_reference_v<std::iter_reference_t<std::vector<int>::iterator>>);

    auto writable = std::back_inserter(bytes);
    *writable++ = 10;
    assert(bytes.back() == 10);
}
}

int main() {
    ordinary_tests_pass();

    cf::report_bundle bundle;

    add_expected(
        bundle,
        cf::check<cf::ranges::input_suite>(
            "poster hook: vector fuzz passes, single-pass stream fails replay",
            []<class tag>(tag) {
                using rng = typename tag::type;
                rng xs{std::array<int, 4>{1, 2, 3, 4}};
                cf::expect(replay_checksum(xs) == 20, "input range cannot be replayed");
            }),
        1);

    add_expected(
        bundle,
        cf::properties::contiguous_range<cf::container::sequence_suite>(
            "poster hook: vector buffer passes, node sequence breaks raw upload"),
        1);

    add_expected(
        bundle,
        cf::properties::has_c_str<cf::strings::string_suite>(
            "poster hook: std string passes, non null terminated text breaks c api"),
        1);

    add_expected(
        bundle,
        cf::properties::copy_constructible<cf::callable::invocable_suite>(
            "poster hook: std function passes, move-only callback breaks registry"),
        1);

    add_expected(
        bundle,
        cf::check<cf::allocator::allocator_suite>(
            "poster hook: std allocator passes, allocation failure breaks cache",
            []<class tag>(tag) {
                using alloc = typename tag::type;
                alloc a{};
                allocate_packet(a);
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::iterator::random_access_suite>(
            "poster hook: pointer tests pass, random-access iterator is not contiguous",
            []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(std::contiguous_iterator<it>, "random-access iterator is not contiguous");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::iterator::forward_suite>(
            "poster hook: vector<bool>-style proxy reference breaks address-taking",
            []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(
                    std::is_lvalue_reference_v<std::iter_reference_t<it>>,
                    "iterator dereference is not a real lvalue reference");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::ranges::lifetime_suite>(
            "poster hook: string_view literal passes, non-borrowed temporary dangles",
            []<class tag>(tag) {
                using rng = typename tag::type;
                cf::expect(std::ranges::borrowed_range<rng>, "iterator from temporary can dangle");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::iterator::output_suite>(
            "poster hook: vector iterator passes, output iterator cannot be read",
            []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(std::input_iterator<it>, "output iterator is not readable");
            }),
        1);

    assert(bundle.cases() == 9);
    assert(bundle.failed() >= 9);

    std::cout << "ordinary STL/value-style tests passed\n\n";
    std::cout << bundle.summary() << "\n\n";
    std::cout << bundle.to_markdown();
}
