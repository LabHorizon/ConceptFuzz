#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <string_view>

int main() {
    auto c_str_assumption =
        cf::check<cf::strings::string_suite>("string-like type exposes c_str", []<class tag>(tag) {
            using text = typename tag::type;
            cf::expect(cf::archetypes::has_c_str_v<text>, "no c_str member");
        });
    assert(!c_str_assumption.ok());
    assert(c_str_assumption.failed() == 1);

    auto copy_assumption =
        cf::check<cf::strings::string_suite>("string-like type is copyable", []<class tag>(tag) {
            using text = typename tag::type;
            cf::expect(std::copy_constructible<text>, "string-like type is move-only");
        });
    assert(!copy_assumption.ok());
    assert(copy_assumption.failed() == 1);

    auto append_assumption =
        cf::check<cf::strings::string_suite>("append always succeeds", []<class tag>(tag) {
            using text = typename tag::type;
            text x{std::string_view{"a"}};
            x.append("b");
        });
    assert(!append_assumption.ok());
    assert(append_assumption.failed() == 1);
}
