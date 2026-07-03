#pragma once

#include <conceptfuzz/core/hint.hpp>

#include <concepts>
#include <stdexcept>

namespace cf::archetypes {
struct lock_counts {
    int locks = 0;
    int unlocks = 0;
    int try_locks = 0;
    int failed_try_locks = 0;
};

class regular_mutex {
public:
    regular_mutex() = default;
    regular_mutex(const regular_mutex &) = delete;
    regular_mutex &operator=(const regular_mutex &) = delete;

    void lock() noexcept {
        locked_ = true;
    }

    void unlock() noexcept {
        locked_ = false;
    }

    bool try_lock() noexcept {
        if (locked_) {
            return false;
        }
        locked_ = true;
        return true;
    }

    [[nodiscard]] bool locked() const noexcept {
        return locked_;
    }

private:
    bool locked_ = false;
};

class failing_try_lock_mutex {
public:
    failing_try_lock_mutex() = default;
    failing_try_lock_mutex(const failing_try_lock_mutex &) = delete;
    failing_try_lock_mutex &operator=(const failing_try_lock_mutex &) = delete;

    void lock() noexcept {
        locked_ = true;
    }

    void unlock() noexcept {
        locked_ = false;
    }

    bool try_lock() noexcept {
        return false;
    }

    [[nodiscard]] bool locked() const noexcept {
        return locked_;
    }

private:
    bool locked_ = false;
};

class throwing_lock_mutex {
public:
    throwing_lock_mutex() = default;
    throwing_lock_mutex(const throwing_lock_mutex &) = delete;
    throwing_lock_mutex &operator=(const throwing_lock_mutex &) = delete;

    void lock() {
        throw std::runtime_error("lock failed");
    }

    void unlock() noexcept {
        locked_ = false;
    }

    bool try_lock() noexcept {
        locked_ = true;
        return true;
    }

    [[nodiscard]] bool locked() const noexcept {
        return locked_;
    }

private:
    bool locked_ = false;
};

class throwing_unlock_mutex {
public:
    throwing_unlock_mutex() = default;
    throwing_unlock_mutex(const throwing_unlock_mutex &) = delete;
    throwing_unlock_mutex &operator=(const throwing_unlock_mutex &) = delete;

    void lock() noexcept {
        locked_ = true;
    }

    void unlock() {
        throw std::runtime_error("unlock failed");
    }

    bool try_lock() noexcept {
        if (locked_) {
            return false;
        }
        locked_ = true;
        return true;
    }

    [[nodiscard]] bool locked() const noexcept {
        return locked_;
    }

private:
    bool locked_ = false;
};

class counted_mutex {
public:
    counted_mutex() = default;
    counted_mutex(const counted_mutex &) = delete;
    counted_mutex &operator=(const counted_mutex &) = delete;

    explicit counted_mutex(lock_counts &counts) : counts_(&counts) {}

    void lock() noexcept {
        if (counts_ != nullptr) {
            ++counts_->locks;
        }
        locked_ = true;
    }

    void unlock() noexcept {
        if (counts_ != nullptr) {
            ++counts_->unlocks;
        }
        locked_ = false;
    }

    bool try_lock() noexcept {
        if (counts_ != nullptr) {
            ++counts_->try_locks;
        }
        if (locked_) {
            if (counts_ != nullptr) {
                ++counts_->failed_try_locks;
            }
            return false;
        }
        locked_ = true;
        return true;
    }

    [[nodiscard]] bool locked() const noexcept {
        return locked_;
    }

private:
    lock_counts *counts_ = nullptr;
    bool locked_ = false;
};

template <class t>
inline constexpr bool is_basic_lockable_v = requires(t &x) {
    x.lock();
    x.unlock();
};

template <class t>
inline constexpr bool is_try_lockable_v = is_basic_lockable_v<t> && requires(t &x) {
    { x.try_lock() } -> std::convertible_to<bool>;
};

static_assert(is_try_lockable_v<regular_mutex>);
static_assert(is_try_lockable_v<failing_try_lock_mutex>);
static_assert(is_try_lockable_v<throwing_lock_mutex>);
static_assert(is_try_lockable_v<throwing_unlock_mutex>);
static_assert(is_try_lockable_v<counted_mutex>);
static_assert(!std::copy_constructible<regular_mutex>);
static_assert(!std::copy_constructible<counted_mutex>);
}

namespace cf {
template <>
struct model_hint<archetypes::regular_mutex> {
    static constexpr hint_text value{
        .assumption = "friendly non-copyable lockable baseline",
        .suggestion = "if only this model fails, inspect ordinary lock/unlock control flow first",
    };
};

template <>
struct model_hint<archetypes::failing_try_lock_mutex> {
    static constexpr hint_text value{
        .assumption = "try_lock may report contention instead of acquiring the lock",
        .suggestion = "handle the false path from try_lock instead of assuming immediate acquisition",
    };
};

template <>
struct model_hint<archetypes::throwing_lock_mutex> {
    static constexpr hint_text value{
        .assumption = "lock acquisition may fail",
        .suggestion = "handle lock exceptions or require a stronger nothrow locking contract",
    };
};

template <>
struct model_hint<archetypes::throwing_unlock_mutex> {
    static constexpr hint_text value{
        .assumption = "unlock may fail for a generic lockable-like model",
        .suggestion = "require a nothrow unlock contract before relying on destructor-based cleanup",
    };
};

template <>
struct model_hint<archetypes::counted_mutex> {
    static constexpr hint_text value{
        .assumption = "lock, unlock, and try_lock calls are observable",
        .suggestion = "inspect lock_counts to detect extra acquisition attempts or missed unlocks",
    };
};
}
