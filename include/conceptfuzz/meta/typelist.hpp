#pragma once

#include <cstddef>
#include <type_traits>

namespace cf::meta {
template <class... ts>
struct typelist {
    using type = typelist;
    static constexpr std::size_t size = sizeof...(ts);
    static constexpr bool empty = sizeof...(ts) == 0;
};

template <class list>
struct list_size;

template <class... ts>
struct list_size<typelist<ts...>> : std::integral_constant<std::size_t, sizeof...(ts)> {};

template <class list>
inline constexpr std::size_t list_size_v = list_size<list>::value;

template <class list>
struct list_empty : std::bool_constant<list_size_v<list> == 0> {};

template <class list>
inline constexpr bool list_empty_v = list_empty<list>::value;

template <class list>
struct front;

template <class t, class... ts>
struct front<typelist<t, ts...>> {
    using type = t;
};

template <class list>
using front_t = typename front<list>::type;

template <std::size_t i, class list>
struct at;

template <class t, class... ts>
struct at<0, typelist<t, ts...>> {
    using type = t;
};

template <std::size_t i, class t, class... ts>
struct at<i, typelist<t, ts...>> : at<i - 1, typelist<ts...>> {};

template <std::size_t i, class list>
using at_t = typename at<i, list>::type;

template <class list, class t>
struct push_front;

template <class... ts, class t>
struct push_front<typelist<ts...>, t> {
    using type = typelist<t, ts...>;
};

template <class list, class t>
using push_front_t = typename push_front<list, t>::type;

template <class list, class t>
struct push_back;

template <class... ts, class t>
struct push_back<typelist<ts...>, t> {
    using type = typelist<ts..., t>;
};

template <class list, class t>
using push_back_t = typename push_back<list, t>::type;

template <class... lists>
struct concat;

template <>
struct concat<> {
    using type = typelist<>;
};

template <class... ts>
struct concat<typelist<ts...>> {
    using type = typelist<ts...>;
};

template <class... as, class... bs, class... rest>
struct concat<typelist<as...>, typelist<bs...>, rest...>
    : concat<typelist<as..., bs...>, rest...> {};

template <class... lists>
using concat_t = typename concat<lists...>::type;

template <class list, class t>
struct contains;

template <class t, class... ts>
struct contains<typelist<ts...>, t> : std::bool_constant<(std::is_same_v<t, ts> || ...)> {};

template <class list, class t>
inline constexpr bool contains_v = contains<list, t>::value;
}
