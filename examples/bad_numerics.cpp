#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>
#include <type_traits>

int main() {
    std::cout << cf::check<cf::numeric::arithmetic_suite>(
        "bad assumption: numeric values implicitly convert to int",
        []<class tag>(tag) {
            using number = typename tag::type;
            cf::expect(cf::archetypes::is_implicitly_int_convertible_v<number>, "conversion is explicit");
        }) << "\n\n";

    std::cout << cf::check<cf::numeric::arithmetic_suite>(
        "bad assumption: numeric values are copyable",
        []<class tag>(tag) {
            using number = typename tag::type;
            cf::expect(std::copy_constructible<number>, "numeric value is move-only");
        }) << "\n\n";

    std::cout << cf::check<cf::numeric::arithmetic_suite>(
        "bad assumption: division by nonzero cannot fail",
        []<class tag>(tag) {
            using number = typename tag::type;
            number a{8};
            number b{2};
            (void)(a / b);
        }) << "\n\n";

    cf::archetypes::number_counts c;
    cf::archetypes::counted_number x{c, 8};
    cf::archetypes::counted_number y{c, 2};
    (void)(x + y);
    (void)(x - y);
    (void)(x * y);
    (void)(x / y);
    (void)(x == y);
    (void)(x < y);
    (void)static_cast<int>(x);

    std::cout << "counted_number adds: " << c.adds << '\n';
    std::cout << "counted_number subs: " << c.subs << '\n';
    std::cout << "counted_number muls: " << c.muls << '\n';
    std::cout << "counted_number divs: " << c.divs << '\n';
    std::cout << "counted_number comparisons: " << c.comparisons << '\n';
    std::cout << "counted_number conversions: " << c.conversions << '\n';
}
