#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <memory>
#include <type_traits>
#include <vector>

using regular_allocator = cf::archetypes::regular_allocator<int>;
using stateful_allocator = cf::archetypes::stateful_allocator<int>;
using non_propagating_allocator = cf::archetypes::non_propagating_allocator<int>;
using throwing_allocator = cf::archetypes::throwing_allocator<int>;
using counted_allocator = cf::archetypes::counted_allocator<int>;
using allocator_counts = cf::archetypes::allocator_counts;

static_assert(std::same_as<typename std::allocator_traits<regular_allocator>::value_type, int>);
static_assert(std::allocator_traits<regular_allocator>::is_always_equal::value);
static_assert(std::allocator_traits<regular_allocator>::propagate_on_container_move_assignment::value);
static_assert(!std::allocator_traits<stateful_allocator>::is_always_equal::value);
static_assert(std::allocator_traits<stateful_allocator>::propagate_on_container_move_assignment::value);
static_assert(!std::allocator_traits<non_propagating_allocator>::is_always_equal::value);
static_assert(!std::allocator_traits<non_propagating_allocator>::propagate_on_container_copy_assignment::value);
static_assert(!std::allocator_traits<non_propagating_allocator>::propagate_on_container_move_assignment::value);
static_assert(!std::allocator_traits<non_propagating_allocator>::propagate_on_container_swap::value);
static_assert(!std::allocator_traits<throwing_allocator>::is_always_equal::value);
static_assert(std::allocator_traits<throwing_allocator>::propagate_on_container_move_assignment::value);
static_assert(!std::allocator_traits<counted_allocator>::is_always_equal::value);
static_assert(std::allocator_traits<counted_allocator>::propagate_on_container_move_assignment::value);
static_assert(cf::suite_size_v<cf::allocator::allocator_suite> == 5);
static_assert(cf::suite_size_v<cf::allocator::all_suite> == 5);
static_assert(cf::suite_size_v<cf::allocator::suite> == 5);

template <class alloc>
void allocate_one(alloc &a) {
    auto p = std::allocator_traits<alloc>::allocate(a, 1);
    std::allocator_traits<alloc>::deallocate(a, p, 1);
}

int main() {
    int n = 0;
    cf::for_each_model<cf::allocator::allocator_suite>([&]<class tag>(tag) {
        using alloc = typename tag::type;
        static_assert(std::same_as<typename std::allocator_traits<alloc>::value_type, int>);

        alloc a{};
        std::vector<int, alloc> xs(a);
        assert(xs.empty());
        ++n;
    });
    assert(n == 5);

    regular_allocator ra;
    allocate_one(ra);

    stateful_allocator sa{7};
    stateful_allocator sb{9};
    assert(sa != sb);
    std::vector<int, stateful_allocator> ys(sa);
    ys.push_back(3);
    assert(ys.get_allocator().id() == 7);

    non_propagating_allocator na{4};
    non_propagating_allocator nb{5};
    assert(na != nb);

    throwing_allocator ta{false};
    allocate_one(ta);

    throwing_allocator tb;
    bool caught = false;
    try {
        allocate_one(tb);
    } catch (const std::bad_alloc &) {
        caught = true;
    }
    assert(caught);

    allocator_counts c;
    {
        std::vector<int, counted_allocator> zs(counted_allocator{c});
        zs.reserve(3);
        zs.push_back(1);
        zs.push_back(2);
        zs.push_back(3);
        assert(c.allocations == 1);
        assert(c.bytes_allocated >= 3 * sizeof(int));
        assert(c.deallocations == 0);
    }
    assert(c.allocations == 1);
    assert(c.deallocations == 1);
    assert(c.bytes_allocated == c.bytes_deallocated);
}
