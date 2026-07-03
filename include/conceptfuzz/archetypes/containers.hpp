#pragma once

#include <conceptfuzz/core/hint.hpp>

#include <array>
#include <concepts>
#include <cstddef>
#include <list>
#include <ranges>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace cf::archetypes {
template <class t = int>
class contiguous_container {
public:
    using value_type = t;
    using iterator = typename std::vector<t>::iterator;
    using const_iterator = typename std::vector<t>::const_iterator;

    contiguous_container() = default;

    template <std::size_t n>
    explicit contiguous_container(const std::array<t, n> &values)
        : values_(values.begin(), values.end()) {}

    iterator begin() noexcept {
        return values_.begin();
    }

    iterator end() noexcept {
        return values_.end();
    }

    const_iterator begin() const noexcept {
        return values_.begin();
    }

    const_iterator end() const noexcept {
        return values_.end();
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return values_.size();
    }

    [[nodiscard]] t *data() noexcept {
        return values_.data();
    }

    [[nodiscard]] const t *data() const noexcept {
        return values_.data();
    }

    void push_back(const t &value) {
        values_.push_back(value);
    }

private:
    std::vector<t> values_{};
};

template <class t = int>
class node_container {
public:
    using value_type = t;
    using iterator = typename std::list<t>::iterator;
    using const_iterator = typename std::list<t>::const_iterator;

    node_container() = default;

    template <std::size_t n>
    explicit node_container(const std::array<t, n> &values)
        : values_(values.begin(), values.end()) {}

    iterator begin() noexcept {
        return values_.begin();
    }

    iterator end() noexcept {
        return values_.end();
    }

    const_iterator begin() const noexcept {
        return values_.begin();
    }

    const_iterator end() const noexcept {
        return values_.end();
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return values_.size();
    }

    void push_back(const t &value) {
        values_.push_back(value);
    }

private:
    std::list<t> values_{};
};

template <class t = int>
class move_only_container {
public:
    using value_type = t;
    using iterator = typename std::vector<t>::iterator;
    using const_iterator = typename std::vector<t>::const_iterator;

    move_only_container() = default;

    template <std::size_t n>
    explicit move_only_container(const std::array<t, n> &values)
        : values_(values.begin(), values.end()) {}

    move_only_container(const move_only_container &) = delete;
    move_only_container &operator=(const move_only_container &) = delete;
    move_only_container(move_only_container &&) noexcept = default;
    move_only_container &operator=(move_only_container &&) noexcept = default;

    iterator begin() noexcept {
        return values_.begin();
    }

    iterator end() noexcept {
        return values_.end();
    }

    const_iterator begin() const noexcept {
        return values_.begin();
    }

    const_iterator end() const noexcept {
        return values_.end();
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return values_.size();
    }

    [[nodiscard]] t *data() noexcept {
        return values_.data();
    }

    [[nodiscard]] const t *data() const noexcept {
        return values_.data();
    }

    void push_back(const t &value) {
        values_.push_back(value);
    }

private:
    std::vector<t> values_{};
};

template <class t = int>
class throwing_push_container {
public:
    using value_type = t;
    using iterator = typename std::vector<t>::iterator;
    using const_iterator = typename std::vector<t>::const_iterator;

    throwing_push_container() = default;

    template <std::size_t n>
    explicit throwing_push_container(const std::array<t, n> &values)
        : values_(values.begin(), values.end()) {}

    explicit throwing_push_container(bool fail) : fail_(fail) {}

    iterator begin() noexcept {
        return values_.begin();
    }

    iterator end() noexcept {
        return values_.end();
    }

    const_iterator begin() const noexcept {
        return values_.begin();
    }

    const_iterator end() const noexcept {
        return values_.end();
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return values_.size();
    }

    [[nodiscard]] t *data() noexcept {
        return values_.data();
    }

    [[nodiscard]] const t *data() const noexcept {
        return values_.data();
    }

    void push_back(const t &value) {
        if (fail_) {
            throw std::runtime_error("push_back failed");
        }
        values_.push_back(value);
    }

private:
    std::vector<t> values_{};
    bool fail_ = true;
};

struct container_counts {
    int begins = 0;
    int ends = 0;
    int pushes = 0;
};

template <class t = int>
class counted_container {
public:
    using value_type = t;
    using iterator = typename std::vector<t>::iterator;
    using const_iterator = typename std::vector<t>::const_iterator;

    counted_container() = default;

    explicit counted_container(container_counts &counts) : counts_(&counts) {}

    template <std::size_t n>
    explicit counted_container(const std::array<t, n> &values)
        : values_(values.begin(), values.end()) {}

    template <std::size_t n>
    counted_container(container_counts &counts, const std::array<t, n> &values)
        : values_(values.begin(), values.end()), counts_(&counts) {}

    iterator begin() noexcept {
        if (counts_ != nullptr) {
            ++counts_->begins;
        }
        return values_.begin();
    }

    iterator end() noexcept {
        if (counts_ != nullptr) {
            ++counts_->ends;
        }
        return values_.end();
    }

    const_iterator begin() const noexcept {
        return values_.begin();
    }

    const_iterator end() const noexcept {
        return values_.end();
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return values_.size();
    }

    [[nodiscard]] t *data() noexcept {
        return values_.data();
    }

    [[nodiscard]] const t *data() const noexcept {
        return values_.data();
    }

    void push_back(const t &value) {
        if (counts_ != nullptr) {
            ++counts_->pushes;
        }
        values_.push_back(value);
    }

private:
    std::vector<t> values_{};
    container_counts *counts_ = nullptr;
};

template <class t>
inline constexpr bool has_data_v = requires(t &x) {
    x.data();
};

template <class t>
inline constexpr bool has_push_back_v = requires(t &x, typename t::value_type value) {
    x.push_back(value);
};

static_assert(std::ranges::contiguous_range<contiguous_container<>>);
static_assert(std::ranges::sized_range<contiguous_container<>>);
static_assert(std::ranges::bidirectional_range<node_container<>>);
static_assert(!std::ranges::contiguous_range<node_container<>>);
static_assert(!has_data_v<node_container<>>);
static_assert(std::ranges::contiguous_range<move_only_container<>>);
static_assert(!std::copy_constructible<move_only_container<>>);
static_assert(std::ranges::contiguous_range<throwing_push_container<>>);
static_assert(std::ranges::contiguous_range<counted_container<>>);
}

namespace cf {
template <class t>
struct model_hint<archetypes::contiguous_container<t>> {
    static constexpr hint_text value{
        .assumption = "friendly contiguous, sized, copyable container baseline",
        .suggestion = "if only this model fails, inspect ordinary container logic before tightening concepts",
    };
};

template <class t>
struct model_hint<archetypes::node_container<t>> {
    static constexpr hint_text value{
        .assumption = "container is sized and iterable but not contiguous and has no data() member",
        .suggestion = "require contiguous_range or a data() member only when raw storage access is part of the contract",
    };
};

template <class t>
struct model_hint<archetypes::move_only_container<t>> {
    static constexpr hint_text value{
        .assumption = "container is movable but not copy constructible",
        .suggestion = "move or reference the container, or require copy_constructible explicitly",
    };
};

template <class t>
struct model_hint<archetypes::throwing_push_container<t>> {
    static constexpr hint_text value{
        .assumption = "push_back may fail",
        .suggestion = "handle insertion failure or document that successful insertion is required",
    };
};

template <class t>
struct model_hint<archetypes::counted_container<t>> {
    static constexpr hint_text value{
        .assumption = "iteration and insertion are observable",
        .suggestion = "inspect container_counts to detect extra traversals or insertions",
    };
};
}
