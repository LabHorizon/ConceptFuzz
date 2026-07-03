#pragma once

#include <conceptfuzz/core/report.hpp>

#include <cstddef>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace cf {
struct report_stats {
    std::size_t cases = 0;
    std::size_t total = 0;
    std::size_t passed = 0;
    std::size_t failed = 0;

    [[nodiscard]] bool ok() const noexcept {
        return failed == 0;
    }

    [[nodiscard]] double pass_rate() const noexcept {
        if (total == 0) {
            return 1.0;
        }
        return static_cast<double>(passed) / static_cast<double>(total);
    }

    [[nodiscard]] double fail_rate() const noexcept {
        if (total == 0) {
            return 0.0;
        }
        return static_cast<double>(failed) / static_cast<double>(total);
    }
};

struct failure_group {
    std::string key;
    std::size_t count = 0;

    friend bool operator==(const failure_group &, const failure_group &) = default;
};

inline report_stats summarize(const report &out) {
    return report_stats{
        .cases = 1,
        .total = out.total,
        .passed = out.passed,
        .failed = out.failed(),
    };
}

inline report_stats summarize(const std::vector<report> &reports) {
    report_stats stats{};
    stats.cases = reports.size();
    for (const auto &out : reports) {
        stats.total += out.total;
        stats.passed += out.passed;
        stats.failed += out.failed();
    }
    return stats;
}

inline std::vector<std::string> failed_models(const report &out) {
    std::vector<std::string> models;
    models.reserve(out.failures.size());
    for (const auto &item : out.failures) {
        models.push_back(item.model);
    }
    return models;
}

inline std::vector<std::string> failure_messages(const report &out) {
    std::vector<std::string> messages;
    messages.reserve(out.failures.size());
    for (const auto &item : out.failures) {
        messages.push_back(item.message);
    }
    return messages;
}

inline std::size_t count_failures_for_model(const report &out, std::string_view model) {
    std::size_t n = 0;
    for (const auto &item : out.failures) {
        if (item.model.find(model) != std::string::npos) {
            ++n;
        }
    }
    return n;
}

inline std::size_t count_failures_with_message(const report &out, std::string_view message) {
    std::size_t n = 0;
    for (const auto &item : out.failures) {
        if (item.message.find(message) != std::string::npos) {
            ++n;
        }
    }
    return n;
}

inline bool contains_failure(
    const report &out,
    std::string_view model,
    std::string_view message = {}) {
    for (const auto &item : out.failures) {
        const bool model_matches = model.empty() || item.model.find(model) != std::string::npos;
        const bool message_matches = message.empty() || item.message.find(message) != std::string::npos;
        if (model_matches && message_matches) {
            return true;
        }
    }
    return false;
}

inline void add_group(std::vector<failure_group> &groups, std::string_view key) {
    for (auto &group : groups) {
        if (group.key == key) {
            ++group.count;
            return;
        }
    }
    groups.push_back(failure_group{.key = std::string(key), .count = 1});
}

inline std::vector<failure_group> group_failures_by_model(const report &out) {
    std::vector<failure_group> groups;
    for (const auto &item : out.failures) {
        add_group(groups, item.model);
    }
    return groups;
}

inline std::vector<failure_group> group_failures_by_message(const report &out) {
    std::vector<failure_group> groups;
    for (const auto &item : out.failures) {
        add_group(groups, item.message);
    }
    return groups;
}

class report_bundle {
public:
    report_bundle() = default;
    explicit report_bundle(std::vector<report> reports) : reports_(std::move(reports)) {}

    void add(report out) {
        reports_.push_back(std::move(out));
    }

    [[nodiscard]] const std::vector<report> &reports() const noexcept {
        return reports_;
    }

    [[nodiscard]] bool ok() const noexcept {
        for (const auto &out : reports_) {
            if (!out.ok()) {
                return false;
            }
        }
        return true;
    }

    [[nodiscard]] std::size_t cases() const noexcept {
        return reports_.size();
    }

    [[nodiscard]] std::size_t total() const noexcept {
        return summarize(reports_).total;
    }

    [[nodiscard]] std::size_t passed() const noexcept {
        return summarize(reports_).passed;
    }

    [[nodiscard]] std::size_t failed() const noexcept {
        return summarize(reports_).failed;
    }

    [[nodiscard]] report_stats stats() const {
        return summarize(reports_);
    }

    [[nodiscard]] std::string summary() const {
        const auto s = stats();
        std::ostringstream out;
        out << s.cases << " cases, " << s.passed << "/" << s.total << " models passed";
        if (s.failed != 0) {
            out << ", " << s.failed << " failures";
        }
        return out.str();
    }

    [[nodiscard]] std::string to_markdown() const {
        std::ostringstream out;
        const auto s = stats();
        out << "# ConceptFuzz++ Report Bundle\n\n";
        out << "- cases: " << s.cases << '\n';
        out << "- result: " << s.passed << "/" << s.total << " models passed\n";
        out << "- failures: " << s.failed << "\n\n";
        out << "| Case | Suite | Passed | Failed |\n";
        out << "|---|---|---:|---:|\n";
        for (const auto &item : reports_) {
            out << "| " << item.case_name << " | `" << item.suite << "` | ";
            out << item.passed << "/" << item.total << " | " << item.failed() << " |\n";
        }
        return out.str();
    }

private:
    std::vector<report> reports_{};
};
}
