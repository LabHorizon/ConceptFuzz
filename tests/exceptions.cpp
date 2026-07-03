#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <type_traits>

using noexcept_value = cf::archetypes::noexcept_value;
using throwing_copy_value = cf::archetypes::throwing_copy_value;
using throwing_equality_value = cf::archetypes::throwing_equality_value;
using throwing_less_value = cf::archetypes::throwing_less_value;
using counted_exception_value = cf::archetypes::counted_exception_value;
using exception_counts = cf::archetypes::exception_counts;

static_assert(std::regular<noexcept_value>);
static_assert(std::regular<throwing_copy_value>);
static_assert(std::regular<throwing_equality_value>);
static_assert(std::regular<throwing_less_value>);
static_assert(std::regular<counted_exception_value>);
static_assert(std::is_nothrow_copy_constructible_v<noexcept_value>);
static_assert(!std::is_nothrow_copy_constructible_v<throwing_copy_value>);
static_assert(cf::archetypes::is_nothrow_equality_comparable_v<noexcept_value>);
static_assert(!cf::archetypes::is_nothrow_equality_comparable_v<throwing_equality_value>);
static_assert(cf::archetypes::is_nothrow_less_comparable_v<noexcept_value>);
static_assert(!cf::archetypes::is_nothrow_less_comparable_v<throwing_less_value>);
static_assert(cf::suite_size_v<cf::exception::value_suite> == 5);
static_assert(cf::suite_size_v<cf::exception::all_suite> == 5);
static_assert(cf::suite_size_v<cf::exception::suite> == 5);

int main() {
    int n = 0;
    cf::for_each_model<cf::exception::value_suite>([&]<class tag>(tag) {
        using value = typename tag::type;
        static_assert(std::regular<value>);

        value a{1};
        value b{2};
        assert(a == a);
        assert(a < b);
        ++n;
    });
    assert(n == 5);

    exception_counts c;
    counted_exception_value a{c, 1};
    counted_exception_value b = a;
    counted_exception_value d;
    d = a;
    assert(a == b);
    assert(!(a < b));
    assert(c.copies == 1);
    assert(c.copy_assigns == 1);
    assert(c.equalities == 1);
    assert(c.lesses == 1);
}
