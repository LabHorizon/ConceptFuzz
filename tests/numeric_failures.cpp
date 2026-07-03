#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>

int main() {
    auto conversion_assumption =
        cf::check<cf::numeric::arithmetic_suite>("numeric value implicitly converts to int", []<class tag>(tag) {
            using number = typename tag::type;
            cf::expect(cf::archetypes::is_implicitly_int_convertible_v<number>, "conversion is explicit");
        });
    assert(!conversion_assumption.ok());
    assert(conversion_assumption.failed() == 1);

    auto copy_assumption =
        cf::check<cf::numeric::arithmetic_suite>("numeric value is copyable", []<class tag>(tag) {
            using number = typename tag::type;
            cf::expect(std::copy_constructible<number>, "numeric value is move-only");
        });
    assert(!copy_assumption.ok());
    assert(copy_assumption.failed() == 1);

    auto division_assumption =
        cf::check<cf::numeric::arithmetic_suite>("division by nonzero succeeds", []<class tag>(tag) {
            using number = typename tag::type;
            number a{8};
            number b{2};
            (void)(a / b);
        });
    assert(!division_assumption.ok());
    assert(division_assumption.failed() == 1);
}
