#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <cassert>
#include <concepts>
#include <ranges>
#include <stdexcept>

using contiguous_container = cf::archetypes::contiguous_container<int>;
using node_container = cf::archetypes::node_container<int>;
using move_only_container = cf::archetypes::move_only_container<int>;
using throwing_push_container = cf::archetypes::throwing_push_container<int>;
using counted_container = cf::archetypes::counted_container<int>;
using container_counts = cf::archetypes::container_counts;

static_assert(std::ranges::contiguous_range<contiguous_container>);
static_assert(std::ranges::sized_range<contiguous_container>);
static_assert(cf::archetypes::has_data_v<contiguous_container>);
static_assert(std::ranges::bidirectional_range<node_container>);
static_assert(!std::ranges::contiguous_range<node_container>);
static_assert(!cf::archetypes::has_data_v<node_container>);
static_assert(std::ranges::contiguous_range<move_only_container>);
static_assert(!std::copy_constructible<move_only_container>);
static_assert(std::ranges::contiguous_range<throwing_push_container>);
static_assert(cf::archetypes::has_push_back_v<throwing_push_container>);
static_assert(std::ranges::contiguous_range<counted_container>);
static_assert(cf::suite_size_v<cf::container::sequence_suite> == 5);
static_assert(cf::suite_size_v<cf::container::all_suite> == 5);
static_assert(cf::suite_size_v<cf::container::suite> == 5);

template <class container>
int sum(container &xs) {
    int out = 0;
    for (auto x : xs) {
        out += x;
    }
    return out;
}

int main() {
    int n = 0;
    cf::for_each_model<cf::container::sequence_suite>([&]<class tag>(tag) {
        using container = typename tag::type;
        static_assert(std::ranges::range<container>);
        static_assert(std::ranges::sized_range<container>);

        container xs{std::array<int, 4>{1, 2, 3, 4}};
        assert(sum(xs) == 10);
        ++n;
    });
    assert(n == 5);

    bool caught = false;
    throwing_push_container tp;
    try {
        tp.push_back(1);
    } catch (const std::runtime_error &) {
        caught = true;
    }
    assert(caught);

    throwing_push_container ok{false};
    ok.push_back(3);
    assert(ok.size() == 1);

    container_counts c;
    counted_container counted{c, std::array<int, 2>{1, 2}};
    assert(sum(counted) == 3);
    counted.push_back(4);
    assert(c.begins == 1);
    assert(c.ends == 1);
    assert(c.pushes == 1);
}
