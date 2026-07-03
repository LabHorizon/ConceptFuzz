#pragma once

#include <conceptfuzz/core/config.hpp>
#include <conceptfuzz/core/hint.hpp>
#include <conceptfuzz/core/report.hpp>
#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/name.hpp>

#include <exception>
#include <string>
#include <string_view>
#include <utility>

namespace cf {
struct runner;

namespace detail {
template <class model>
failure make_failure(const report &out, std::string_view message) {
    constexpr auto hint = model_hint_v<model>;
    return failure{
        .suite = out.suite,
        .model = std::string(meta::type_name<model>()),
        .case_name = out.case_name,
        .message = std::string(message),
        .assumption = std::string(hint.assumption),
        .suggestion = std::string(hint.suggestion),
    };
}
}

template <class suite, class fn>
report check(std::string_view case_name, const config &cfg, fn &&f) {
    report out{
        .suite = std::string(suite::name),
        .case_name = std::string(case_name),
    };

    auto &&g = f;
    bool stop = false;
    for_each_model<suite>([&]<class tag>(tag model_tag) {
        if (stop) {
            return;
        }

        using model = typename tag::type;
        ++out.total;
        try {
            g(model_tag);
            ++out.passed;
        } catch (const expectation_failure &ex) {
            out.failures.push_back(detail::make_failure<model>(out, ex.what()));
        } catch (const std::exception &ex) {
            out.failures.push_back(detail::make_failure<model>(out, ex.what()));
        } catch (...) {
            out.failures.push_back(detail::make_failure<model>(out, "unknown exception"));
        }

        if (!out.failures.empty() && cfg.stop_on_first_failure && !cfg.exhaustive) {
            stop = true;
        }
    });

    return out;
}

template <class suite, class fn>
report check(std::string_view case_name, fn &&f) {
    return check<suite>(case_name, config{.exhaustive = true, .stop_on_first_failure = false}, std::forward<fn>(f));
}
}
