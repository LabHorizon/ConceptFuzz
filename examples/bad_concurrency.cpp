#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>

int main() {
    std::cout << cf::check<cf::concurrency::lockable_suite>(
        "bad assumption: try_lock always succeeds",
        []<class tag>(tag) {
            using mutex = typename tag::type;
            mutex m;
            cf::expect(m.try_lock(), "try_lock reported contention");
        }) << "\n\n";

    std::cout << cf::check<cf::concurrency::lockable_suite>(
        "bad assumption: lock never throws",
        []<class tag>(tag) {
            using mutex = typename tag::type;
            mutex m;
            m.lock();
        }) << "\n\n";

    std::cout << cf::check<cf::concurrency::lockable_suite>(
        "bad assumption: unlock never throws",
        []<class tag>(tag) {
            using mutex = typename tag::type;
            mutex m;
            m.unlock();
        }) << "\n\n";

    cf::archetypes::lock_counts c;
    cf::archetypes::counted_mutex m{c};
    (void)m.try_lock();
    (void)m.try_lock();
    m.unlock();
    m.lock();
    m.unlock();

    std::cout << "counted_mutex try_lock calls: " << c.try_locks << '\n';
    std::cout << "counted_mutex failed try_lock calls: " << c.failed_try_locks << '\n';
    std::cout << "counted_mutex lock calls: " << c.locks << '\n';
    std::cout << "counted_mutex unlock calls: " << c.unlocks << '\n';
}
