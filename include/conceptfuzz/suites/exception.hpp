#pragma once

#include <conceptfuzz/archetypes/exceptions.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <string_view>

namespace cf::exception {
struct value_suite_id {
    static constexpr std::string_view name = "exception::value_suite";
};

using value_suite = cf::suite<
    value_suite_id,
    cf::meta::typelist<
        cf::archetypes::noexcept_value,
        cf::archetypes::throwing_copy_value,
        cf::archetypes::throwing_equality_value,
        cf::archetypes::throwing_less_value,
        cf::archetypes::counted_exception_value>>;

using all_suite = value_suite;
using suite = value_suite;
}
