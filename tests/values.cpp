#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <type_traits>
#include <utility>

using regular_value = cf::archetypes::regular_value;
using move_only_value = cf::archetypes::move_only_value;
using no_default_value = cf::archetypes::no_default_value;
using explicit_value = cf::archetypes::explicit_value;
using throwing_move_value = cf::archetypes::throwing_move_value;
using counted_copy_value = cf::archetypes::counted_copy_value;
using value_counts = cf::archetypes::value_counts;

static_assert(std::regular<regular_value>);
static_assert(std::movable<move_only_value>);
static_assert(!std::copy_constructible<move_only_value>);
static_assert(!std::default_initializable<no_default_value>);
static_assert(std::copy_constructible<no_default_value>);
static_assert(std::regular<explicit_value>);
static_assert(!std::convertible_to<explicit_value, int>);
static_assert(std::constructible_from<int, explicit_value>);
static_assert(std::regular<throwing_move_value>);
static_assert(!std::is_nothrow_move_constructible_v<throwing_move_value>);
static_assert(std::regular<counted_copy_value>);
static_assert(cf::suite_size_v<cf::regular::value_suite> == 6);
static_assert(cf::suite_size_v<cf::regular::boundary_suite> == 6);

int main() {
    int n = 0;
    cf::for_each_model<cf::regular::value_suite>([&]<class tag>(tag) {
        using value = typename tag::type;
        static_assert(std::movable<value>);

        value x{7};
        value y{std::move(x)};
        assert(y.value() == 7);
        ++n;
    });
    assert(n == 6);

    explicit_value ex{4};
    assert(static_cast<int>(ex) == 4);

    value_counts counts;
    counted_copy_value a{counts, 3};
    counted_copy_value b = a;
    counted_copy_value c = std::move(b);
    counted_copy_value d;
    d = a;
    counted_copy_value e;
    e = std::move(c);

    assert(counts.copies == 1);
    assert(counts.moves == 1);
    assert(counts.copy_assigns == 1);
    assert(counts.move_assigns == 1);
    assert(d.value() == 3);
    assert(e.value() == 3);
}
