#pragma once

#include <conceptfuzz/archetypes/strings.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <string_view>

namespace cf::strings {
struct string_suite_id {
    static constexpr std::string_view name = "strings::string_suite";
};

using string_suite = cf::suite<
    string_suite_id,
    cf::meta::typelist<
        cf::archetypes::plain_string,
        cf::archetypes::non_null_terminated_string,
        cf::archetypes::move_only_string,
        cf::archetypes::throwing_append_string,
        cf::archetypes::counted_string>>;

using all_suite = string_suite;
using suite = string_suite;
}
