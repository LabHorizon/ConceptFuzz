#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>
#include <iterator>

int main() {
    auto out = cf::check<cf::iterator::random_access_suite>(
        "random access iterator is contiguous",
        []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(std::contiguous_iterator<it>, "iterator is not contiguous");
        });

    std::cout << "text\n";
    std::cout << cf::format_report(out, cf::report_format::text) << "\n\n";

    std::cout << "markdown\n";
    std::cout << cf::format_report(out, cf::report_format::markdown) << "\n";

    std::cout << "json\n";
    std::cout << cf::format_report(out, cf::report_format::json) << "\n\n";

    std::cout << "junit\n";
    std::cout << cf::format_report(out, cf::report_format::junit) << '\n';
}
