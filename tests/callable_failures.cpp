#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <type_traits>

int main() {
    auto copy_assumption =
        cf::check<cf::callable::invocable_suite>("callable can be copied", []<class tag>(tag) {
            using fn = typename tag::type;
            cf::expect(std::copy_constructible<fn>, "callable is move-only");
        });
    assert(!copy_assumption.ok());
    assert(copy_assumption.failed() == 1);

    auto const_call_assumption =
        cf::check<cf::callable::invocable_suite>("callable can be invoked through const", []<class tag>(tag) {
            using fn = typename tag::type;
            cf::expect(std::invocable<const fn &, int>, "call operator is non-const");
        });
    assert(!const_call_assumption.ok());
    assert(const_call_assumption.failed() == 1);

    auto rvalue_call_assumption =
        cf::check<cf::callable::invocable_suite>("callable can be invoked as rvalue", []<class tag>(tag) {
            using fn = typename tag::type;
            cf::expect(std::invocable<fn &&, int>, "call operator is lvalue-only");
        });
    assert(!rvalue_call_assumption.ok());
    assert(rvalue_call_assumption.failed() == 1);

    auto noexcept_assumption =
        cf::check<cf::callable::invocable_suite>("callable invocation is noexcept", []<class tag>(tag) {
            using fn = typename tag::type;
            cf::expect(std::is_nothrow_invocable_v<fn &, int>, "invocation can throw");
        });
    assert(!noexcept_assumption.ok());
    assert(noexcept_assumption.failed() == 1);

    cf::archetypes::call_counts c;
    cf::archetypes::counted_callable f{c};
    auto g = f;
    assert(g(2) == 3);
    assert(c.copies == 1);
    assert(c.calls == 1);
}
