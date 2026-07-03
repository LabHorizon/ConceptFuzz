#pragma once

#include <conceptfuzz/meta/for_each_type.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <cstddef>
#include <string_view>
#include <utility>

namespace cf {
struct suite_tag;

template <class id, class list>
struct suite {
    using id_type = id;
    using types = list;

    static constexpr std::string_view name = id::name;
    static constexpr std::size_t size = meta::list_size_v<types>;
};

template <class suite>
using suite_types_t = typename suite::types;

template <class suite>
inline constexpr std::size_t suite_size_v = meta::list_size_v<suite_types_t<suite>>;

template <class suite, class fn>
constexpr void for_each_model(fn &&f) {
    meta::for_each_type<suite_types_t<suite>>(std::forward<fn>(f));
}
}
