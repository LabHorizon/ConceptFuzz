#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>
#include <type_traits>

template <class fn>
int call_by_value(fn f, int x) {
    return f(x);
}

int main() {
    std::cout << cf::check<cf::callable::invocable_suite>(
        "bad assumption: callables are copyable",
        []<class tag>(tag) {
            using fn = typename tag::type;
            cf::expect(std::copy_constructible<fn>, "callable is move-only");
        }) << "\n\n";

    std::cout << cf::check<cf::callable::invocable_suite>(
        "bad assumption: callables can be invoked through const",
        []<class tag>(tag) {
            using fn = typename tag::type;
            cf::expect(std::invocable<const fn &, int>, "call operator is non-const");
        }) << "\n\n";

    std::cout << cf::check<cf::callable::invocable_suite>(
        "bad assumption: callables can be invoked as rvalues",
        []<class tag>(tag) {
            using fn = typename tag::type;
            cf::expect(std::invocable<fn &&, int>, "call operator is lvalue-only");
        }) << "\n\n";

    std::cout << cf::check<cf::callable::invocable_suite>(
        "bad assumption: callable invocation is noexcept",
        []<class tag>(tag) {
            using fn = typename tag::type;
            cf::expect(std::is_nothrow_invocable_v<fn &, int>, "invocation can throw");
        }) << "\n\n";

    cf::archetypes::call_counts c;
    cf::archetypes::counted_callable f{c};
    std::cout << "counted_callable call_by_value result: " << call_by_value(f, 4) << '\n';
    std::cout << "copies observed: " << c.copies << '\n';
    std::cout << "calls observed: " << c.calls << '\n';
}
