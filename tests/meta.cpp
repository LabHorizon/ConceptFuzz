#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <string>
#include <type_traits>
#include <vector>

namespace {
struct a {};
struct b {};
struct c {};

struct sample_suite_id {
    static constexpr std::string_view name = "sample";
};

using list = cf::meta::typelist<a, b, c>;
using suite = cf::suite<sample_suite_id, list>;
}

static_assert(cf::meta::list_size_v<list> == 3);
static_assert(!cf::meta::list_empty_v<list>);
static_assert(std::same_as<cf::meta::front_t<list>, a>);
static_assert(std::same_as<cf::meta::at_t<0, list>, a>);
static_assert(std::same_as<cf::meta::at_t<1, list>, b>);
static_assert(std::same_as<cf::meta::at_t<2, list>, c>);
static_assert(std::same_as<cf::meta::push_front_t<cf::meta::typelist<b, c>, a>, list>);
static_assert(std::same_as<cf::meta::push_back_t<cf::meta::typelist<a, b>, c>, list>);
static_assert(
    std::same_as<cf::meta::concat_t<cf::meta::typelist<a>, cf::meta::typelist<b, c>>, list>);
static_assert(cf::meta::contains_v<list, b>);
static_assert(!cf::meta::contains_v<list, int>);
static_assert(cf::suite_size_v<suite> == 3);

int main() {
    int n = 0;
    cf::meta::for_each_type<list>([&]<class tag>(tag) {
        using t = typename tag::type;
        static_assert(cf::meta::contains_v<list, t>);
        ++n;
    });
    assert(n == 3);

    std::vector<std::string> names;
    cf::for_each_model<suite>([&]<class tag>(tag) {
        using t = typename tag::type;
        names.emplace_back(cf::meta::type_name<t>());
    });
    assert(names.size() == 3);
    assert(!names[0].empty());
    assert(suite::name == "sample");
}
