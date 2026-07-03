#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>

int main() {
    auto try_lock_assumption =
        cf::check<cf::concurrency::lockable_suite>("try_lock always succeeds", []<class tag>(tag) {
            using mutex = typename tag::type;
            mutex m;
            cf::expect(m.try_lock(), "try_lock reported contention");
        });
    assert(!try_lock_assumption.ok());
    assert(try_lock_assumption.failed() == 1);

    auto lock_assumption =
        cf::check<cf::concurrency::lockable_suite>("lock never throws", []<class tag>(tag) {
            using mutex = typename tag::type;
            mutex m;
            m.lock();
        });
    assert(!lock_assumption.ok());
    assert(lock_assumption.failed() == 1);

    auto unlock_assumption =
        cf::check<cf::concurrency::lockable_suite>("unlock never throws", []<class tag>(tag) {
            using mutex = typename tag::type;
            mutex m;
            m.unlock();
        });
    assert(!unlock_assumption.ok());
    assert(unlock_assumption.failed() == 1);
}
