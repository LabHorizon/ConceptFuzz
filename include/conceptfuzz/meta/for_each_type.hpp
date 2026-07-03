#pragma once

#include <conceptfuzz/meta/typelist.hpp>

#include <utility>

namespace cf::meta {
template <class t>
struct type_tag {
    using type = t;
};

template <class list>
struct for_each_type_impl;

template <class... ts>
struct for_each_type_impl<typelist<ts...>> {
    template <class fn>
    static constexpr decltype(auto) apply(fn &&f) {
        auto &&g = f;
        (static_cast<void>(g(type_tag<ts>{})), ...);
    }
};

template <class list, class fn>
constexpr void for_each_type(fn &&f) {
    for_each_type_impl<list>::apply(std::forward<fn>(f));
}

template <class list, class fn>
constexpr void for_each(fn &&f) {
    for_each_type<list>(std::forward<fn>(f));
}
}
