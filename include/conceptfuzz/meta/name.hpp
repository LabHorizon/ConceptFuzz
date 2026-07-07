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
    constexpr auto end = p.rfind(">(void)");
    if constexpr (start == std::string_view::npos || end == std::string_view::npos ||
                  end <= start + key.size()) {
        return "unknown";
    } else {
        constexpr auto begin = start + key.size();
        // MSVC renders e.g. "struct cf::archetypes::foo<int> " here; trim the
        // elaborated-type keyword and the space MSVC leaves before ">(void)"
        // so names match the gcc/clang spelling.
        std::string_view name = p.substr(begin, end - begin);
        while (!name.empty() && name.back() == ' ') {
            name.remove_suffix(1);
        }
        for (std::string_view prefix : {"struct ", "class ", "enum ", "union "}) {
            if (name.starts_with(prefix)) {
                name.remove_prefix(prefix.size());
                break;
            }
        }
        return name;
    }
#else
    return "unknown";
#endif
}
}
