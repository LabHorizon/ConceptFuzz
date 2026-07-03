#pragma once

#include <conceptfuzz/core/report.hpp>
#include <conceptfuzz/core/runner.hpp>

#include <string_view>
#include <utility>

namespace cf::adapters::plain {
template <class suite, class fn>
report check(std::string_view name, fn &&f) {
    return cf::check<suite>(name, std::forward<fn>(f));
}

template <class suite, class fn>
report check(std::string_view name, const config &cfg, fn &&f) {
    return cf::check<suite>(name, cfg, std::forward<fn>(f));
}

inline void require_ok(const report &out) {
    if (!out.ok()) {
        throw expectation_failure(out.to_string());
    }
}

template <class suite, class fn>
report require(std::string_view name, fn &&f) {
    auto out = check<suite>(name, std::forward<fn>(f));
    require_ok(out);
    return out;
}

template <class suite, class fn>
report require(std::string_view name, const config &cfg, fn &&f) {
    auto out = check<suite>(name, cfg, std::forward<fn>(f));
    require_ok(out);
    return out;
}
}
