#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>
#include <type_traits>

template <class value>
value clone(value x) {
    return x;
}

int main() {
    std::cout << cf::check<cf::regular::value_suite>(
        "bad assumption: values are copyable",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::copy_constructible<value>, "value is move-only");
        }) << "\n\n";

    std::cout << cf::check<cf::regular::value_suite>(
        "bad assumption: values are default constructible",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::default_initializable<value>, "value has no default constructor");
        }) << "\n\n";

    std::cout << cf::check<cf::regular::value_suite>(
        "bad assumption: values implicitly convert to int",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::is_convertible_v<value, int>, "value requires explicit conversion");
        }) << "\n\n";

    std::cout << cf::check<cf::regular::value_suite>(
        "bad assumption: moves are noexcept",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::is_nothrow_move_constructible_v<value>, "move construction can throw");
        }) << "\n\n";

    cf::archetypes::value_counts counts;
    cf::archetypes::counted_copy_value x{counts, 1};
    auto y = clone(x);
    std::cout << "counted_copy_value clone result: " << y.value() << '\n';
    std::cout << "copies observed: " << counts.copies << '\n';
}
