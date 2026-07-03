#pragma once

#include <conceptfuzz/core/hint.hpp>

#include <concepts>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace cf::archetypes {
class plain_string {
public:
    using value_type = char;
    using iterator = std::string::iterator;
    using const_iterator = std::string::const_iterator;

    plain_string() = default;
    plain_string(std::string_view text) : value_(text) {}

    iterator begin() noexcept {
        return value_.begin();
    }

    iterator end() noexcept {
        return value_.end();
    }

    const_iterator begin() const noexcept {
        return value_.begin();
    }

    const_iterator end() const noexcept {
        return value_.end();
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return value_.size();
    }

    [[nodiscard]] char *data() noexcept {
        return value_.data();
    }

    [[nodiscard]] const char *data() const noexcept {
        return value_.data();
    }

    [[nodiscard]] const char *c_str() const noexcept {
        return value_.c_str();
    }

    void push_back(char ch) {
        value_.push_back(ch);
    }

    plain_string &append(std::string_view text) {
        value_.append(text);
        return *this;
    }

    [[nodiscard]] std::string str() const {
        return value_;
    }

private:
    std::string value_{};
};

class non_null_terminated_string {
public:
    using value_type = char;
    using iterator = std::vector<char>::iterator;
    using const_iterator = std::vector<char>::const_iterator;

    non_null_terminated_string() = default;

    explicit non_null_terminated_string(std::string_view text)
        : value_(text.begin(), text.end()) {}

    iterator begin() noexcept {
        return value_.begin();
    }

    iterator end() noexcept {
        return value_.end();
    }

    const_iterator begin() const noexcept {
        return value_.begin();
    }

    const_iterator end() const noexcept {
        return value_.end();
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return value_.size();
    }

    [[nodiscard]] char *data() noexcept {
        return value_.data();
    }

    [[nodiscard]] const char *data() const noexcept {
        return value_.data();
    }

    void push_back(char ch) {
        value_.push_back(ch);
    }

    non_null_terminated_string &append(std::string_view text) {
        value_.insert(value_.end(), text.begin(), text.end());
        return *this;
    }

    [[nodiscard]] std::string str() const {
        return std::string(value_.begin(), value_.end());
    }

private:
    std::vector<char> value_{};
};

class move_only_string {
public:
    using value_type = char;
    using iterator = std::string::iterator;
    using const_iterator = std::string::const_iterator;

    move_only_string() = default;
    explicit move_only_string(std::string_view text) : value_(text) {}
    move_only_string(const move_only_string &) = delete;
    move_only_string &operator=(const move_only_string &) = delete;
    move_only_string(move_only_string &&) noexcept = default;
    move_only_string &operator=(move_only_string &&) noexcept = default;

    iterator begin() noexcept {
        return value_.begin();
    }

    iterator end() noexcept {
        return value_.end();
    }

    const_iterator begin() const noexcept {
        return value_.begin();
    }

    const_iterator end() const noexcept {
        return value_.end();
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return value_.size();
    }

    [[nodiscard]] char *data() noexcept {
        return value_.data();
    }

    [[nodiscard]] const char *data() const noexcept {
        return value_.data();
    }

    [[nodiscard]] const char *c_str() const noexcept {
        return value_.c_str();
    }

    void push_back(char ch) {
        value_.push_back(ch);
    }

    move_only_string &append(std::string_view text) {
        value_.append(text);
        return *this;
    }

    [[nodiscard]] std::string str() const {
        return value_;
    }

private:
    std::string value_{};
};

class throwing_append_string {
public:
    using value_type = char;
    using iterator = std::string::iterator;
    using const_iterator = std::string::const_iterator;

    throwing_append_string() = default;
    explicit throwing_append_string(std::string_view text) : value_(text) {}
    explicit throwing_append_string(bool fail) : fail_(fail) {}

    iterator begin() noexcept {
        return value_.begin();
    }

    iterator end() noexcept {
        return value_.end();
    }

    const_iterator begin() const noexcept {
        return value_.begin();
    }

    const_iterator end() const noexcept {
        return value_.end();
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return value_.size();
    }

    [[nodiscard]] char *data() noexcept {
        return value_.data();
    }

    [[nodiscard]] const char *data() const noexcept {
        return value_.data();
    }

    [[nodiscard]] const char *c_str() const noexcept {
        return value_.c_str();
    }

    void push_back(char ch) {
        if (fail_) {
            throw std::runtime_error("push_back failed");
        }
        value_.push_back(ch);
    }

    throwing_append_string &append(std::string_view text) {
        if (fail_) {
            throw std::runtime_error("append failed");
        }
        value_.append(text);
        return *this;
    }

    [[nodiscard]] std::string str() const {
        return value_;
    }

private:
    std::string value_{};
    bool fail_ = true;
};

struct string_counts {
    int begins = 0;
    int ends = 0;
    int sizes = 0;
    int data_calls = 0;
    int c_str_calls = 0;
    int appends = 0;
};

class counted_string {
public:
    using value_type = char;
    using iterator = std::string::iterator;
    using const_iterator = std::string::const_iterator;

    counted_string() = default;
    explicit counted_string(std::string_view text) : value_(text) {}
    explicit counted_string(string_counts &counts) : counts_(&counts) {}
    counted_string(string_counts &counts, std::string_view text)
        : value_(text), counts_(&counts) {}

    iterator begin() noexcept {
        if (counts_ != nullptr) {
            ++counts_->begins;
        }
        return value_.begin();
    }

    iterator end() noexcept {
        if (counts_ != nullptr) {
            ++counts_->ends;
        }
        return value_.end();
    }

    const_iterator begin() const noexcept {
        return value_.begin();
    }

    const_iterator end() const noexcept {
        return value_.end();
    }

    [[nodiscard]] std::size_t size() const noexcept {
        if (counts_ != nullptr) {
            ++counts_->sizes;
        }
        return value_.size();
    }

    [[nodiscard]] char *data() noexcept {
        if (counts_ != nullptr) {
            ++counts_->data_calls;
        }
        return value_.data();
    }

    [[nodiscard]] const char *data() const noexcept {
        return value_.data();
    }

    [[nodiscard]] const char *c_str() const noexcept {
        if (counts_ != nullptr) {
            ++counts_->c_str_calls;
        }
        return value_.c_str();
    }

    void push_back(char ch) {
        if (counts_ != nullptr) {
            ++counts_->appends;
        }
        value_.push_back(ch);
    }

    counted_string &append(std::string_view text) {
        if (counts_ != nullptr) {
            ++counts_->appends;
        }
        value_.append(text);
        return *this;
    }

    [[nodiscard]] std::string str() const {
        return value_;
    }

private:
    std::string value_{};
    string_counts *counts_ = nullptr;
};

template <class t>
inline constexpr bool has_c_str_v = requires(const t &x) {
    { x.c_str() } -> std::convertible_to<const char *>;
};

template <class t>
inline constexpr bool is_string_like_v = requires(t &x, const t &cx, char ch, std::string_view text) {
    typename t::value_type;
    requires std::same_as<typename t::value_type, char>;
    x.begin();
    x.end();
    cx.begin();
    cx.end();
    { cx.size() } -> std::convertible_to<std::size_t>;
    x.data();
    x.push_back(ch);
    x.append(text);
};

static_assert(is_string_like_v<plain_string>);
static_assert(is_string_like_v<non_null_terminated_string>);
static_assert(is_string_like_v<move_only_string>);
static_assert(is_string_like_v<throwing_append_string>);
static_assert(is_string_like_v<counted_string>);
static_assert(has_c_str_v<plain_string>);
static_assert(!has_c_str_v<non_null_terminated_string>);
static_assert(!std::copy_constructible<move_only_string>);
}

namespace cf {
template <>
struct model_hint<archetypes::plain_string> {
    static constexpr hint_text value{
        .assumption = "friendly string-like baseline with contiguous storage and c_str",
        .suggestion = "if only this model fails, inspect ordinary string logic first",
    };
};

template <>
struct model_hint<archetypes::non_null_terminated_string> {
    static constexpr hint_text value{
        .assumption = "string-like storage is contiguous but not exposed as a null-terminated C string",
        .suggestion = "require c_str only when null-terminated interop is part of the contract",
    };
};

template <>
struct model_hint<archetypes::move_only_string> {
    static constexpr hint_text value{
        .assumption = "string-like value is movable but not copy constructible",
        .suggestion = "avoid copying string-like objects or require copy_constructible explicitly",
    };
};

template <>
struct model_hint<archetypes::throwing_append_string> {
    static constexpr hint_text value{
        .assumption = "append and push_back may fail",
        .suggestion = "handle growth failure or document that mutation is required to succeed",
    };
};

template <>
struct model_hint<archetypes::counted_string> {
    static constexpr hint_text value{
        .assumption = "string-like observation and mutation are observable",
        .suggestion = "inspect string_counts to detect repeated scans, data access, or appends",
    };
};
}
