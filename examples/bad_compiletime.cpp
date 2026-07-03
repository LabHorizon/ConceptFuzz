#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>
#include <type_traits>

int main() {
    std::cout << cf::check<cf::compiletime::value_suite>(
        "bad assumption: regular values are literal types",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(cf::archetypes::is_literal_model_v<value>, "value is regular but not literal");
        }) << "\n\n";

    std::cout << cf::check<cf::compiletime::value_suite>(
        "control: compile-time suite values are regular",
        []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::regular<value>, "value is not regular");
        }) << '\n';
}
