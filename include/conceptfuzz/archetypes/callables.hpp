#pragma once

#include <conceptfuzz/core/hint.hpp>

#include <concepts>
#include <type_traits>
#include <utility>

namespace cf::archetypes {
class regular_callable {
public:
    constexpr int operator()(int x) const noexcept {
        return x + 1;
    }

    friend constexpr bool operator==(const regular_callable &, const regular_callable &) = default;
};

class move_only_callable {
public:
    constexpr move_only_callable() = default;
    move_only_callable(const move_only_callable &) = delete;
    move_only_callable &operator=(const move_only_callable &) = delete;
    constexpr move_only_callable(move_only_callable &&) noexcept = default;
    constexpr move_only_callable &operator=(move_only_callable &&) noexcept = default;

    constexpr int operator()(int x) const noexcept {
        return x + 1;
    }
};

class mutable_callable {
public:
    constexpr int operator()(int x) noexcept {
        ++calls_;
        return x + calls_;
    }

    [[nodiscard]] constexpr int calls() const noexcept {
        return calls_;
    }

    friend constexpr bool operator==(const mutable_callable &, const mutable_callable &) = default;

private:
    int calls_ = 0;
};

class lvalue_only_callable {
public:
    constexpr int operator()(int x) const & noexcept {
        return x + 1;
    }

    int operator()(int) && = delete;
    int operator()(int) const && = delete;

    friend constexpr bool operator==(const lvalue_only_callable &, const lvalue_only_callable &) =
        default;
};

class throwing_callable {
public:
    constexpr int operator()(int x) const noexcept(false) {
        return x + 1;
    }

    friend constexpr bool operator==(const throwing_callable &, const throwing_callable &) =
        default;
};

struct call_counts {
    int copies = 0;
    int moves = 0;
    int copy_assigns = 0;
    int move_assigns = 0;
    int calls = 0;
};

class counted_callable {
public:
    constexpr counted_callable() = default;
    constexpr counted_callable(call_counts &counts, int bias = 1) : bias_(bias), counts_(&counts) {}

    constexpr counted_callable(const counted_callable &other)
        : bias_(other.bias_), counts_(other.counts_) {
        if (counts_ != nullptr) {
            ++counts_->copies;
        }
    }

    constexpr counted_callable(counted_callable &&other) noexcept
        : bias_(std::exchange(other.bias_, 1)), counts_(std::exchange(other.counts_, nullptr)) {
        if (counts_ != nullptr) {
            ++counts_->moves;
        }
    }

    constexpr counted_callable &operator=(const counted_callable &other) {
        if (this != &other) {
            bias_ = other.bias_;
            counts_ = other.counts_;
        }
        if (counts_ != nullptr) {
            ++counts_->copy_assigns;
        }
        return *this;
    }

    constexpr counted_callable &operator=(counted_callable &&other) noexcept {
        if (this != &other) {
            bias_ = std::exchange(other.bias_, 1);
            counts_ = std::exchange(other.counts_, nullptr);
        }
        if (counts_ != nullptr) {
            ++counts_->move_assigns;
        }
        return *this;
    }

    constexpr int operator()(int x) const noexcept {
        if (counts_ != nullptr) {
            ++counts_->calls;
        }
        return x + bias_;
    }

    friend constexpr bool operator==(const counted_callable &, const counted_callable &) = default;

private:
    int bias_ = 1;
    call_counts *counts_ = nullptr;
};

static_assert(std::regular<regular_callable>);
static_assert(std::invocable<regular_callable &, int>);
static_assert(std::invocable<const regular_callable &, int>);
static_assert(std::invocable<regular_callable &&, int>);
static_assert(std::is_nothrow_invocable_v<regular_callable &, int>);
static_assert(std::movable<move_only_callable>);
static_assert(!std::copy_constructible<move_only_callable>);
static_assert(std::invocable<move_only_callable &, int>);
static_assert(std::invocable<const move_only_callable &, int>);
static_assert(std::invocable<move_only_callable &&, int>);
static_assert(std::regular<mutable_callable>);
static_assert(std::invocable<mutable_callable &, int>);
static_assert(!std::invocable<const mutable_callable &, int>);
static_assert(std::invocable<mutable_callable &&, int>);
static_assert(std::is_nothrow_invocable_v<mutable_callable &, int>);
static_assert(std::regular<lvalue_only_callable>);
static_assert(std::invocable<lvalue_only_callable &, int>);
static_assert(std::invocable<const lvalue_only_callable &, int>);
static_assert(!std::invocable<lvalue_only_callable &&, int>);
static_assert(std::regular<throwing_callable>);
static_assert(std::invocable<throwing_callable &, int>);
static_assert(!std::is_nothrow_invocable_v<throwing_callable &, int>);
static_assert(std::regular<counted_callable>);
static_assert(std::is_nothrow_invocable_v<counted_callable &, int>);
}

namespace cf {
template <>
struct model_hint<archetypes::regular_callable> {
    static constexpr hint_text value{
        .assumption = "friendly copyable const-callable baseline",
        .suggestion = "if only this model fails, inspect the callable logic before tightening concepts",
    };
};

template <>
struct model_hint<archetypes::move_only_callable> {
    static constexpr hint_text value{
        .assumption = "callable is movable but not copy constructible",
        .suggestion = "store by move, take by forwarding reference, or require copy_constructible",
    };
};

template <>
struct model_hint<archetypes::mutable_callable> {
    static constexpr hint_text value{
        .assumption = "call operator is non-const",
        .suggestion = "invoke through a non-const callable object or require invocable<const F&, Args...>",
    };
};

template <>
struct model_hint<archetypes::lvalue_only_callable> {
    static constexpr hint_text value{
        .assumption = "call operator is lvalue-ref-qualified",
        .suggestion = "do not force rvalue invocation unless the contract requires invocable<F&&, Args...>",
    };
};

template <>
struct model_hint<archetypes::throwing_callable> {
    static constexpr hint_text value{
        .assumption = "invocation may throw",
        .suggestion = "handle exceptions or require is_nothrow_invocable when noexcept is part of the contract",
    };
};

template <>
struct model_hint<archetypes::counted_callable> {
    static constexpr hint_text value{
        .assumption = "copies, moves, assignments, and calls are observable",
        .suggestion = "inspect call_counts to detect accidental callable copies or missed invocations",
    };
};
}
