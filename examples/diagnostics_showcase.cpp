#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>
#include <ranges>

int main() {
    cf::report_bundle bundle;

    bundle.add(cf::check<cf::ranges::input_suite>(
        "input ranges are multi-pass",
        []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::forward_range<range>, "range is not forward");
        }));

    bundle.add(cf::check<cf::strings::string_suite>(
        "string-like types expose c_str",
        []<class tag>(tag) {
            using text = typename tag::type;
            cf::expect(cf::archetypes::has_c_str_v<text>, "no c_str member");
        }));

    bundle.add(cf::check<cf::numeric::arithmetic_suite>(
        "numeric values are copyable",
        []<class tag>(tag) {
            using number = typename tag::type;
            cf::expect(std::copy_constructible<number>, "numeric value is move-only");
        }));

    std::cout << bundle.summary() << "\n\n";
    std::cout << bundle.to_markdown();
}
