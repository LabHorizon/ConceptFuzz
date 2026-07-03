#pragma once

#include <string_view>

namespace cf {
struct hint_text {
    std::string_view assumption;
    std::string_view suggestion;
};

template <class model>
struct model_hint {
    static constexpr hint_text value{
        .assumption = "",
        .suggestion = "",
    };
};

template <class model>
inline constexpr hint_text model_hint_v = model_hint<model>::value;
}
