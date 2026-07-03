#pragma once

#include <conceptfuzz/core/runner.hpp>

#define CF_CHECK_SUITE(suite, name, body) \
    ::cf::check<suite>((name), []<class tag>(tag) body)

#define CF_CHECK_SUITE_WITH_CONFIG(suite, name, cfg, body) \
    ::cf::check<suite>((name), (cfg), []<class tag>(tag) body)

#define CF_EXPECT(...) ::cf::expect(static_cast<bool>((__VA_ARGS__)), #__VA_ARGS__)

#define CF_EXPECT_MSG(cond, msg) ::cf::expect(static_cast<bool>(cond), (msg))

#define CF_MODEL_TYPE typename tag::type

#define CF_FUZZ_RANGE(name, suite, body) CF_CHECK_SUITE(suite, name, body)

#define CF_FUZZ_VALUE(name, suite, body) CF_CHECK_SUITE(suite, name, body)

#define CF_FUZZ_CALLABLE(name, suite, body) CF_CHECK_SUITE(suite, name, body)

#define CF_FUZZ_ALLOCATOR(name, suite, body) CF_CHECK_SUITE(suite, name, body)
