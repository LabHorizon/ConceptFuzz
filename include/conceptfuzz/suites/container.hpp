#pragma once

#include <conceptfuzz/archetypes/containers.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <string_view>

namespace cf::container {
struct sequence_suite_id {
    static constexpr std::string_view name = "container::sequence_suite";
};

using sequence_suite = cf::suite<
    sequence_suite_id,
    cf::meta::typelist<
        cf::archetypes::contiguous_container<int>,
        cf::archetypes::node_container<int>,
        cf::archetypes::move_only_container<int>,
        cf::archetypes::throwing_push_container<int>,
        cf::archetypes::counted_container<int>>>;

using all_suite = sequence_suite;
using suite = sequence_suite;
}
