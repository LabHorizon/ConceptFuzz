#pragma once

#include <cstddef>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace cf {
struct failure {
    std::string suite;
    std::string model;
    std::string case_name;
    std::string message;
    std::string assumption;
    std::string suggestion;

    [[nodiscard]] bool has_hint() const {
        return !assumption.empty() || !suggestion.empty();
    }
};

struct report {
    std::string suite;
    std::string case_name;
    std::size_t total = 0;
    std::size_t passed = 0;
    std::vector<failure> failures;

    [[nodiscard]] bool ok() const {
        return failures.empty();
    }

    [[nodiscard]] std::size_t failed() const {
        return failures.size();
    }

    [[nodiscard]] std::string summary() const {
        std::ostringstream out;
        out << case_name << ": " << passed << "/" << total << " passed";
        return out.str();
    }

    [[nodiscard]] std::string to_string(bool hints = true) const {
        std::ostringstream out;
        out << summary();
        if (ok()) {
            return out.str();
        }

        out << '\n';
        for (const auto &item : failures) {
            out << "  " << item.model << ": " << item.message << '\n';
            if (hints && item.has_hint()) {
                if (!item.assumption.empty()) {
                    out << "    assumption: " << item.assumption << '\n';
                }
                if (!item.suggestion.empty()) {
                    out << "    try: " << item.suggestion << '\n';
                }
            }
        }
        auto text = out.str();
        if (!text.empty() && text.back() == '\n') {
            text.pop_back();
        }
        return text;
    }
};

class expectation_failure : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

inline void expect(bool cond, std::string_view message = "expectation failed") {
    if (!cond) {
        throw expectation_failure(std::string(message));
    }
}

inline std::ostream &operator<<(std::ostream &out, const report &result) {
    out << result.to_string();
    return out;
}
}
