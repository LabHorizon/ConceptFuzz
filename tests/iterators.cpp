#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <cassert>
#include <concepts>
#include <iterator>
#include <stdexcept>
#include <type_traits>

using ref_input_iterator = cf::archetypes::ref_input_iterator<int>;
using value_input_iterator = cf::archetypes::value_input_iterator<int>;
using proxy_input_iterator = cf::archetypes::proxy_input_iterator<int>;
using ref_forward_iterator = cf::archetypes::ref_forward_iterator<int>;
using proxy_forward_iterator = cf::archetypes::proxy_forward_iterator<int>;
using random_access_iterator = cf::archetypes::random_access_iterator<int>;
using counting_output_iterator = cf::archetypes::counting_output_iterator<int>;
using throwing_increment_iterator = cf::archetypes::throwing_increment_iterator<int>;
using output_counts = cf::archetypes::output_counts;

static_assert(std::input_iterator<ref_input_iterator>);
static_assert(std::input_iterator<value_input_iterator>);
static_assert(std::input_iterator<proxy_input_iterator>);
static_assert(std::forward_iterator<ref_forward_iterator>);
static_assert(std::forward_iterator<proxy_forward_iterator>);
static_assert(!std::is_lvalue_reference_v<std::iter_reference_t<proxy_forward_iterator>>);
static_assert(std::random_access_iterator<random_access_iterator>);
static_assert(!std::contiguous_iterator<random_access_iterator>);
static_assert(std::output_iterator<counting_output_iterator, int>);
static_assert(!std::input_iterator<counting_output_iterator>);
static_assert(std::input_iterator<throwing_increment_iterator>);
static_assert(cf::suite_size_v<cf::iterator::input_suite> == 4);
static_assert(cf::suite_size_v<cf::iterator::forward_suite> == 2);
static_assert(cf::suite_size_v<cf::iterator::random_access_suite> == 1);
static_assert(cf::suite_size_v<cf::iterator::output_suite> == 1);
static_assert(cf::suite_size_v<cf::iterator::all_suite> == 8);

int main() {
    std::array<int, 4> a{1, 2, 3, 4};

    ref_input_iterator ri{a.data()};
    assert(*ri == 1);
    ++ri;
    assert(*ri == 2);

    value_input_iterator vi{a.data()};
    auto x = *vi;
    assert(x == 1);

    proxy_input_iterator pi{a.data()};
    auto p = *pi;
    p = 7;
    assert(a[0] == 7);

    ref_forward_iterator rf{a.data()};
    auto rf2 = rf;
    ++rf2;
    assert(*rf == 7);
    assert(*rf2 == 2);

    proxy_forward_iterator pf{a.data()};
    *pf = 9;
    assert(a[0] == 9);

    random_access_iterator ra{a.data()};
    assert(ra[2] == 3);
    assert(*(ra + 3) == 4);
    assert((ra + 3) - ra == 3);

    output_counts c;
    counting_output_iterator out{c};
    *out = 5;
    *out++ = 6;
    assert(c.writes == 2);
    assert(c.increments == 1);
    assert(c.last == 6);

    throwing_increment_iterator ti{a.data(), true};
    bool caught = false;
    try {
        ++ti;
    } catch (const std::runtime_error &) {
        caught = true;
    }
    assert(caught);

    int n = 0;
    cf::for_each_model<cf::iterator::input_suite>([&]<class tag>(tag) {
        using it = typename tag::type;
        static_assert(std::input_iterator<it>);
        ++n;
    });
    assert(n == 4);

    n = 0;
    cf::for_each_model<cf::iterator::forward_suite>([&]<class tag>(tag) {
        using it = typename tag::type;
        static_assert(std::forward_iterator<it>);
        ++n;
    });
    assert(n == 2);
}
