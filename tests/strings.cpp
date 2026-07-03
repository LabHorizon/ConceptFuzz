#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <stdexcept>
#include <string>
#include <string_view>

using plain_string = cf::archetypes::plain_string;
using non_null_terminated_string = cf::archetypes::non_null_terminated_string;
using move_only_string = cf::archetypes::move_only_string;
using throwing_append_string = cf::archetypes::throwing_append_string;
using counted_string = cf::archetypes::counted_string;
using string_counts = cf::archetypes::string_counts;

static_assert(cf::archetypes::is_string_like_v<plain_string>);
static_assert(cf::archetypes::is_string_like_v<non_null_terminated_string>);
static_assert(cf::archetypes::is_string_like_v<move_only_string>);
static_assert(cf::archetypes::is_string_like_v<throwing_append_string>);
static_assert(cf::archetypes::is_string_like_v<counted_string>);
static_assert(cf::archetypes::has_c_str_v<plain_string>);
static_assert(!cf::archetypes::has_c_str_v<non_null_terminated_string>);
static_assert(!std::copy_constructible<move_only_string>);
static_assert(cf::suite_size_v<cf::strings::string_suite> == 5);
static_assert(cf::suite_size_v<cf::strings::all_suite> == 5);
static_assert(cf::suite_size_v<cf::strings::suite> == 5);

template <class text>
std::string collect(text &x) {
    std::string out;
    for (char ch : x) {
        out.push_back(ch);
    }
    return out;
}

int main() {
    int n = 0;
    cf::for_each_model<cf::strings::string_suite>([&]<class tag>(tag) {
        using text = typename tag::type;
        static_assert(cf::archetypes::is_string_like_v<text>);
        text x{std::string_view{"abc"}};
        assert(collect(x) == "abc");
        assert(x.size() == 3);
        ++n;
    });
    assert(n == 5);

    bool append_caught = false;
    throwing_append_string bad{std::string_view{"x"}};
    try {
        bad.append("y");
    } catch (const std::runtime_error &) {
        append_caught = true;
    }
    assert(append_caught);

    throwing_append_string ok{false};
    ok.append("hi");
    ok.push_back('!');
    assert(ok.str() == "hi!");

    string_counts c;
    counted_string counted{c, "ab"};
    assert(counted.size() == 2);
    assert(counted.c_str()[0] == 'a');
    counted.data()[1] = 'c';
    counted.append("d");
    assert(collect(counted) == "acd");
    assert(c.sizes == 1);
    assert(c.c_str_calls == 1);
    assert(c.data_calls == 1);
    assert(c.appends == 1);
    assert(c.begins == 1);
    assert(c.ends == 1);
}
