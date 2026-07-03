#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <type_traits>

using constexpr_value = cf::archetypes::constexpr_value;
using runtime_constructed_value = cf::archetypes::runtime_constructed_value;
using non_literal_value = cf::archetypes::non_literal_value;

constexpr int constant_value() {
    constexpr_value x{7};
    return x.value();
}

static_assert(constant_value() == 7);
static_assert(std::regular<constexpr_value>);
static_assert(std::regular<runtime_constructed_value>);
static_assert(std::regular<non_literal_value>);
static_assert(cf::archetypes::is_literal_model_v<constexpr_value>);
static_assert(!cf::archetypes::is_literal_model_v<runtime_constructed_value>);
static_assert(!cf::archetypes::is_literal_model_v<non_literal_value>);
static_assert(cf::suite_size_v<cf::compiletime::value_suite> == 3);
static_assert(cf::suite_size_v<cf::compiletime::all_suite> == 3);
static_assert(cf::suite_size_v<cf::compiletime::suite> == 3);

int main() {
    int n = 0;
    cf::for_each_model<cf::compiletime::value_suite>([&]<class tag>(tag) {
        using value = typename tag::type;
        static_assert(std::regular<value>);

        value x{4};
        assert(x.value() == 4);
        ++n;
    });
    assert(n == 3);
}
