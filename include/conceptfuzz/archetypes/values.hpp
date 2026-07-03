#pragma once

#include <conceptfuzz/core/hint.hpp>

#include <concepts>
#include <type_traits>
#include <utility>

namespace cf::archetypes {
class regular_value {
public:
    constexpr regular_value() = default;
    constexpr regular_value(int value) : value_(value) {}

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const regular_value &, const regular_value &) = default;

private:
    int value_ = 0;
};

class move_only_value {
public:
    constexpr move_only_value() = default;
    constexpr move_only_value(int value) : value_(value) {}

    move_only_value(const move_only_value &) = delete;
    move_only_value &operator=(const move_only_value &) = delete;
    constexpr move_only_value(move_only_value &&) noexcept = default;
    constexpr move_only_value &operator=(move_only_value &&) noexcept = default;

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const move_only_value &lhs, const move_only_value &rhs) {
        return lhs.value_ == rhs.value_;
    }

private:
    int value_ = 0;
};

class no_default_value {
public:
    no_default_value() = delete;
    constexpr no_default_value(int value) : value_(value) {}

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const no_default_value &, const no_default_value &) = default;

private:
    int value_;
};

class explicit_value {
public:
    constexpr explicit_value() = default;
    explicit constexpr explicit_value(int value) : value_(value) {}

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    explicit constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const explicit_value &, const explicit_value &) = default;

private:
    int value_ = 0;
};

class throwing_move_value {
public:
    constexpr throwing_move_value() = default;
    constexpr throwing_move_value(int value) : value_(value) {}
    constexpr throwing_move_value(const throwing_move_value &) = default;
    constexpr throwing_move_value &operator=(const throwing_move_value &) = default;

    constexpr throwing_move_value(throwing_move_value &&other) noexcept(false)
        : value_(std::exchange(other.value_, 0)) {}

    constexpr throwing_move_value &operator=(throwing_move_value &&other) noexcept(false) {
        value_ = std::exchange(other.value_, 0);
        return *this;
    }

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const throwing_move_value &, const throwing_move_value &) =
        default;

private:
    int value_ = 0;
};

struct value_counts {
    int copies = 0;
    int moves = 0;
    int copy_assigns = 0;
    int move_assigns = 0;
};

class counted_copy_value {
public:
    constexpr counted_copy_value() = default;
    constexpr counted_copy_value(int value) : value_(value) {}
    constexpr counted_copy_value(value_counts &counts, int value = 0)
        : value_(value), counts_(&counts) {}

    constexpr counted_copy_value(const counted_copy_value &other)
        : value_(other.value_), counts_(other.counts_) {
        if (counts_ != nullptr) {
            ++counts_->copies;
        }
    }

    constexpr counted_copy_value(counted_copy_value &&other) noexcept
        : value_(std::exchange(other.value_, 0)), counts_(std::exchange(other.counts_, nullptr)) {
        if (counts_ != nullptr) {
            ++counts_->moves;
        }
    }

    constexpr counted_copy_value &operator=(const counted_copy_value &other) {
        if (this != &other) {
            value_ = other.value_;
            counts_ = other.counts_;
        }
        if (counts_ != nullptr) {
            ++counts_->copy_assigns;
        }
        return *this;
    }

    constexpr counted_copy_value &operator=(counted_copy_value &&other) noexcept {
        if (this != &other) {
            value_ = std::exchange(other.value_, 0);
            counts_ = std::exchange(other.counts_, nullptr);
        }
        if (counts_ != nullptr) {
            ++counts_->move_assigns;
        }
        return *this;
    }

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const counted_copy_value &lhs, const counted_copy_value &rhs) {
        return lhs.value_ == rhs.value_;
    }

private:
    int value_ = 0;
    value_counts *counts_ = nullptr;
};

static_assert(std::regular<regular_value>);
static_assert(std::movable<move_only_value>);
static_assert(!std::copy_constructible<move_only_value>);
static_assert(!std::default_initializable<no_default_value>);
static_assert(std::copy_constructible<no_default_value>);
static_assert(std::regular<explicit_value>);
static_assert(!std::convertible_to<explicit_value, int>);
static_assert(std::constructible_from<int, explicit_value>);
static_assert(std::regular<throwing_move_value>);
static_assert(!std::is_nothrow_move_constructible_v<throwing_move_value>);
static_assert(std::regular<counted_copy_value>);
}

namespace cf {
template <>
struct model_hint<archetypes::regular_value> {
    static constexpr hint_text value{
        .assumption = "friendly scalar-like regular value baseline",
        .suggestion = "if only this model fails, inspect the algorithm logic before tightening concepts",
    };
};

template <>
struct model_hint<archetypes::move_only_value> {
    static constexpr hint_text value{
        .assumption = "value is movable but not copy constructible",
        .suggestion = "move the value, take by forwarding reference, or require copy_constructible",
    };
};

template <>
struct model_hint<archetypes::no_default_value> {
    static constexpr hint_text value{
        .assumption = "value cannot be default constructed",
        .suggestion = "construct from available inputs or require default_initializable",
    };
};

template <>
struct model_hint<archetypes::explicit_value> {
    static constexpr hint_text value{
        .assumption = "conversion to int is explicit, not implicit",
        .suggestion = "use an explicit conversion or require convertible_to when implicit conversion is part of the contract",
    };
};

template <>
struct model_hint<archetypes::throwing_move_value> {
    static constexpr hint_text value{
        .assumption = "move construction and move assignment may throw",
        .suggestion = "handle the throwing path or require is_nothrow_move_constructible when needed",
    };
};

template <>
struct model_hint<archetypes::counted_copy_value> {
    static constexpr hint_text value{
        .assumption = "copies and assignments are observable",
        .suggestion = "inspect value_counts to detect accidental copies in otherwise passing code",
    };
};
}
