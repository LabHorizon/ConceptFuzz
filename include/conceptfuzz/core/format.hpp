#pragma once

#include <conceptfuzz/core/report.hpp>

#include <iomanip>
#include <sstream>
#include <string>
#include <string_view>

namespace cf {
enum class report_format {
    text,
    markdown,
    json,
    junit,
};

inline std::string escape_json(std::string_view text) {
    std::ostringstream out;
    for (const char c : text) {
        const auto ch = static_cast<unsigned char>(c);
        switch (ch) {
        case '"':
            out << "\\\"";
            break;
        case '\\':
            out << "\\\\";
            break;
        case '\b':
            out << "\\b";
            break;
        case '\f':
            out << "\\f";
            break;
        case '\n':
            out << "\\n";
            break;
        case '\r':
            out << "\\r";
            break;
        case '\t':
            out << "\\t";
            break;
        default:
            if (ch < 0x20) {
                out << "\\u" << std::hex << std::setw(4) << std::setfill('0') << static_cast<int>(ch);
            } else {
                out << static_cast<char>(ch);
            }
            break;
        }
    }
    return out.str();
}

inline std::string escape_xml(std::string_view text) {
    std::string out;
    for (char ch : text) {
        switch (ch) {
        case '&':
            out += "&amp;";
            break;
        case '<':
            out += "&lt;";
            break;
        case '>':
            out += "&gt;";
            break;
        case '"':
            out += "&quot;";
            break;
        case '\'':
            out += "&apos;";
            break;
        default:
            out += ch;
            break;
        }
    }
    return out;
}

inline std::string to_markdown(const report &out) {
    std::ostringstream text;
    text << "## " << out.case_name << '\n';
    text << '\n';
    text << "- suite: `" << out.suite << "`\n";
    text << "- result: " << out.passed << "/" << out.total << " passed\n";
    text << "- failures: " << out.failed() << "\n";

    if (out.ok()) {
        return text.str();
    }

    text << "\n";
    text << "| Model | Message | Hidden Assumption | Suggested Fix |\n";
    text << "|---|---|---|---|\n";
    for (const auto &item : out.failures) {
        text << "| `" << item.model << "` | " << item.message << " | ";
        text << item.assumption << " | " << item.suggestion << " |\n";
    }
    return text.str();
}

inline std::string to_json(const report &out) {
    std::ostringstream text;
    text << "{";
    text << "\"suite\":\"" << escape_json(out.suite) << "\",";
    text << "\"case\":\"" << escape_json(out.case_name) << "\",";
    text << "\"total\":" << out.total << ",";
    text << "\"passed\":" << out.passed << ",";
    text << "\"failed\":" << out.failed() << ",";
    text << "\"ok\":" << (out.ok() ? "true" : "false") << ",";
    text << "\"failures\":[";
    for (std::size_t i = 0; i < out.failures.size(); ++i) {
        const auto &item = out.failures[i];
        if (i != 0) {
            text << ",";
        }
        text << "{";
        text << "\"suite\":\"" << escape_json(item.suite) << "\",";
        text << "\"model\":\"" << escape_json(item.model) << "\",";
        text << "\"case\":\"" << escape_json(item.case_name) << "\",";
        text << "\"message\":\"" << escape_json(item.message) << "\",";
        text << "\"assumption\":\"" << escape_json(item.assumption) << "\",";
        text << "\"suggestion\":\"" << escape_json(item.suggestion) << "\"";
        text << "}";
    }
    text << "]}";
    return text.str();
}

inline std::string to_junit(const report &out, std::string_view classname = "conceptfuzz") {
    std::ostringstream text;
    text << "<testsuite name=\"" << escape_xml(out.suite) << "\"";
    text << " tests=\"" << out.total << "\"";
    text << " failures=\"" << out.failed() << "\">";

    if (out.ok()) {
        text << "<testcase classname=\"" << escape_xml(classname) << "\"";
        text << " name=\"" << escape_xml(out.case_name) << "\"/>";
    } else {
        for (const auto &item : out.failures) {
            text << "<testcase classname=\"" << escape_xml(classname) << "\"";
            text << " name=\"" << escape_xml(item.model) << "\">";
            text << "<failure message=\"" << escape_xml(item.message) << "\">";
            text << escape_xml(item.assumption);
            if (!item.suggestion.empty()) {
                text << "\ntry: " << escape_xml(item.suggestion);
            }
            text << "</failure>";
            text << "</testcase>";
        }
    }

    text << "</testsuite>";
    return text.str();
}

inline std::string format_report(const report &out, report_format fmt) {
    switch (fmt) {
    case report_format::text:
        return out.to_string();
    case report_format::markdown:
        return to_markdown(out);
    case report_format::json:
        return to_json(out);
    case report_format::junit:
        return to_junit(out);
    }
    return out.to_string();
}
}
