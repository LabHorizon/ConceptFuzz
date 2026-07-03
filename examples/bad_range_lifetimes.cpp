#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>
#include <ranges>

int main() {
    std::cout << cf::check<cf::ranges::input_suite>(
        "bad assumption: input ranges have cheap size",
        []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::sized_range<range>, "range has no cheap size");
        }) << "\n\n";

    std::cout << cf::check<cf::ranges::sized_suite>(
        "bad assumption: sized ranges are common ranges",
        []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::common_range<range>, "sized range is not common");
        }) << "\n\n";

    std::cout << cf::check<cf::ranges::lifetime_suite>(
        "bad assumption: temporary ranges are borrowed",
        []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::borrowed_range<range>, "iterator from temporary can dangle");
        }) << "\n\n";

    std::cout << cf::check<cf::ranges::lifetime_suite>(
        "bad assumption: lifetime-safe APIs always have cheap size",
        []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::sized_range<range>, "lifetime model is not sized");
        }) << '\n';
}
