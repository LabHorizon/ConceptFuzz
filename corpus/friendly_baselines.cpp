#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <cassert>
#include <concepts>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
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
int replay_sum(range &xs) {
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
std::size_t append_metric_label(text value) {
    value.append(":ok");
    return value.size();
}

template <class number>
number ratio(number lhs, number rhs) {
    return lhs / rhs;
}

template <class alloc>
void reserve_one(alloc &a) {
    auto p = std::allocator_traits<alloc>::allocate(a, 1);
    std::allocator_traits<alloc>::deallocate(a, p, 1);
}

template <class mutex>
bool optimistic_flush(mutex &m) {
    if (!m.try_lock()) {
        return false;
    }
    m.unlock();
    return true;
}

void run_friendly_baselines() {
    std::vector<int> xs{1, 2, 3, 4};
    assert(replay_sum(xs) == 20);

    std::string label = "metric";
    assert(append_metric_label(label) == 9);

    assert(ratio(10, 2) == 5);

    std::allocator<int> alloc;
    reserve_one(alloc);

    std::mutex m;
    assert(optimistic_flush(m));

    std::vector<int> bytes{1, 2, 3};
    static_assert(std::ranges::contiguous_range<decltype(bytes)>);
    assert(std::ranges::data(bytes) != nullptr);

    std::function<int(int)> fn = [](int x) {
        return x + 1;
    };
    auto copy = fn;
    assert(copy(4) == 5);

    int value{};
    assert(value == 0);
}
}

int main() {
    run_friendly_baselines();

    cf::report_bundle bundle;

    add_expected(
        bundle,
        cf::check<cf::ranges::input_suite>(
            "friendly replay sum passes vector but assumes multi-pass input",
            []<class tag>(tag) {
                using range = typename tag::type;
                range xs{std::array<int, 4>{1, 2, 3, 4}};
                cf::expect(replay_sum(xs) == 20, "input range cannot be replayed");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::strings::string_suite>(
            "friendly label append passes string but assumes append succeeds",
            []<class tag>(tag) {
                using text = typename tag::type;
                text value{std::string_view{"metric"}};
                (void)append_metric_label(std::move(value));
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::numeric::arithmetic_suite>(
            "friendly ratio passes int but assumes wrapped division succeeds",
            []<class tag>(tag) {
                using number = typename tag::type;
                (void)ratio(number{10}, number{2});
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::allocator::allocator_suite>(
            "friendly reserve passes std allocator but assumes allocation succeeds",
            []<class tag>(tag) {
                using alloc = typename tag::type;
                alloc a{};
                reserve_one(a);
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::concurrency::lockable_suite>(
            "friendly optimistic flush passes std mutex but assumes try_lock succeeds",
            []<class tag>(tag) {
                using mutex = typename tag::type;
                mutex m;
                cf::expect(optimistic_flush(m), "try_lock reported contention");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::container::sequence_suite>(
            "friendly upload passes vector but assumes contiguous sequence storage",
            []<class tag>(tag) {
                using container = typename tag::type;
                cf::expect(std::ranges::contiguous_range<container>, "container is not contiguous");
                cf::expect(cf::archetypes::has_data_v<container>, "container does not expose data");
            }),
        1);

    add_expected(
        bundle,
        cf::properties::copy_constructible<cf::callable::invocable_suite>(
            "friendly callback queue passes std function but assumes callable copy"),
        1);

    add_expected(
        bundle,
        cf::properties::default_initializable<cf::regular::value_suite>(
            "friendly zero value passes int but assumes default construction"),
        1);

    assert(bundle.cases() == 8);
    assert(bundle.failed() >= 8);

    std::cout << bundle.summary() << "\n\n";
    std::cout << bundle.to_markdown();
}
