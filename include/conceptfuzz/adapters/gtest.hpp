#pragma once

#include <conceptfuzz/adapters/plain.hpp>
#include <conceptfuzz/core/macros.hpp>

#include <string_view>
#include <utility>

namespace cf::adapters::gtest {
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

#define CF_GTEST_EXPECT_SUITE(suite, name, body) \
    do { \
        auto cf_report = CF_CHECK_SUITE(suite, name, body); \
        EXPECT_TRUE(cf_report.ok()) << cf_report.to_string(); \
    } while (false)

#define CF_GTEST_ASSERT_SUITE(suite, name, body) \
    do { \
        auto cf_report = CF_CHECK_SUITE(suite, name, body); \
        ASSERT_TRUE(cf_report.ok()) << cf_report.to_string(); \
    } while (false)
