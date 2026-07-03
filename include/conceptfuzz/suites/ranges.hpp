#pragma once

#include <conceptfuzz/archetypes/ranges.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <string_view>

namespace cf::ranges {
struct input_suite_id {
    static constexpr std::string_view name = "ranges::input_suite";
};

using input_suite = cf::suite<
    input_suite_id,
    cf::meta::typelist<
        cf::archetypes::common_input_range<>,
        cf::archetypes::non_common_input_range<>,
        cf::archetypes::value_input_range<>,
        cf::archetypes::sized_input_range<>,
        cf::archetypes::sized_non_common_input_range<>,
        cf::archetypes::move_only_input_range<>,
        cf::archetypes::single_pass_input_range<>,
        cf::archetypes::proxy_input_range<>,
        cf::archetypes::move_only_input_view<>,
        cf::archetypes::borrowed_input_view<>,
        cf::archetypes::non_borrowed_input_view<>>>;

struct forward_suite_id {
    static constexpr std::string_view name = "ranges::forward_suite";
};

using forward_suite = cf::suite<
    forward_suite_id,
    cf::meta::typelist<
        cf::archetypes::common_forward_range<>,
        cf::archetypes::non_common_forward_range<>>>;

struct sized_suite_id {
    static constexpr std::string_view name = "ranges::sized_suite";
};

using sized_suite = cf::suite<
    sized_suite_id,
    cf::meta::typelist<
        cf::archetypes::common_input_range<>,
        cf::archetypes::sized_input_range<>,
        cf::archetypes::sized_non_common_input_range<>,
        cf::archetypes::borrowed_input_view<>>>;

struct lifetime_suite_id {
    static constexpr std::string_view name = "ranges::lifetime_suite";
};

using lifetime_suite = cf::suite<
    lifetime_suite_id,
    cf::meta::typelist<
        cf::archetypes::borrowed_input_view<>,
        cf::archetypes::non_borrowed_input_view<>,
        cf::archetypes::move_only_input_view<>>>;

struct all_suite_id {
    static constexpr std::string_view name = "ranges::all_suite";
};

using all_suite = cf::suite<
    all_suite_id,
    cf::meta::concat_t<cf::suite_types_t<input_suite>, cf::suite_types_t<forward_suite>>>;
}
