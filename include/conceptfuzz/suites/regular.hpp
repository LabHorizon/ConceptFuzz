#pragma once

#include <conceptfuzz/archetypes/values.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <string_view>

namespace cf::regular {
struct value_suite_id {
    static constexpr std::string_view name = "regular::value_suite";
};

using value_suite = cf::suite<
    value_suite_id,
    cf::meta::typelist<
        cf::archetypes::regular_value,
        cf::archetypes::move_only_value,
        cf::archetypes::no_default_value,
        cf::archetypes::explicit_value,
        cf::archetypes::throwing_move_value,
        cf::archetypes::counted_copy_value>>;

using boundary_suite = value_suite;
}
