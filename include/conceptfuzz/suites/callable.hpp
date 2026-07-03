#pragma once

#include <conceptfuzz/archetypes/callables.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <string_view>

namespace cf::callable {
struct invocable_suite_id {
    static constexpr std::string_view name = "callable::invocable_suite";
};

using invocable_suite = cf::suite<
    invocable_suite_id,
    cf::meta::typelist<
        cf::archetypes::regular_callable,
        cf::archetypes::move_only_callable,
        cf::archetypes::mutable_callable,
        cf::archetypes::lvalue_only_callable,
        cf::archetypes::throwing_callable,
        cf::archetypes::counted_callable>>;

using callable_suite = invocable_suite;
using all_suite = invocable_suite;
using suite = invocable_suite;
}
