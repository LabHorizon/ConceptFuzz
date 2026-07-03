#pragma once

#include <conceptfuzz/archetypes/allocators.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <string_view>

namespace cf::allocator {
struct allocator_suite_id {
    static constexpr std::string_view name = "allocator::allocator_suite";
};

using allocator_suite = cf::suite<
    allocator_suite_id,
    cf::meta::typelist<
        cf::archetypes::regular_allocator<int>,
        cf::archetypes::stateful_allocator<int>,
        cf::archetypes::non_propagating_allocator<int>,
        cf::archetypes::throwing_allocator<int>,
        cf::archetypes::counted_allocator<int>>>;

using all_suite = allocator_suite;
using suite = allocator_suite;
}
