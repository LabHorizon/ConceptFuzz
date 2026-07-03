#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <type_traits>

int main() {
    auto literal_assumption =
        cf::check<cf::compiletime::value_suite>("value is a literal type", []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(cf::archetypes::is_literal_model_v<value>, "value is regular but not literal");
        });
    assert(!literal_assumption.ok());
    assert(literal_assumption.failed() == 2);

    auto regular_assumption =
        cf::check<cf::compiletime::value_suite>("value is regular", []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::regular<value>, "value is not regular");
        });
    assert(regular_assumption.ok());
    assert(regular_assumption.passed == 3);
}
