#pragma once

#include <conceptfuzz/core/hint.hpp>

#include <concepts>
#include <stdexcept>
#include <type_traits>

namespace cf::archetypes {
class regular_number {
public:
    regular_number() = default;
    regular_number(int value) : value_(value) {}

    [[nodiscard]] int value() const noexcept {
        return value_;
    }

    operator int() const noexcept {
        return value_;
    }

    regular_number &operator+=(const regular_number &other) noexcept {
        value_ += other.value_;
        return *this;
    }

    friend regular_number operator+(const regular_number &a, const regular_number &b) noexcept {
        return regular_number{a.value_ + b.value_};
    }

    friend regular_number operator-(const regular_number &a, const regular_number &b) noexcept {
        return regular_number{a.value_ - b.value_};
    }

    friend regular_number operator*(const regular_number &a, const regular_number &b) noexcept {
        return regular_number{a.value_ * b.value_};
    }

    friend regular_number operator/(const regular_number &a, const regular_number &b) {
        if (b.value_ == 0) {
            throw std::runtime_error("divide by zero");
        }
        return regular_number{a.value_ / b.value_};
    }

    friend bool operator==(const regular_number &, const regular_number &) = default;
    friend bool operator<(const regular_number &a, const regular_number &b) noexcept {
        return a.value_ < b.value_;
    }

private:
    int value_ = 0;
};

class explicit_number {
public:
    explicit_number() = default;
    explicit explicit_number(int value) : value_(value) {}

    [[nodiscard]] int value() const noexcept {
        return value_;
    }

    explicit operator int() const noexcept {
        return value_;
    }

    explicit_number &operator+=(const explicit_number &other) noexcept {
        value_ += other.value_;
        return *this;
    }

    friend explicit_number operator+(const explicit_number &a, const explicit_number &b) noexcept {
        return explicit_number{a.value_ + b.value_};
    }

    friend explicit_number operator-(const explicit_number &a, const explicit_number &b) noexcept {
        return explicit_number{a.value_ - b.value_};
    }

    friend explicit_number operator*(const explicit_number &a, const explicit_number &b) noexcept {
        return explicit_number{a.value_ * b.value_};
    }

    friend explicit_number operator/(const explicit_number &a, const explicit_number &b) {
        if (b.value_ == 0) {
            throw std::runtime_error("divide by zero");
        }
        return explicit_number{a.value_ / b.value_};
    }

    friend bool operator==(const explicit_number &, const explicit_number &) = default;
    friend bool operator<(const explicit_number &a, const explicit_number &b) noexcept {
        return a.value_ < b.value_;
    }

private:
    int value_ = 0;
};

class move_only_number {
public:
    move_only_number() = default;
    explicit move_only_number(int value) : value_(value) {}
    move_only_number(const move_only_number &) = delete;
    move_only_number &operator=(const move_only_number &) = delete;
    move_only_number(move_only_number &&) noexcept = default;
    move_only_number &operator=(move_only_number &&) noexcept = default;

    [[nodiscard]] int value() const noexcept {
        return value_;
    }

    operator int() const noexcept {
        return value_;
    }

    move_only_number &operator+=(const move_only_number &other) noexcept {
        value_ += other.value_;
        return *this;
    }

    friend move_only_number operator+(const move_only_number &a, const move_only_number &b) noexcept {
        return move_only_number{a.value_ + b.value_};
    }

    friend move_only_number operator-(const move_only_number &a, const move_only_number &b) noexcept {
        return move_only_number{a.value_ - b.value_};
    }

    friend move_only_number operator*(const move_only_number &a, const move_only_number &b) noexcept {
        return move_only_number{a.value_ * b.value_};
    }

    friend move_only_number operator/(const move_only_number &a, const move_only_number &b) {
        if (b.value_ == 0) {
            throw std::runtime_error("divide by zero");
        }
        return move_only_number{a.value_ / b.value_};
    }

    friend bool operator==(const move_only_number &a, const move_only_number &b) noexcept {
        return a.value_ == b.value_;
    }

    friend bool operator<(const move_only_number &a, const move_only_number &b) noexcept {
        return a.value_ < b.value_;
    }

private:
    int value_ = 0;
};

class throwing_division_number {
public:
    throwing_division_number() = default;
    explicit throwing_division_number(int value) : value_(value) {}
    throwing_division_number(int value, bool fail_division)
        : value_(value), fail_division_(fail_division) {}

    [[nodiscard]] int value() const noexcept {
        return value_;
    }

    operator int() const noexcept {
        return value_;
    }

    throwing_division_number &operator+=(const throwing_division_number &other) noexcept {
        value_ += other.value_;
        return *this;
    }

    friend throwing_division_number operator+(
        const throwing_division_number &a,
        const throwing_division_number &b) noexcept {
        return throwing_division_number{a.value_ + b.value_, a.fail_division_ || b.fail_division_};
    }

    friend throwing_division_number operator-(
        const throwing_division_number &a,
        const throwing_division_number &b) noexcept {
        return throwing_division_number{a.value_ - b.value_, a.fail_division_ || b.fail_division_};
    }

    friend throwing_division_number operator*(
        const throwing_division_number &a,
        const throwing_division_number &b) noexcept {
        return throwing_division_number{a.value_ * b.value_, a.fail_division_ || b.fail_division_};
    }

    friend throwing_division_number operator/(
        const throwing_division_number &a,
        const throwing_division_number &b) {
        if (a.fail_division_ || b.fail_division_) {
            throw std::runtime_error("division failed");
        }
        if (b.value_ == 0) {
            throw std::runtime_error("divide by zero");
        }
        return throwing_division_number{a.value_ / b.value_, false};
    }

    friend bool operator==(const throwing_division_number &, const throwing_division_number &) = default;
    friend bool operator<(const throwing_division_number &a, const throwing_division_number &b) noexcept {
        return a.value_ < b.value_;
    }

private:
    int value_ = 0;
    bool fail_division_ = true;
};

struct number_counts {
    int adds = 0;
    int subs = 0;
    int muls = 0;
    int divs = 0;
    int comparisons = 0;
    int conversions = 0;
};

class counted_number {
public:
    counted_number() = default;
    explicit counted_number(int value) : value_(value) {}
    explicit counted_number(number_counts &counts) : counts_(&counts) {}
    counted_number(number_counts &counts, int value) : value_(value), counts_(&counts) {}

    [[nodiscard]] int value() const noexcept {
        return value_;
    }

    operator int() const noexcept {
        if (counts_ != nullptr) {
            ++counts_->conversions;
        }
        return value_;
    }

    counted_number &operator+=(const counted_number &other) noexcept {
        if (counts_ != nullptr) {
            ++counts_->adds;
        }
        value_ += other.value_;
        return *this;
    }

    friend counted_number operator+(const counted_number &a, const counted_number &b) noexcept {
        if (a.counts_ != nullptr) {
            ++a.counts_->adds;
        }
        return counted_number{a.counts_, a.value_ + b.value_};
    }

    friend counted_number operator-(const counted_number &a, const counted_number &b) noexcept {
        if (a.counts_ != nullptr) {
            ++a.counts_->subs;
        }
        return counted_number{a.counts_, a.value_ - b.value_};
    }

    friend counted_number operator*(const counted_number &a, const counted_number &b) noexcept {
        if (a.counts_ != nullptr) {
            ++a.counts_->muls;
        }
        return counted_number{a.counts_, a.value_ * b.value_};
    }

    friend counted_number operator/(const counted_number &a, const counted_number &b) {
        if (a.counts_ != nullptr) {
            ++a.counts_->divs;
        }
        if (b.value_ == 0) {
            throw std::runtime_error("divide by zero");
        }
        return counted_number{a.counts_, a.value_ / b.value_};
    }

    friend bool operator==(const counted_number &a, const counted_number &b) noexcept {
        if (a.counts_ != nullptr) {
            ++a.counts_->comparisons;
        }
        return a.value_ == b.value_;
    }

    friend bool operator<(const counted_number &a, const counted_number &b) noexcept {
        if (a.counts_ != nullptr) {
            ++a.counts_->comparisons;
        }
        return a.value_ < b.value_;
    }

private:
    counted_number(number_counts *counts, int value) : value_(value), counts_(counts) {}

    int value_ = 0;
    number_counts *counts_ = nullptr;
};

template <class t>
inline constexpr bool is_arithmetic_like_v = requires(t a, t b) {
    { a + b };
    { a - b };
    { a * b };
    { a / b };
    { a += b } -> std::same_as<t &>;
    { a == b } -> std::convertible_to<bool>;
    { a < b } -> std::convertible_to<bool>;
};

template <class t>
inline constexpr bool is_implicitly_int_convertible_v = std::convertible_to<t, int>;

static_assert(is_arithmetic_like_v<regular_number>);
static_assert(is_arithmetic_like_v<explicit_number>);
static_assert(is_arithmetic_like_v<move_only_number>);
static_assert(is_arithmetic_like_v<throwing_division_number>);
static_assert(is_arithmetic_like_v<counted_number>);
static_assert(is_implicitly_int_convertible_v<regular_number>);
static_assert(!is_implicitly_int_convertible_v<explicit_number>);
static_assert(!std::copy_constructible<move_only_number>);
}

namespace cf {
template <>
struct model_hint<archetypes::regular_number> {
    static constexpr hint_text value{
        .assumption = "friendly arithmetic-like baseline",
        .suggestion = "if only this model fails, inspect ordinary arithmetic logic first",
    };
};

template <>
struct model_hint<archetypes::explicit_number> {
    static constexpr hint_text value{
        .assumption = "numeric value does not implicitly convert to int",
        .suggestion = "use explicit casts or require implicit convertibility only when needed",
    };
};

template <>
struct model_hint<archetypes::move_only_number> {
    static constexpr hint_text value{
        .assumption = "numeric value is movable but not copy constructible",
        .suggestion = "avoid storing numeric models by unnecessary copy or require copy_constructible",
    };
};

template <>
struct model_hint<archetypes::throwing_division_number> {
    static constexpr hint_text value{
        .assumption = "division may fail even when the denominator is nonzero",
        .suggestion = "handle arithmetic exceptions or constrain to a stronger numeric contract",
    };
};

template <>
struct model_hint<archetypes::counted_number> {
    static constexpr hint_text value{
        .assumption = "arithmetic operations, comparisons, and conversions are observable",
        .suggestion = "inspect number_counts to detect expensive or unintended numeric operations",
    };
};
}
