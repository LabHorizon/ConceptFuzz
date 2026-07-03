#pragma once

#include <conceptfuzz/core/hint.hpp>

#include <concepts>
#include <type_traits>

namespace cf::archetypes {
template <class t>
struct is_literal_model : std::false_type {};

template <class t>
inline constexpr bool is_literal_model_v = is_literal_model<t>::value;

class constexpr_value {
public:
    constexpr constexpr_value() = default;
    explicit constexpr constexpr_value(int value) : value_(value) {}

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const constexpr_value &, const constexpr_value &) = default;

private:
    int value_ = 0;
};

class runtime_constructed_value {
public:
    runtime_constructed_value() noexcept : value_(0) {}
    explicit runtime_constructed_value(int value) noexcept : value_(value) {}

    [[nodiscard]] int value() const noexcept {
        return value_;
    }

    operator int() const noexcept {
        return value_;
    }

    friend bool operator==(
        const runtime_constructed_value &lhs,
        const runtime_constructed_value &rhs) {
        return lhs.value_ == rhs.value_;
    }

private:
    int value_ = 0;
};

class non_literal_value {
public:
    non_literal_value() = default;
    explicit non_literal_value(int value) : value_(value) {}
    virtual ~non_literal_value() = default;

    [[nodiscard]] int value() const noexcept {
        return value_;
    }

    operator int() const noexcept {
        return value_;
    }

    friend bool operator==(const non_literal_value &lhs, const non_literal_value &rhs) {
        return lhs.value_ == rhs.value_;
    }

private:
    int value_ = 0;
};

template <>
struct is_literal_model<constexpr_value> : std::true_type {};

static_assert(std::regular<constexpr_value>);
static_assert(std::regular<runtime_constructed_value>);
static_assert(std::regular<non_literal_value>);
static_assert(is_literal_model_v<constexpr_value>);
static_assert(!is_literal_model_v<runtime_constructed_value>);
static_assert(!is_literal_model_v<non_literal_value>);
}

namespace cf {
template <>
struct model_hint<archetypes::constexpr_value> {
    static constexpr hint_text value{
        .assumption = "friendly literal value usable during constant evaluation",
        .suggestion = "if only this model fails, inspect compile-time logic before tightening concepts",
    };
};

template <>
struct model_hint<archetypes::runtime_constructed_value> {
    static constexpr hint_text value{
        .assumption = "value is regular but not literal because construction is runtime-only",
        .suggestion = "separate regular runtime values from APIs that require literal or constexpr construction",
    };
};

template <>
struct model_hint<archetypes::non_literal_value> {
    static constexpr hint_text value{
        .assumption = "value is regular but not literal due to runtime object semantics",
        .suggestion = "do not require literal types unless constant evaluation is part of the contract",
    };
};
}
