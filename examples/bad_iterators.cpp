#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>
#include <iterator>
#include <type_traits>

int main() {
    std::cout << cf::check<cf::iterator::input_suite>(
        "bad assumption: input iterators return lvalue references",
        []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(
                std::is_lvalue_reference_v<std::iter_reference_t<it>>,
                "dereference is not an lvalue reference");
        }) << "\n\n";

    std::cout << cf::check<cf::iterator::forward_suite>(
        "bad assumption: forward iterators return lvalue references",
        []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(
                std::is_lvalue_reference_v<std::iter_reference_t<it>>,
                "dereference is a proxy");
        }) << "\n\n";

    std::cout << cf::check<cf::iterator::random_access_suite>(
        "bad assumption: random access means contiguous",
        []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(std::contiguous_iterator<it>, "iterator is not contiguous");
        }) << "\n\n";

    std::cout << cf::check<cf::iterator::output_suite>(
        "bad assumption: output iterators are readable",
        []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(std::input_iterator<it>, "iterator is output-only");
        }) << "\n\n";

    cf::archetypes::output_counts c;
    cf::archetypes::counting_output_iterator<int> out{c};
    *out = 7;
    *out++ = 8;
    std::cout << "counting_output_iterator writes: " << c.writes << '\n';
    std::cout << "counting_output_iterator increments: " << c.increments << '\n';
    std::cout << "counting_output_iterator last value: " << c.last << '\n';
}
