#pragma once

#include <conceptfuzz/core/hint.hpp>

#include <concepts>
#include <type_traits>
#include <utility>

namespace cf::archetypes {
class noexcept_value {
public:
    constexpr noexcept_value() noexcept = default;
    explicit constexpr noexcept_value(int value) noexcept : value_(value) {}

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const noexcept_value &, const noexcept_value &) noexcept = default;

    friend constexpr bool operator<(const noexcept_value &lhs, const noexcept_value &rhs) noexcept {
        return lhs.value_ < rhs.value_;
    }

private:
    int value_ = 0;
};

class throwing_copy_value {
public:
    constexpr throwing_copy_value() noexcept = default;
    explicit constexpr throwing_copy_value(int value) noexcept : value_(value) {}

    constexpr throwing_copy_value(const throwing_copy_value &other) noexcept(false)
        : value_(other.value_) {}

    constexpr throwing_copy_value &operator=(const throwing_copy_value &other) noexcept(false) {
        value_ = other.value_;
        return *this;
    }

    constexpr throwing_copy_value(throwing_copy_value &&) noexcept = default;
    constexpr throwing_copy_value &operator=(throwing_copy_value &&) noexcept = default;

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const throwing_copy_value &, const throwing_copy_value &) noexcept = default;

    friend constexpr bool operator<(const throwing_copy_value &lhs, const throwing_copy_value &rhs) noexcept {
        return lhs.value_ < rhs.value_;
    }

private:
    int value_ = 0;
};

class throwing_equality_value {
public:
    constexpr throwing_equality_value() noexcept = default;
    explicit constexpr throwing_equality_value(int value) noexcept : value_(value) {}

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const throwing_equality_value &lhs, const throwing_equality_value &rhs) noexcept(false) {
        return lhs.value_ == rhs.value_;
    }

    friend constexpr bool operator<(const throwing_equality_value &lhs, const throwing_equality_value &rhs) noexcept {
        return lhs.value_ < rhs.value_;
    }

private:
    int value_ = 0;
};

class throwing_less_value {
public:
    constexpr throwing_less_value() noexcept = default;
    explicit constexpr throwing_less_value(int value) noexcept : value_(value) {}

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const throwing_less_value &, const throwing_less_value &) noexcept = default;

    friend constexpr bool operator<(const throwing_less_value &lhs, const throwing_less_value &rhs) noexcept(false) {
        return lhs.value_ < rhs.value_;
    }

private:
    int value_ = 0;
};

struct exception_counts {
    int copies = 0;
    int copy_assigns = 0;
    int equalities = 0;
    int lesses = 0;
};

class counted_exception_value {
public:
    constexpr counted_exception_value() noexcept = default;
    explicit constexpr counted_exception_value(int value) noexcept : value_(value) {}
    constexpr counted_exception_value(exception_counts &counts, int value = 0) noexcept
        : value_(value), counts_(&counts) {}

    constexpr counted_exception_value(const counted_exception_value &other) noexcept
        : value_(other.value_), counts_(other.counts_) {
        if (counts_ != nullptr) {
            ++counts_->copies;
        }
    }

    constexpr counted_exception_value &operator=(const counted_exception_value &other) noexcept {
        if (this != &other) {
            value_ = other.value_;
            counts_ = other.counts_;
        }
        if (counts_ != nullptr) {
            ++counts_->copy_assigns;
        }
        return *this;
    }

    constexpr counted_exception_value(counted_exception_value &&) noexcept = default;
    constexpr counted_exception_value &operator=(counted_exception_value &&) noexcept = default;

    [[nodiscard]] constexpr int value() const noexcept {
        return value_;
    }

    constexpr operator int() const noexcept {
        return value_;
    }

    friend constexpr bool operator==(const counted_exception_value &lhs, const counted_exception_value &rhs) noexcept {
        if (lhs.counts_ != nullptr) {
            ++lhs.counts_->equalities;
        }
        return lhs.value_ == rhs.value_;
    }

    friend constexpr bool operator<(const counted_exception_value &lhs, const counted_exception_value &rhs) noexcept {
        if (lhs.counts_ != nullptr) {
            ++lhs.counts_->lesses;
        }
        return lhs.value_ < rhs.value_;
    }

private:
    int value_ = 0;
    exception_counts *counts_ = nullptr;
};

template <class t>
inline constexpr bool is_nothrow_equality_comparable_v =
    requires(const t &lhs, const t &rhs) {
        { lhs == rhs } -> std::convertible_to<bool>;
        requires noexcept(lhs == rhs);
    };

template <class t>
inline constexpr bool is_nothrow_less_comparable_v =
    requires(const t &lhs, const t &rhs) {
        { lhs < rhs } -> std::convertible_to<bool>;
        requires noexcept(lhs < rhs);
    };

static_assert(std::regular<noexcept_value>);
static_assert(std::regular<throwing_copy_value>);
static_assert(std::regular<throwing_equality_value>);
static_assert(std::regular<throwing_less_value>);
static_assert(std::regular<counted_exception_value>);
static_assert(std::is_nothrow_copy_constructible_v<noexcept_value>);
static_assert(!std::is_nothrow_copy_constructible_v<throwing_copy_value>);
static_assert(is_nothrow_equality_comparable_v<noexcept_value>);
static_assert(!is_nothrow_equality_comparable_v<throwing_equality_value>);
static_assert(is_nothrow_less_comparable_v<noexcept_value>);
static_assert(!is_nothrow_less_comparable_v<throwing_less_value>);
}

namespace cf {
template <>
struct model_hint<archetypes::noexcept_value> {
    static constexpr hint_text value{
        .assumption = "friendly value with noexcept copy, equality, and ordering",
        .suggestion = "if only this model fails, inspect ordinary algorithm logic before tightening concepts",
    };
};

template <>
struct model_hint<archetypes::throwing_copy_value> {
    static constexpr hint_text value{
        .assumption = "copy construction and copy assignment may throw",
        .suggestion = "avoid assuming copy operations are noexcept; require nothrow copy only when rollback depends on it",
    };
};

template <>
struct model_hint<archetypes::throwing_equality_value> {
    static constexpr hint_text value{
        .assumption = "equality comparison may throw",
        .suggestion = "do not mark comparison-using algorithms noexcept unless equality is known nothrow",
    };
};

template <>
struct model_hint<archetypes::throwing_less_value> {
    static constexpr hint_text value{
        .assumption = "ordering comparison may throw",
        .suggestion = "handle comparator failure or require nothrow ordering when strong guarantees need it",
    };
};

template <>
struct model_hint<archetypes::counted_exception_value> {
    static constexpr hint_text value{
        .assumption = "copy and comparison operations are observable",
        .suggestion = "inspect exception_counts to measure copies and comparisons in exception-sensitive code",
    };
};
}
