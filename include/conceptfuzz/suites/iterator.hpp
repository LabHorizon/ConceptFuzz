#pragma once

#include <conceptfuzz/archetypes/iterators.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <string_view>

namespace cf::iterator {
struct input_suite_id {
    static constexpr std::string_view name = "iterator::input_suite";
};

using input_suite = cf::suite<
    input_suite_id,
    cf::meta::typelist<
        cf::archetypes::ref_input_iterator<int>,
        cf::archetypes::value_input_iterator<int>,
        cf::archetypes::proxy_input_iterator<int>,
        cf::archetypes::throwing_increment_iterator<int>>>;

struct forward_suite_id {
    static constexpr std::string_view name = "iterator::forward_suite";
};

using forward_suite = cf::suite<
    forward_suite_id,
    cf::meta::typelist<
        cf::archetypes::ref_forward_iterator<int>,
        cf::archetypes::proxy_forward_iterator<int>>>;

struct random_access_suite_id {
    static constexpr std::string_view name = "iterator::random_access_suite";
};

using random_access_suite = cf::suite<
    random_access_suite_id,
    cf::meta::typelist<cf::archetypes::random_access_iterator<int>>>;

struct output_suite_id {
    static constexpr std::string_view name = "iterator::output_suite";
};

using output_suite = cf::suite<
    output_suite_id,
    cf::meta::typelist<cf::archetypes::counting_output_iterator<int>>>;

struct all_suite_id {
    static constexpr std::string_view name = "iterator::all_suite";
};

using all_suite = cf::suite<
    all_suite_id,
    cf::meta::concat_t<
        cf::suite_types_t<input_suite>,
        cf::suite_types_t<forward_suite>,
        cf::suite_types_t<random_access_suite>,
        cf::suite_types_t<output_suite>>>;
}
