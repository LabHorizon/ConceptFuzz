#pragma once

#include <conceptfuzz/adapters/plain.hpp>
#include <conceptfuzz/core/macros.hpp>

#include <string_view>
#include <utility>

namespace cf::adapters::catch2 {
template <class suite, class fn>
cf::report check(std::string_view name, fn &&f) {
    return cf::adapters::plain::check<suite>(name, std::forward<fn>(f));
}

template <class suite, class fn>
cf::report require(std::string_view name, fn &&f) {
    return cf::adapters::plain::require<suite>(name, std::forward<fn>(f));
}

inline void require_ok(const cf::report &out) {
    cf::adapters::plain::require_ok(out);
}
}

#define CF_CATCH2_CHECK_SUITE(suite, name, body) \
    do { \
        auto cf_report = CF_CHECK_SUITE(suite, name, body); \
        CHECK(cf_report.ok()); \
    } while (false)

#define CF_CATCH2_REQUIRE_SUITE(suite, name, body) \
    do { \
        auto cf_report = CF_CHECK_SUITE(suite, name, body); \
        INFO(cf_report.to_string()); \
        REQUIRE(cf_report.ok()); \
    } while (false)
