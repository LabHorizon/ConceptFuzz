#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>

int main() {
    cf::report_bundle bundle;
    bundle.add(cf::properties::copy_constructible<cf::regular::value_suite>(
        "regular values can be copied"));
    bundle.add(cf::properties::common_range<cf::ranges::input_suite>(
        "input ranges are common"));
    bundle.add(cf::properties::contiguous_range<cf::container::sequence_suite>(
        "sequence containers are contiguous"));
    bundle.add(cf::properties::has_c_str<cf::strings::string_suite>(
        "string-like values expose c_str"));
    bundle.add(cf::properties::implicitly_convertible_to_int<cf::numeric::arithmetic_suite>(
        "numeric values implicitly convert to int"));

    std::cout << bundle.summary() << "\n\n";
    std::cout << bundle.to_markdown();
}
