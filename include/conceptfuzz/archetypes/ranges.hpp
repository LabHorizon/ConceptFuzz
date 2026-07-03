#pragma once

#include <conceptfuzz/core/hint.hpp>

#include <array>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <type_traits>
#include <utility>

namespace cf::archetypes {
template <class iter>
struct non_common_sentinel {
    iter last{};
};

template <class iter>
constexpr bool operator==(const iter &it, const non_common_sentinel<iter> &sent) {
    return it == sent.last;
}

template <class iter>
constexpr bool operator==(const non_common_sentinel<iter> &sent, const iter &it) {
    return it == sent;
}

template <class t>
class ref_input_iterator {
public:
    using iterator_concept = std::input_iterator_tag;
    using iterator_category = std::input_iterator_tag;
    using value_type = std::remove_cv_t<t>;
    using difference_type = std::ptrdiff_t;

    constexpr ref_input_iterator() = default;
    explicit constexpr ref_input_iterator(t *ptr) : ptr_(ptr) {}

    constexpr t &operator*() const {
        return *ptr_;
    }

    constexpr ref_input_iterator &operator++() {
        ++ptr_;
        return *this;
    }

    constexpr void operator++(int) {
        ++*this;
    }

    friend constexpr bool operator==(const ref_input_iterator &, const ref_input_iterator &) =
        default;

private:
    t *ptr_ = nullptr;
};

template <class t>
class value_input_iterator {
public:
    using iterator_concept = std::input_iterator_tag;
    using iterator_category = std::input_iterator_tag;
    using value_type = std::remove_cv_t<t>;
    using difference_type = std::ptrdiff_t;

    constexpr value_input_iterator() = default;
    explicit constexpr value_input_iterator(t *ptr) : ptr_(ptr) {}

    constexpr value_type operator*() const {
        return *ptr_;
    }

    constexpr value_input_iterator &operator++() {
        ++ptr_;
        return *this;
    }

    constexpr void operator++(int) {
        ++*this;
    }

    friend constexpr bool operator==(const value_input_iterator &, const value_input_iterator &) =
        default;

private:
    t *ptr_ = nullptr;
};

template <class t>
class proxy_ref {
public:
    constexpr proxy_ref() = default;
    explicit constexpr proxy_ref(t *ptr) : ptr_(ptr) {}

    constexpr operator t() const {
        return *ptr_;
    }

    constexpr proxy_ref &operator=(const t &value) {
        *ptr_ = value;
        return *this;
    }

private:
    t *ptr_ = nullptr;
};

template <class t>
class proxy_input_iterator {
public:
    using iterator_concept = std::input_iterator_tag;
    using iterator_category = std::input_iterator_tag;
    using value_type = std::remove_cv_t<t>;
    using difference_type = std::ptrdiff_t;

    constexpr proxy_input_iterator() = default;
    explicit constexpr proxy_input_iterator(t *ptr) : ptr_(ptr) {}

    constexpr proxy_ref<t> operator*() const {
        return proxy_ref<t>(ptr_);
    }

    constexpr proxy_input_iterator &operator++() {
        ++ptr_;
        return *this;
    }

    constexpr void operator++(int) {
        ++*this;
    }

    friend constexpr bool operator==(const proxy_input_iterator &, const proxy_input_iterator &) =
        default;

private:
    t *ptr_ = nullptr;
};

template <class t>
class ref_forward_iterator {
public:
    using iterator_concept = std::forward_iterator_tag;
    using iterator_category = std::forward_iterator_tag;
    using value_type = std::remove_cv_t<t>;
    using difference_type = std::ptrdiff_t;

    constexpr ref_forward_iterator() = default;
    explicit constexpr ref_forward_iterator(t *ptr) : ptr_(ptr) {}

    constexpr t &operator*() const {
        return *ptr_;
    }

    constexpr ref_forward_iterator &operator++() {
        ++ptr_;
        return *this;
    }

    constexpr ref_forward_iterator operator++(int) {
        auto old = *this;
        ++*this;
        return old;
    }

    friend constexpr bool operator==(const ref_forward_iterator &, const ref_forward_iterator &) =
        default;

private:
    t *ptr_ = nullptr;
};

template <class t = int, std::size_t n = 4>
class common_input_range {
public:
    using value_type = t;
    using iterator = ref_input_iterator<t>;

    constexpr common_input_range() = default;
    explicit constexpr common_input_range(std::array<t, n> values) : values_(std::move(values)) {}

    constexpr iterator begin() {
        return iterator(values_.data());
    }

    constexpr iterator end() {
        return iterator(values_.data() + values_.size());
    }

private:
    std::array<t, n> values_{};
};

template <class t = int, std::size_t n = 4>
class non_common_input_range {
public:
    using value_type = t;
    using iterator = ref_input_iterator<t>;
    using sentinel = non_common_sentinel<iterator>;

    constexpr non_common_input_range() = default;
    explicit constexpr non_common_input_range(std::array<t, n> values) : values_(std::move(values)) {}

    constexpr iterator begin() {
        return iterator(values_.data());
    }

    constexpr sentinel end() {
        return sentinel{iterator(values_.data() + values_.size())};
    }

private:
    std::array<t, n> values_{};
};

template <class t = int, std::size_t n = 4>
class value_input_range {
public:
    using value_type = t;
    using iterator = value_input_iterator<t>;

    constexpr value_input_range() = default;
    explicit constexpr value_input_range(std::array<t, n> values) : values_(std::move(values)) {}

    constexpr iterator begin() {
        return iterator(values_.data());
    }

    constexpr iterator end() {
        return iterator(values_.data() + values_.size());
    }

private:
    std::array<t, n> values_{};
};

template <class t = int, std::size_t n = 4>
class sized_input_range {
public:
    using value_type = t;
    using iterator = ref_input_iterator<t>;

    constexpr sized_input_range() = default;
    explicit constexpr sized_input_range(std::array<t, n> values) : values_(std::move(values)) {}

    constexpr iterator begin() {
        return iterator(values_.data());
    }

    constexpr iterator end() {
        return iterator(values_.data() + values_.size());
    }

    [[nodiscard]] constexpr std::size_t size() const noexcept {
        return values_.size();
    }

private:
    std::array<t, n> values_{};
};

template <class t = int, std::size_t n = 4>
class sized_non_common_input_range {
public:
    using value_type = t;
    using iterator = ref_input_iterator<t>;
    using sentinel = non_common_sentinel<iterator>;

    constexpr sized_non_common_input_range() = default;
    explicit constexpr sized_non_common_input_range(std::array<t, n> values)
        : values_(std::move(values)) {}

    constexpr iterator begin() {
        return iterator(values_.data());
    }

    constexpr sentinel end() {
        return sentinel{iterator(values_.data() + values_.size())};
    }

    [[nodiscard]] constexpr std::size_t size() const noexcept {
        return values_.size();
    }

private:
    std::array<t, n> values_{};
};

template <class t = int, std::size_t n = 4>
class move_only_input_range {
public:
    using value_type = t;
    using iterator = ref_input_iterator<t>;
    using sentinel = non_common_sentinel<iterator>;

    constexpr move_only_input_range() = default;
    explicit constexpr move_only_input_range(std::array<t, n> values) : values_(std::move(values)) {}

    move_only_input_range(const move_only_input_range &) = delete;
    move_only_input_range &operator=(const move_only_input_range &) = delete;
    constexpr move_only_input_range(move_only_input_range &&) = default;
    constexpr move_only_input_range &operator=(move_only_input_range &&) = default;

    constexpr iterator begin() {
        return iterator(values_.data());
    }

    constexpr sentinel end() {
        return sentinel{iterator(values_.data() + values_.size())};
    }

private:
    std::array<t, n> values_{};
};

template <class t = int, std::size_t n = 4>
class single_pass_input_range {
public:
    using value_type = t;
    using iterator = ref_input_iterator<t>;
    using sentinel = non_common_sentinel<iterator>;

    constexpr single_pass_input_range() = default;
    explicit constexpr single_pass_input_range(std::array<t, n> values) : values_(std::move(values)) {}

    constexpr iterator begin() {
        if (begun_) {
            return iterator(values_.data() + values_.size());
        }
        begun_ = true;
        return iterator(values_.data());
    }

    constexpr sentinel end() {
        return sentinel{iterator(values_.data() + values_.size())};
    }

private:
    std::array<t, n> values_{};
    bool begun_ = false;
};

template <class t = int, std::size_t n = 4>
class proxy_input_range {
public:
    using value_type = t;
    using iterator = proxy_input_iterator<t>;

    constexpr proxy_input_range() = default;
    explicit constexpr proxy_input_range(std::array<t, n> values) : values_(std::move(values)) {}

    constexpr iterator begin() {
        return iterator(values_.data());
    }

    constexpr iterator end() {
        return iterator(values_.data() + values_.size());
    }

private:
    std::array<t, n> values_{};
};

template <class t = int, std::size_t n = 4>
class move_only_input_view : public std::ranges::view_base {
public:
    using value_type = t;
    using iterator = ref_input_iterator<t>;
    using sentinel = non_common_sentinel<iterator>;

    constexpr move_only_input_view() = default;
    explicit constexpr move_only_input_view(std::array<t, n> values) : values_(std::move(values)) {}

    move_only_input_view(const move_only_input_view &) = delete;
    move_only_input_view &operator=(const move_only_input_view &) = delete;
    constexpr move_only_input_view(move_only_input_view &&) = default;
    constexpr move_only_input_view &operator=(move_only_input_view &&) = default;

    constexpr iterator begin() {
        return iterator(values_.data());
    }

    constexpr sentinel end() {
        return sentinel{iterator(values_.data() + values_.size())};
    }

private:
    std::array<t, n> values_{};
};

template <class t = int, std::size_t n = 4>
class borrowed_input_view : public std::ranges::view_base {
public:
    using value_type = t;
    using iterator = ref_input_iterator<t>;

    borrowed_input_view() = default;

    explicit borrowed_input_view(std::array<t, n> values) {
        storage_ = std::move(values);
    }

    iterator begin() const {
        return iterator(storage_.data());
    }

    iterator end() const {
        return iterator(storage_.data() + storage_.size());
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return storage_.size();
    }

private:
    // Borrowed semantics require the elements to outlive the view object, so
    // storage is static: every view of the same instantiation shares it, and
    // constructing a new view overwrites the previous contents.
    inline static std::array<t, n> storage_{};
};

template <class t = int, std::size_t n = 4>
class non_borrowed_input_view : public std::ranges::view_base {
public:
    using value_type = t;
    using iterator = ref_input_iterator<t>;

    constexpr non_borrowed_input_view() = default;
    explicit constexpr non_borrowed_input_view(std::array<t, n> values) : values_(std::move(values)) {}

    constexpr iterator begin() {
        return iterator(values_.data());
    }

    constexpr iterator end() {
        return iterator(values_.data() + values_.size());
    }

private:
    std::array<t, n> values_{};
};

template <class t = int, std::size_t n = 4>
class common_forward_range {
public:
    using value_type = t;
    using iterator = ref_forward_iterator<t>;

    constexpr common_forward_range() = default;
    explicit constexpr common_forward_range(std::array<t, n> values) : values_(std::move(values)) {}

    constexpr iterator begin() {
        return iterator(values_.data());
    }

    constexpr iterator end() {
        return iterator(values_.data() + values_.size());
    }

private:
    std::array<t, n> values_{};
};

template <class t = int, std::size_t n = 4>
class non_common_forward_range {
public:
    using value_type = t;
    using iterator = ref_forward_iterator<t>;
    using sentinel = non_common_sentinel<iterator>;

    constexpr non_common_forward_range() = default;
    explicit constexpr non_common_forward_range(std::array<t, n> values) : values_(std::move(values)) {}

    constexpr iterator begin() {
        return iterator(values_.data());
    }

    constexpr sentinel end() {
        return sentinel{iterator(values_.data() + values_.size())};
    }

private:
    std::array<t, n> values_{};
};

static_assert(std::input_iterator<ref_input_iterator<int>>);
static_assert(std::input_iterator<value_input_iterator<int>>);
static_assert(std::input_iterator<proxy_input_iterator<int>>);
static_assert(std::forward_iterator<ref_forward_iterator<int>>);
static_assert(std::sentinel_for<non_common_sentinel<ref_input_iterator<int>>, ref_input_iterator<int>>);
static_assert(std::sentinel_for<non_common_sentinel<ref_forward_iterator<int>>, ref_forward_iterator<int>>);
static_assert(std::ranges::input_range<common_input_range<>>);
static_assert(std::ranges::common_range<common_input_range<>>);
static_assert(std::ranges::input_range<non_common_input_range<>>);
static_assert(!std::ranges::common_range<non_common_input_range<>>);
static_assert(std::ranges::input_range<value_input_range<>>);
static_assert(std::ranges::input_range<sized_input_range<>>);
static_assert(std::ranges::sized_range<sized_input_range<>>);
static_assert(std::ranges::common_range<sized_input_range<>>);
static_assert(std::ranges::input_range<sized_non_common_input_range<>>);
static_assert(std::ranges::sized_range<sized_non_common_input_range<>>);
static_assert(!std::ranges::common_range<sized_non_common_input_range<>>);
static_assert(std::ranges::input_range<move_only_input_range<>>);
static_assert(!std::copy_constructible<move_only_input_range<>>);
static_assert(std::ranges::input_range<single_pass_input_range<>>);
static_assert(!std::ranges::forward_range<single_pass_input_range<>>);
static_assert(std::ranges::input_range<proxy_input_range<>>);
static_assert(!std::is_lvalue_reference_v<std::ranges::range_reference_t<proxy_input_range<>>>);
static_assert(std::ranges::input_range<move_only_input_view<>>);
static_assert(std::ranges::view<move_only_input_view<>>);
static_assert(!std::copy_constructible<move_only_input_view<>>);
static_assert(std::ranges::input_range<borrowed_input_view<>>);
static_assert(std::ranges::view<borrowed_input_view<>>);
static_assert(std::ranges::sized_range<borrowed_input_view<>>);
static_assert(std::ranges::input_range<non_borrowed_input_view<>>);
static_assert(std::ranges::view<non_borrowed_input_view<>>);
static_assert(!std::ranges::borrowed_range<non_borrowed_input_view<>>);
static_assert(std::ranges::forward_range<common_forward_range<>>);
static_assert(std::ranges::common_range<common_forward_range<>>);
static_assert(std::ranges::forward_range<non_common_forward_range<>>);
static_assert(!std::ranges::common_range<non_common_forward_range<>>);
}

namespace std::ranges {
template <class t, std::size_t n>
inline constexpr bool enable_borrowed_range<cf::archetypes::borrowed_input_view<t, n>> = true;
}

static_assert(std::ranges::borrowed_range<cf::archetypes::borrowed_input_view<>>);
static_assert(!std::ranges::borrowed_range<cf::archetypes::non_borrowed_input_view<>>);

namespace cf {
template <class t, std::size_t n>
struct model_hint<archetypes::common_input_range<t, n>> {
    static constexpr hint_text value{
        .assumption = "friendly common input range baseline",
        .suggestion = "if only this model fails, inspect the algorithm logic before tightening concepts",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::non_common_input_range<t, n>> {
    static constexpr hint_text value{
        .assumption = "begin and end have different types",
        .suggestion = "use sentinel-aware iteration or require std::ranges::common_range",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::value_input_range<t, n>> {
    static constexpr hint_text value{
        .assumption = "dereference yields a value instead of an lvalue reference",
        .suggestion = "use iter_reference_t/range_reference_t without assuming T&",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::sized_input_range<t, n>> {
    static constexpr hint_text value{
        .assumption = "range has a cheap size but is still only an input range",
        .suggestion = "separate sized_range requirements from forward_range or common_range requirements",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::sized_non_common_input_range<t, n>> {
    static constexpr hint_text value{
        .assumption = "range is sized but begin and end still have different types",
        .suggestion = "do not infer common_range from sized_range; use sentinel-aware iteration",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::move_only_input_range<t, n>> {
    static constexpr hint_text value{
        .assumption = "range is move-only and has a non-common sentinel",
        .suggestion = "avoid copying ranges; require common_range only when same-type end is needed",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::single_pass_input_range<t, n>> {
    static constexpr hint_text value{
        .assumption = "input ranges may be single-pass and cannot be consumed twice",
        .suggestion = "cache the values or require std::ranges::forward_range for multi-pass algorithms",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::proxy_input_range<t, n>> {
    static constexpr hint_text value{
        .assumption = "dereference yields a proxy object instead of a real reference",
        .suggestion = "avoid requiring T&; use common_reference_t or ranges customization points",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::move_only_input_view<t, n>> {
    static constexpr hint_text value{
        .assumption = "view is move-only and has a non-common sentinel",
        .suggestion = "accept views by forwarding reference and avoid storing copies unless required",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::borrowed_input_view<t, n>> {
    static constexpr hint_text value{
        .assumption = "iterators can safely outlive this temporary range",
        .suggestion = "use borrowed_range when returning iterators derived from forwarding range arguments",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::non_borrowed_input_view<t, n>> {
    static constexpr hint_text value{
        .assumption = "iterators dangle when produced from this temporary range",
        .suggestion = "return borrowed_iterator_t or constrain temporary-returning APIs with borrowed_range",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::common_forward_range<t, n>> {
    static constexpr hint_text value{
        .assumption = "friendly reusable common forward range baseline",
        .suggestion = "if this fails, the issue is likely not a range-boundary assumption",
    };
};

template <class t, std::size_t n>
struct model_hint<archetypes::non_common_forward_range<t, n>> {
    static constexpr hint_text value{
        .assumption = "forward range is reusable but begin/end still have different types",
        .suggestion = "separate multi-pass requirements from common_range requirements",
    };
};
}
