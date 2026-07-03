#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <stdexcept>

using regular_number = cf::archetypes::regular_number;
using explicit_number = cf::archetypes::explicit_number;
using move_only_number = cf::archetypes::move_only_number;
using throwing_division_number = cf::archetypes::throwing_division_number;
using counted_number = cf::archetypes::counted_number;
using number_counts = cf::archetypes::number_counts;

static_assert(cf::archetypes::is_arithmetic_like_v<regular_number>);
static_assert(cf::archetypes::is_arithmetic_like_v<explicit_number>);
static_assert(cf::archetypes::is_arithmetic_like_v<move_only_number>);
static_assert(cf::archetypes::is_arithmetic_like_v<throwing_division_number>);
static_assert(cf::archetypes::is_arithmetic_like_v<counted_number>);
static_assert(cf::archetypes::is_implicitly_int_convertible_v<regular_number>);
static_assert(!cf::archetypes::is_implicitly_int_convertible_v<explicit_number>);
static_assert(!std::copy_constructible<move_only_number>);
static_assert(cf::suite_size_v<cf::numeric::arithmetic_suite> == 5);
static_assert(cf::suite_size_v<cf::numeric::all_suite> == 5);
static_assert(cf::suite_size_v<cf::numeric::suite> == 5);

int main() {
    int n = 0;
    cf::for_each_model<cf::numeric::arithmetic_suite>([&]<class tag>(tag) {
        using number = typename tag::type;
        static_assert(cf::archetypes::is_arithmetic_like_v<number>);
        number a{8};
        number b{2};
        assert(static_cast<int>(a + b) == 10);
        assert(static_cast<int>(a - b) == 6);
        assert(static_cast<int>(a * b) == 16);
        assert(a == a);
        assert(!(a < b));
        ++n;
    });
    assert(n == 5);

    bool division_caught = false;
    throwing_division_number a{8};
    throwing_division_number b{2};
    try {
        (void)(a / b);
    } catch (const std::runtime_error &) {
        division_caught = true;
    }
    assert(division_caught);

    throwing_division_number ok_a{8, false};
    throwing_division_number ok_b{2, false};
    assert(static_cast<int>(ok_a / ok_b) == 4);

    number_counts c;
    counted_number x{c, 8};
    counted_number y{c, 2};
    assert(static_cast<int>(x + y) == 10);
    assert(static_cast<int>(x - y) == 6);
    assert(static_cast<int>(x * y) == 16);
    assert(static_cast<int>(x / y) == 4);
    assert(x == x);
    assert(!(x < y));
    assert(c.adds == 1);
    assert(c.subs == 1);
    assert(c.muls == 1);
    assert(c.divs == 1);
    assert(c.comparisons == 2);
    assert(c.conversions == 4);
}
