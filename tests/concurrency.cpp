#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <stdexcept>

using regular_mutex = cf::archetypes::regular_mutex;
using failing_try_lock_mutex = cf::archetypes::failing_try_lock_mutex;
using throwing_lock_mutex = cf::archetypes::throwing_lock_mutex;
using throwing_unlock_mutex = cf::archetypes::throwing_unlock_mutex;
using counted_mutex = cf::archetypes::counted_mutex;
using lock_counts = cf::archetypes::lock_counts;

static_assert(cf::archetypes::is_try_lockable_v<regular_mutex>);
static_assert(cf::archetypes::is_try_lockable_v<failing_try_lock_mutex>);
static_assert(cf::archetypes::is_try_lockable_v<throwing_lock_mutex>);
static_assert(cf::archetypes::is_try_lockable_v<throwing_unlock_mutex>);
static_assert(cf::archetypes::is_try_lockable_v<counted_mutex>);
static_assert(!std::copy_constructible<regular_mutex>);
static_assert(!std::copy_constructible<counted_mutex>);
static_assert(cf::suite_size_v<cf::concurrency::lockable_suite> == 5);
static_assert(cf::suite_size_v<cf::concurrency::all_suite> == 5);
static_assert(cf::suite_size_v<cf::concurrency::suite> == 5);

int main() {
    int n = 0;
    cf::for_each_model<cf::concurrency::lockable_suite>([&]<class tag>(tag) {
        using mutex = typename tag::type;
        static_assert(cf::archetypes::is_basic_lockable_v<mutex>);
        static_assert(cf::archetypes::is_try_lockable_v<mutex>);
        static_assert(!std::copy_constructible<mutex>);
        ++n;
    });
    assert(n == 5);

    regular_mutex m;
    assert(m.try_lock());
    assert(!m.try_lock());
    assert(m.locked());
    m.unlock();
    assert(!m.locked());

    failing_try_lock_mutex f;
    assert(!f.try_lock());
    f.lock();
    assert(f.locked());
    f.unlock();
    assert(!f.locked());

    bool lock_caught = false;
    throwing_lock_mutex tl;
    try {
        tl.lock();
    } catch (const std::runtime_error &) {
        lock_caught = true;
    }
    assert(lock_caught);

    bool unlock_caught = false;
    throwing_unlock_mutex tu;
    tu.lock();
    try {
        tu.unlock();
    } catch (const std::runtime_error &) {
        unlock_caught = true;
    }
    assert(unlock_caught);

    lock_counts c;
    counted_mutex counted{c};
    assert(counted.try_lock());
    assert(!counted.try_lock());
    counted.unlock();
    counted.lock();
    counted.unlock();
    assert(c.try_locks == 2);
    assert(c.failed_try_locks == 1);
    assert(c.locks == 1);
    assert(c.unlocks == 2);
}
