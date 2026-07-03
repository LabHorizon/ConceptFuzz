#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <type_traits>
#include <utility>

using regular_callable = cf::archetypes::regular_callable;
using move_only_callable = cf::archetypes::move_only_callable;
using mutable_callable = cf::archetypes::mutable_callable;
using lvalue_only_callable = cf::archetypes::lvalue_only_callable;
using throwing_callable = cf::archetypes::throwing_callable;
using counted_callable = cf::archetypes::counted_callable;
using call_counts = cf::archetypes::call_counts;

static_assert(std::regular<regular_callable>);
static_assert(std::invocable<regular_callable &, int>);
static_assert(std::invocable<const regular_callable &, int>);
static_assert(std::invocable<regular_callable &&, int>);
static_assert(std::same_as<std::invoke_result_t<regular_callable &, int>, int>);
static_assert(std::is_nothrow_invocable_v<regular_callable &, int>);
static_assert(std::movable<move_only_callable>);
static_assert(!std::copy_constructible<move_only_callable>);
static_assert(std::invocable<move_only_callable &, int>);
static_assert(std::invocable<const move_only_callable &, int>);
static_assert(std::invocable<move_only_callable &&, int>);
static_assert(std::regular<mutable_callable>);
static_assert(std::invocable<mutable_callable &, int>);
static_assert(!std::invocable<const mutable_callable &, int>);
static_assert(std::invocable<mutable_callable &&, int>);
static_assert(std::regular<lvalue_only_callable>);
static_assert(std::invocable<lvalue_only_callable &, int>);
static_assert(std::invocable<const lvalue_only_callable &, int>);
static_assert(!std::invocable<lvalue_only_callable &&, int>);
static_assert(std::regular<throwing_callable>);
static_assert(std::invocable<throwing_callable &, int>);
static_assert(!std::is_nothrow_invocable_v<throwing_callable &, int>);
static_assert(std::regular<counted_callable>);
static_assert(std::is_nothrow_invocable_v<counted_callable &, int>);
static_assert(cf::suite_size_v<cf::callable::invocable_suite> == 6);
static_assert(cf::suite_size_v<cf::callable::callable_suite> == 6);
static_assert(cf::suite_size_v<cf::callable::all_suite> == 6);
static_assert(cf::suite_size_v<cf::callable::suite> == 6);

int main() {
    int n = 0;
    cf::for_each_model<cf::callable::invocable_suite>([&]<class tag>(tag) {
        using fn = typename tag::type;
        static_assert(std::invocable<fn &, int>);

        fn f{};
        assert(f(4) == 5);
        ++n;
    });
    assert(n == 6);

    mutable_callable mf;
    assert(mf(4) == 5);
    assert(mf(4) == 6);
    assert(mf.calls() == 2);

    call_counts c;
    counted_callable a{c, 3};
    counted_callable b = a;
    counted_callable d;
    d = a;
    counted_callable e = std::move(b);
    counted_callable g;
    g = std::move(e);
    assert(g(4) == 7);

    assert(c.copies == 1);
    assert(c.copy_assigns == 1);
    assert(c.moves == 1);
    assert(c.move_assigns == 1);
    assert(c.calls == 1);
}
