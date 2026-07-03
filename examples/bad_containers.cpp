#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <iostream>
#include <ranges>
#include <type_traits>

int main() {
    std::cout << cf::check<cf::container::sequence_suite>(
        "bad assumption: sequence containers are contiguous",
        []<class tag>(tag) {
            using container = typename tag::type;
            cf::expect(std::ranges::contiguous_range<container>, "container is not contiguous");
        }) << "\n\n";

    std::cout << cf::check<cf::container::sequence_suite>(
        "bad assumption: sequence containers expose data()",
        []<class tag>(tag) {
            using container = typename tag::type;
            cf::expect(cf::archetypes::has_data_v<container>, "container has no data()");
        }) << "\n\n";

    std::cout << cf::check<cf::container::sequence_suite>(
        "bad assumption: sequence containers are copyable",
        []<class tag>(tag) {
            using container = typename tag::type;
            cf::expect(std::copy_constructible<container>, "container is move-only");
        }) << "\n\n";

    std::cout << cf::check<cf::container::sequence_suite>(
        "bad assumption: push_back cannot fail",
        []<class tag>(tag) {
            using container = typename tag::type;
            container xs;
            xs.push_back(1);
        }) << "\n\n";

    cf::archetypes::container_counts c;
    cf::archetypes::counted_container counted{c, std::array<int, 3>{1, 2, 3}};
    int sum = 0;
    for (int x : counted) {
        sum += x;
    }
    counted.push_back(4);

    std::cout << "counted_container sum: " << sum << '\n';
    std::cout << "counted_container begin calls: " << c.begins << '\n';
    std::cout << "counted_container end calls: " << c.ends << '\n';
    std::cout << "counted_container pushes: " << c.pushes << '\n';
}
