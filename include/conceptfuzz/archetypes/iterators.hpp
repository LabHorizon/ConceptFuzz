#pragma once

#include <conceptfuzz/archetypes/ranges.hpp>
#include <conceptfuzz/core/hint.hpp>

#include <concepts>
#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace cf::archetypes {
template <class t>
class proxy_forward_iterator {
public:
    using iterator_concept = std::forward_iterator_tag;
    using iterator_category = std::forward_iterator_tag;
    using value_type = std::remove_cv_t<t>;
    using difference_type = std::ptrdiff_t;

    constexpr proxy_forward_iterator() = default;
    explicit constexpr proxy_forward_iterator(t *ptr) : ptr_(ptr) {}

    constexpr proxy_ref<t> operator*() const {
        return proxy_ref<t>(ptr_);
    }

    constexpr proxy_forward_iterator &operator++() {
        ++ptr_;
        return *this;
    }

    constexpr proxy_forward_iterator operator++(int) {
        auto old = *this;
        ++*this;
        return old;
    }

    friend constexpr bool operator==(const proxy_forward_iterator &, const proxy_forward_iterator &) =
        default;

private:
    t *ptr_ = nullptr;
};

template <class t>
class random_access_iterator {
public:
    using iterator_concept = std::random_access_iterator_tag;
    using iterator_category = std::random_access_iterator_tag;
    using value_type = std::remove_cv_t<t>;
    using difference_type = std::ptrdiff_t;

    constexpr random_access_iterator() = default;
    explicit constexpr random_access_iterator(t *ptr) : ptr_(ptr) {}

    constexpr t &operator*() const {
        return *ptr_;
    }

    constexpr t &operator[](difference_type n) const {
        return ptr_[n];
    }

    constexpr random_access_iterator &operator++() {
        ++ptr_;
        return *this;
    }

    constexpr random_access_iterator operator++(int) {
        auto old = *this;
        ++*this;
        return old;
    }

    constexpr random_access_iterator &operator--() {
        --ptr_;
        return *this;
    }

    constexpr random_access_iterator operator--(int) {
        auto old = *this;
        --*this;
        return old;
    }

    constexpr random_access_iterator &operator+=(difference_type n) {
        ptr_ += n;
        return *this;
    }

    constexpr random_access_iterator &operator-=(difference_type n) {
        ptr_ -= n;
        return *this;
    }

    friend constexpr random_access_iterator operator+(random_access_iterator it, difference_type n) {
        it += n;
        return it;
    }

    friend constexpr random_access_iterator operator+(difference_type n, random_access_iterator it) {
        it += n;
        return it;
    }

    friend constexpr random_access_iterator operator-(random_access_iterator it, difference_type n) {
        it -= n;
        return it;
    }

    friend constexpr difference_type operator-(
        const random_access_iterator &lhs,
        const random_access_iterator &rhs) {
        return lhs.ptr_ - rhs.ptr_;
    }

    friend constexpr bool operator==(const random_access_iterator &, const random_access_iterator &) =
        default;

    friend constexpr bool operator<(const random_access_iterator &lhs, const random_access_iterator &rhs) {
        return lhs.ptr_ < rhs.ptr_;
    }

    friend constexpr bool operator>(const random_access_iterator &lhs, const random_access_iterator &rhs) {
        return rhs < lhs;
    }

    friend constexpr bool operator<=(const random_access_iterator &lhs, const random_access_iterator &rhs) {
        return !(rhs < lhs);
    }

    friend constexpr bool operator>=(const random_access_iterator &lhs, const random_access_iterator &rhs) {
        return !(lhs < rhs);
    }

private:
    t *ptr_ = nullptr;
};

struct output_counts {
    int writes = 0;
    int increments = 0;
    int last = 0;
};

template <class t>
class counting_output_iterator {
public:
    using difference_type = std::ptrdiff_t;

    constexpr counting_output_iterator() = default;
    explicit constexpr counting_output_iterator(output_counts &counts) : counts_(&counts) {}

    constexpr counting_output_iterator &operator*() noexcept {
        return *this;
    }

    constexpr counting_output_iterator &operator=(const t &value) {
        if (counts_ != nullptr) {
            ++counts_->writes;
            counts_->last = static_cast<int>(value);
        }
        return *this;
    }

    constexpr counting_output_iterator &operator++() {
        if (counts_ != nullptr) {
            ++counts_->increments;
        }
        return *this;
    }

    constexpr counting_output_iterator operator++(int) {
        auto old = *this;
        ++*this;
        return old;
    }

private:
    output_counts *counts_ = nullptr;
};

template <class t>
class throwing_increment_iterator {
public:
    using iterator_concept = std::input_iterator_tag;
    using iterator_category = std::input_iterator_tag;
    using value_type = std::remove_cv_t<t>;
    using difference_type = std::ptrdiff_t;

    constexpr throwing_increment_iterator() = default;
    constexpr throwing_increment_iterator(t *ptr, bool fail) : ptr_(ptr), fail_(fail) {}

    constexpr t &operator*() const {
        return *ptr_;
    }

    throwing_increment_iterator &operator++() {
        if (fail_) {
            throw std::runtime_error("increment failed");
        }
        ++ptr_;
        return *this;
    }

    void operator++(int) {
        ++*this;
    }

    friend constexpr bool operator==(
        const throwing_increment_iterator &lhs,
        const throwing_increment_iterator &rhs) {
        return lhs.ptr_ == rhs.ptr_;
    }

private:
    t *ptr_ = nullptr;
    bool fail_ = false;
};

static_assert(std::input_iterator<ref_input_iterator<int>>);
static_assert(std::input_iterator<value_input_iterator<int>>);
static_assert(std::input_iterator<proxy_input_iterator<int>>);
static_assert(std::forward_iterator<ref_forward_iterator<int>>);
static_assert(std::forward_iterator<proxy_forward_iterator<int>>);
static_assert(!std::is_lvalue_reference_v<std::iter_reference_t<proxy_forward_iterator<int>>>);
static_assert(std::random_access_iterator<random_access_iterator<int>>);
static_assert(!std::contiguous_iterator<random_access_iterator<int>>);
static_assert(std::output_iterator<counting_output_iterator<int>, int>);
static_assert(!std::input_iterator<counting_output_iterator<int>>);
static_assert(std::input_iterator<throwing_increment_iterator<int>>);
}

namespace cf {
template <class t>
struct model_hint<archetypes::ref_input_iterator<t>> {
    static constexpr hint_text value{
        .assumption = "friendly input iterator returning lvalue references",
        .suggestion = "if only this model fails, inspect iterator-independent logic first",
    };
};

template <class t>
struct model_hint<archetypes::value_input_iterator<t>> {
    static constexpr hint_text value{
        .assumption = "input iterator dereference yields a value",
        .suggestion = "avoid requiring iter_reference_t<I> to be an lvalue reference",
    };
};

template <class t>
struct model_hint<archetypes::proxy_input_iterator<t>> {
    static constexpr hint_text value{
        .assumption = "input iterator dereference yields a proxy object",
        .suggestion = "use iterator traits and common_reference_t instead of assuming T&",
    };
};

template <class t>
struct model_hint<archetypes::ref_forward_iterator<t>> {
    static constexpr hint_text value{
        .assumption = "friendly reusable forward iterator baseline",
        .suggestion = "if this fails, the issue is likely not an iterator category boundary",
    };
};

template <class t>
struct model_hint<archetypes::proxy_forward_iterator<t>> {
    static constexpr hint_text value{
        .assumption = "forward iterator dereference yields a proxy object",
        .suggestion = "do not assume forward iterators return real references",
    };
};

template <class t>
struct model_hint<archetypes::random_access_iterator<t>> {
    static constexpr hint_text value{
        .assumption = "iterator is random access but not contiguous",
        .suggestion = "require contiguous_iterator before using pointer arithmetic or raw memory operations",
    };
};

template <class t>
struct model_hint<archetypes::counting_output_iterator<t>> {
    static constexpr hint_text value{
        .assumption = "iterator is output-only and records writes",
        .suggestion = "do not read from output iterators; inspect output_counts for write behavior",
    };
};

template <class t>
struct model_hint<archetypes::throwing_increment_iterator<t>> {
    static constexpr hint_text value{
        .assumption = "iterator increment can throw",
        .suggestion = "handle iterator-operation exceptions when the algorithm promises strong guarantees",
    };
};
}
