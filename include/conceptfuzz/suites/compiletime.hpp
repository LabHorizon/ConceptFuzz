#pragma once

#include <conceptfuzz/archetypes/compiletime.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <string_view>

namespace cf::compiletime {
struct value_suite_id {
    static constexpr std::string_view name = "compiletime::value_suite";
};

using value_suite = cf::suite<
    value_suite_id,
    cf::meta::typelist<
        cf::archetypes::constexpr_value,
        cf::archetypes::runtime_constructed_value,
        cf::archetypes::non_literal_value>>;

using all_suite = value_suite;
using suite = value_suite;
}
