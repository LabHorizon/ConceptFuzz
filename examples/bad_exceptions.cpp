#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>
#include <type_traits>

int main() {
    std::cout << cf::check<cf::exception::value_suite>(
        "bad assumption: copy construction is noexcept",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::is_nothrow_copy_constructible_v<value>, "copy construction can throw");
        }) << "\n\n";

    std::cout << cf::check<cf::exception::value_suite>(
        "bad assumption: copy assignment is noexcept",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::is_nothrow_copy_assignable_v<value>, "copy assignment can throw");
        }) << "\n\n";

    std::cout << cf::check<cf::exception::value_suite>(
        "bad assumption: equality is noexcept",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(cf::archetypes::is_nothrow_equality_comparable_v<value>, "equality can throw");
        }) << "\n\n";

    std::cout << cf::check<cf::exception::value_suite>(
        "bad assumption: ordering is noexcept",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(cf::archetypes::is_nothrow_less_comparable_v<value>, "ordering can throw");
        }) << "\n\n";

    cf::archetypes::exception_counts c;
    cf::archetypes::counted_exception_value a{c, 1};
    cf::archetypes::counted_exception_value b = a;
    cf::archetypes::counted_exception_value d;
    d = a;
    (void)(a == b);
    (void)(a < b);

    std::cout << "counted_exception_value copies: " << c.copies << '\n';
    std::cout << "counted_exception_value copy assignments: " << c.copy_assigns << '\n';
    std::cout << "counted_exception_value equality comparisons: " << c.equalities << '\n';
    std::cout << "counted_exception_value ordering comparisons: " << c.lesses << '\n';
}
