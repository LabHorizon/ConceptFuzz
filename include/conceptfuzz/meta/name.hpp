#pragma once

#include <string_view>

namespace cf::meta {
template <class t>
constexpr std::string_view type_name() {
#if defined(__clang__) || defined(__GNUC__)
    constexpr std::string_view p = __PRETTY_FUNCTION__;
    constexpr std::string_view key = "t = ";
    constexpr auto start = p.find(key);
    if constexpr (start == std::string_view::npos) {
        return "unknown";
    } else {
        constexpr auto begin = start + key.size();
        constexpr auto end = p.find_first_of(";]", begin);
        if constexpr (end == std::string_view::npos) {
            return "unknown";
        } else {
            return p.substr(begin, end - begin);
        }
    }
#elif defined(_MSC_VER)
    constexpr std::string_view p = __FUNCSIG__;
    constexpr std::string_view key = "type_name<";
    constexpr auto start = p.find(key);
    if constexpr (start == std::string_view::npos) {
        return "unknown";
    } else {
        constexpr auto begin = start + key.size();
        constexpr auto end = p.find(">(void)", begin);
        if constexpr (end == std::string_view::npos) {
            return "unknown";
        } else {
            return p.substr(begin, end - begin);
        }
    }
#else
    return "unknown";
#endif
}
}
