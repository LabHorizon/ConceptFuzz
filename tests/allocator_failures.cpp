#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <memory>
#include <type_traits>

int main() {
    auto always_equal_assumption =
        cf::check<cf::allocator::allocator_suite>("allocator is always equal", []<class tag>(tag) {
            using alloc = typename tag::type;
            cf::expect(
                std::allocator_traits<alloc>::is_always_equal::value,
                "allocator has meaningful state");
        });
    assert(!always_equal_assumption.ok());
    assert(always_equal_assumption.failed() == 4);

    auto propagation_assumption =
        cf::check<cf::allocator::allocator_suite>("allocator propagates on move assignment", []<class tag>(tag) {
            using alloc = typename tag::type;
            cf::expect(
                std::allocator_traits<alloc>::propagate_on_container_move_assignment::value,
                "allocator does not propagate on move assignment");
        });
    assert(!propagation_assumption.ok());
    assert(propagation_assumption.failed() == 1);

    auto allocation_assumption =
        cf::check<cf::allocator::allocator_suite>("default allocation succeeds", []<class tag>(tag) {
            using alloc = typename tag::type;
            alloc a{};
            auto p = std::allocator_traits<alloc>::allocate(a, 1);
            std::allocator_traits<alloc>::deallocate(a, p, 1);
        });
    assert(!allocation_assumption.ok());
    assert(allocation_assumption.failed() == 1);

    cf::archetypes::allocator_counts c;
    {
        cf::archetypes::counted_allocator<int> a{c};
        auto p = std::allocator_traits<cf::archetypes::counted_allocator<int>>::allocate(a, 2);
        std::allocator_traits<cf::archetypes::counted_allocator<int>>::deallocate(a, p, 2);
    }
    assert(c.allocations == 1);
    assert(c.deallocations == 1);
    assert(c.bytes_allocated == c.bytes_deallocated);
}
