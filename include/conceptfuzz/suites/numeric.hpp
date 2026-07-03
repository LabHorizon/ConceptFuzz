#pragma once

#include <conceptfuzz/archetypes/numerics.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <string_view>

namespace cf::numeric {
struct arithmetic_suite_id {
    static constexpr std::string_view name = "numeric::arithmetic_suite";
};

using arithmetic_suite = cf::suite<
    arithmetic_suite_id,
    cf::meta::typelist<
        cf::archetypes::regular_number,
        cf::archetypes::explicit_number,
        cf::archetypes::move_only_number,
        cf::archetypes::throwing_division_number,
        cf::archetypes::counted_number>>;

using all_suite = arithmetic_suite;
using suite = arithmetic_suite;
}
