#pragma once

#include <conceptfuzz/core/hint.hpp>

#include <concepts>
#include <cstddef>
#include <limits>
#include <memory>
#include <new>
#include <type_traits>

namespace cf::archetypes {
namespace detail {
template <class t>
constexpr std::size_t max_alloc_count() noexcept {
    return std::numeric_limits<std::size_t>::max() / sizeof(t);
}
}

template <class t>
class regular_allocator {
public:
    using value_type = t;
    using propagate_on_container_copy_assignment = std::true_type;
    using propagate_on_container_move_assignment = std::true_type;
    using propagate_on_container_swap = std::true_type;
    using is_always_equal = std::true_type;

    constexpr regular_allocator() noexcept = default;

    template <class u>
    constexpr regular_allocator(const regular_allocator<u> &) noexcept {}

    [[nodiscard]] t *allocate(std::size_t n) {
        if (n > detail::max_alloc_count<t>()) {
            throw std::bad_array_new_length();
        }
        return static_cast<t *>(::operator new(n * sizeof(t)));
    }

    void deallocate(t *p, std::size_t) noexcept {
        ::operator delete(p);
    }
};

template <class t, class u>
constexpr bool operator==(const regular_allocator<t> &, const regular_allocator<u> &) noexcept {
    return true;
}

template <class t, class u>
constexpr bool operator!=(const regular_allocator<t> &, const regular_allocator<u> &) noexcept {
    return false;
}

template <class t>
class stateful_allocator {
public:
    using value_type = t;
    using propagate_on_container_copy_assignment = std::true_type;
    using propagate_on_container_move_assignment = std::true_type;
    using propagate_on_container_swap = std::true_type;
    using is_always_equal = std::false_type;

    constexpr stateful_allocator() noexcept = default;
    explicit constexpr stateful_allocator(int id) noexcept : id_(id) {}

    template <class u>
    constexpr stateful_allocator(const stateful_allocator<u> &other) noexcept : id_(other.id()) {}

    [[nodiscard]] constexpr int id() const noexcept {
        return id_;
    }

    [[nodiscard]] t *allocate(std::size_t n) {
        if (n > detail::max_alloc_count<t>()) {
            throw std::bad_array_new_length();
        }
        return static_cast<t *>(::operator new(n * sizeof(t)));
    }

    void deallocate(t *p, std::size_t) noexcept {
        ::operator delete(p);
    }

private:
    int id_ = 0;
};

template <class t, class u>
constexpr bool operator==(const stateful_allocator<t> &lhs, const stateful_allocator<u> &rhs) noexcept {
    return lhs.id() == rhs.id();
}

template <class t, class u>
constexpr bool operator!=(const stateful_allocator<t> &lhs, const stateful_allocator<u> &rhs) noexcept {
    return !(lhs == rhs);
}

template <class t>
class non_propagating_allocator {
public:
    using value_type = t;
    using propagate_on_container_copy_assignment = std::false_type;
    using propagate_on_container_move_assignment = std::false_type;
    using propagate_on_container_swap = std::false_type;
    using is_always_equal = std::false_type;

    constexpr non_propagating_allocator() noexcept = default;
    explicit constexpr non_propagating_allocator(int id) noexcept : id_(id) {}

    template <class u>
    constexpr non_propagating_allocator(const non_propagating_allocator<u> &other) noexcept
        : id_(other.id()) {}

    [[nodiscard]] constexpr int id() const noexcept {
        return id_;
    }

    [[nodiscard]] t *allocate(std::size_t n) {
        if (n > detail::max_alloc_count<t>()) {
            throw std::bad_array_new_length();
        }
        return static_cast<t *>(::operator new(n * sizeof(t)));
    }

    void deallocate(t *p, std::size_t) noexcept {
        ::operator delete(p);
    }

private:
    int id_ = 0;
};

template <class t, class u>
constexpr bool operator==(
    const non_propagating_allocator<t> &lhs,
    const non_propagating_allocator<u> &rhs) noexcept {
    return lhs.id() == rhs.id();
}

template <class t, class u>
constexpr bool operator!=(
    const non_propagating_allocator<t> &lhs,
    const non_propagating_allocator<u> &rhs) noexcept {
    return !(lhs == rhs);
}

template <class t>
class throwing_allocator {
public:
    using value_type = t;
    using propagate_on_container_copy_assignment = std::true_type;
    using propagate_on_container_move_assignment = std::true_type;
    using propagate_on_container_swap = std::true_type;
    using is_always_equal = std::false_type;

    constexpr throwing_allocator() noexcept = default;
    explicit constexpr throwing_allocator(bool fail) noexcept : fail_(fail) {}

    template <class u>
    constexpr throwing_allocator(const throwing_allocator<u> &other) noexcept
        : fail_(other.should_throw()) {}

    [[nodiscard]] constexpr bool should_throw() const noexcept {
        return fail_;
    }

    [[nodiscard]] t *allocate(std::size_t n) {
        if (fail_) {
            throw std::bad_alloc();
        }
        if (n > detail::max_alloc_count<t>()) {
            throw std::bad_array_new_length();
        }
        return static_cast<t *>(::operator new(n * sizeof(t)));
    }

    void deallocate(t *p, std::size_t) noexcept {
        ::operator delete(p);
    }

private:
    bool fail_ = true;
};

template <class t, class u>
constexpr bool operator==(const throwing_allocator<t> &lhs, const throwing_allocator<u> &rhs) noexcept {
    return lhs.should_throw() == rhs.should_throw();
}

template <class t, class u>
constexpr bool operator!=(const throwing_allocator<t> &lhs, const throwing_allocator<u> &rhs) noexcept {
    return !(lhs == rhs);
}

struct allocator_counts {
    int allocations = 0;
    int deallocations = 0;
    std::size_t bytes_allocated = 0;
    std::size_t bytes_deallocated = 0;
};

template <class t>
class counted_allocator {
public:
    using value_type = t;
    using propagate_on_container_copy_assignment = std::true_type;
    using propagate_on_container_move_assignment = std::true_type;
    using propagate_on_container_swap = std::true_type;
    using is_always_equal = std::false_type;

    constexpr counted_allocator() noexcept = default;
    explicit constexpr counted_allocator(allocator_counts &counts, int id = 0) noexcept
        : counts_(&counts), id_(id) {}

    template <class u>
    constexpr counted_allocator(const counted_allocator<u> &other) noexcept
        : counts_(other.counts()), id_(other.id()) {}

    [[nodiscard]] constexpr allocator_counts *counts() const noexcept {
        return counts_;
    }

    [[nodiscard]] constexpr int id() const noexcept {
        return id_;
    }

    [[nodiscard]] t *allocate(std::size_t n) {
        if (n > detail::max_alloc_count<t>()) {
            throw std::bad_array_new_length();
        }
        if (counts_ != nullptr) {
            ++counts_->allocations;
            counts_->bytes_allocated += n * sizeof(t);
        }
        return static_cast<t *>(::operator new(n * sizeof(t)));
    }

    void deallocate(t *p, std::size_t n) noexcept {
        if (counts_ != nullptr) {
            ++counts_->deallocations;
            counts_->bytes_deallocated += n * sizeof(t);
        }
        ::operator delete(p);
    }

private:
    allocator_counts *counts_ = nullptr;
    int id_ = 0;
};

template <class t, class u>
constexpr bool operator==(const counted_allocator<t> &lhs, const counted_allocator<u> &rhs) noexcept {
    return lhs.id() == rhs.id() && lhs.counts() == rhs.counts();
}

template <class t, class u>
constexpr bool operator!=(const counted_allocator<t> &lhs, const counted_allocator<u> &rhs) noexcept {
    return !(lhs == rhs);
}

static_assert(std::same_as<typename std::allocator_traits<regular_allocator<int>>::value_type, int>);
static_assert(std::allocator_traits<regular_allocator<int>>::is_always_equal::value);
static_assert(!std::allocator_traits<stateful_allocator<int>>::is_always_equal::value);
static_assert(std::allocator_traits<stateful_allocator<int>>::propagate_on_container_move_assignment::value);
static_assert(!std::allocator_traits<non_propagating_allocator<int>>::is_always_equal::value);
static_assert(!std::allocator_traits<non_propagating_allocator<int>>::propagate_on_container_move_assignment::value);
static_assert(!std::allocator_traits<throwing_allocator<int>>::is_always_equal::value);
static_assert(!std::allocator_traits<counted_allocator<int>>::is_always_equal::value);
}

namespace cf {
template <class t>
struct model_hint<archetypes::regular_allocator<t>> {
    static constexpr hint_text value{
        .assumption = "friendly stateless allocator baseline",
        .suggestion = "if only this model fails, inspect allocator-independent logic first",
    };
};

template <class t>
struct model_hint<archetypes::stateful_allocator<t>> {
    static constexpr hint_text value{
        .assumption = "allocator equality depends on state",
        .suggestion = "preserve allocator state and avoid assuming all allocator instances are interchangeable",
    };
};

template <class t>
struct model_hint<archetypes::non_propagating_allocator<t>> {
    static constexpr hint_text value{
        .assumption = "allocator state does not propagate across container assignment or swap",
        .suggestion = "respect allocator_traits propagation flags before moving storage or swapping internals",
    };
};

template <class t>
struct model_hint<archetypes::throwing_allocator<t>> {
    static constexpr hint_text value{
        .assumption = "allocation can fail deterministically",
        .suggestion = "handle allocation failure paths and keep strong guarantees where promised",
    };
};

template <class t>
struct model_hint<archetypes::counted_allocator<t>> {
    static constexpr hint_text value{
        .assumption = "allocation and deallocation are observable",
        .suggestion = "inspect allocator_counts to detect leaks, extra allocations, or missing deallocations",
    };
};
}
