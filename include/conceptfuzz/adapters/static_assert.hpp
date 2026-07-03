#pragma once

#include <conceptfuzz/core/suite.hpp>
#include <conceptfuzz/meta/typelist.hpp>

#include <cstddef>
#include <type_traits>

namespace cf::adapters::static_asserts {
template <class suite, template <class> class pred>
struct all_models;

template <class id, class... models, template <class> class pred>
struct all_models<cf::suite<id, cf::meta::typelist<models...>>, pred>
    : std::bool_constant<(pred<models>::value && ...)> {};

template <class suite, template <class> class pred>
inline constexpr bool all_models_v = all_models<suite, pred>::value;

template <class suite, template <class> class pred>
struct any_model;

template <class id, class... models, template <class> class pred>
struct any_model<cf::suite<id, cf::meta::typelist<models...>>, pred>
    : std::bool_constant<(pred<models>::value || ...)> {};

template <class suite, template <class> class pred>
inline constexpr bool any_model_v = any_model<suite, pred>::value;

template <class suite, template <class> class pred>
struct failing_models;

template <class id, class... models, template <class> class pred>
struct failing_models<cf::suite<id, cf::meta::typelist<models...>>, pred> {
    using type = cf::meta::typelist<models...>;
    static constexpr std::size_t value = (std::size_t{0} + ... + (pred<models>::value ? 0u : 1u));
};

template <class suite, template <class> class pred>
inline constexpr std::size_t failing_models_v = failing_models<suite, pred>::value;

template <class suite, template <class> class pred>
struct passing_models;

template <class id, class... models, template <class> class pred>
struct passing_models<cf::suite<id, cf::meta::typelist<models...>>, pred> {
    static constexpr std::size_t value = (std::size_t{0} + ... + (pred<models>::value ? 1u : 0u));
};

template <class suite, template <class> class pred>
inline constexpr std::size_t passing_models_v = passing_models<suite, pred>::value;
}

#define CF_STATIC_ASSERT_SUITE(suite, pred) \
    static_assert(::cf::adapters::static_asserts::all_models_v<suite, pred>, "ConceptFuzz++ suite predicate failed")

#define CF_STATIC_ASSERT_ANY(suite, pred) \
    static_assert(::cf::adapters::static_asserts::any_model_v<suite, pred>, "ConceptFuzz++ no suite model matched predicate")
