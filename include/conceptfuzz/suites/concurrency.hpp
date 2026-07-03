#pragma once

#include <conceptfuzz/archetypes/concurrency.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <string_view>

namespace cf::concurrency {
struct lockable_suite_id {
    static constexpr std::string_view name = "concurrency::lockable_suite";
};

using lockable_suite = cf::suite<
    lockable_suite_id,
    cf::meta::typelist<
        cf::archetypes::regular_mutex,
        cf::archetypes::failing_try_lock_mutex,
        cf::archetypes::throwing_lock_mutex,
        cf::archetypes::throwing_unlock_mutex,
        cf::archetypes::counted_mutex>>;

using all_suite = lockable_suite;
using suite = lockable_suite;
}
