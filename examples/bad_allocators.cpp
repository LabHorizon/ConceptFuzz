#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>
#include <memory>
#include <type_traits>
#include <vector>

int main() {
    std::cout << cf::check<cf::allocator::allocator_suite>(
        "bad assumption: allocators are always equal",
        []<class tag>(tag) {
            using alloc = typename tag::type;
            cf::expect(
                std::allocator_traits<alloc>::is_always_equal::value,
                "allocator has meaningful state");
        }) << "\n\n";

    std::cout << cf::check<cf::allocator::allocator_suite>(
        "bad assumption: allocators propagate on move assignment",
        []<class tag>(tag) {
            using alloc = typename tag::type;
            cf::expect(
                std::allocator_traits<alloc>::propagate_on_container_move_assignment::value,
                "allocator does not propagate on move assignment");
        }) << "\n\n";

    std::cout << cf::check<cf::allocator::allocator_suite>(
        "bad assumption: default allocation succeeds",
        []<class tag>(tag) {
            using alloc = typename tag::type;
            alloc a{};
            auto p = std::allocator_traits<alloc>::allocate(a, 1);
            std::allocator_traits<alloc>::deallocate(a, p, 1);
        }) << "\n\n";

    cf::archetypes::allocator_counts c;
    {
        std::vector<int, cf::archetypes::counted_allocator<int>> xs{
            cf::archetypes::counted_allocator<int>{c}};
        xs.reserve(3);
        xs.push_back(1);
        xs.push_back(2);
        xs.push_back(3);
    }

    std::cout << "counted_allocator allocations: " << c.allocations << '\n';
    std::cout << "counted_allocator deallocations: " << c.deallocations << '\n';
    std::cout << "counted_allocator bytes allocated: " << c.bytes_allocated << '\n';
    std::cout << "counted_allocator bytes deallocated: " << c.bytes_deallocated << '\n';
}
