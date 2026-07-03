#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <ranges>

int main() {
    auto sized_assumption =
        cf::check<cf::ranges::input_suite>("input range is sized", []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::sized_range<range>, "range has no cheap size");
    });
    assert(!sized_assumption.ok());
    assert(sized_assumption.failed() == 8);

    auto sized_common_assumption =
        cf::check<cf::ranges::sized_suite>("sized range is common", []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::common_range<range>, "sized range is not common");
        });
    assert(!sized_common_assumption.ok());
    assert(sized_common_assumption.failed() == 1);

    auto borrowed_assumption =
        cf::check<cf::ranges::lifetime_suite>("temporary range is borrowed", []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::borrowed_range<range>, "iterator from temporary can dangle");
        });
    assert(!borrowed_assumption.ok());
    assert(borrowed_assumption.failed() == 2);

    auto borrowed_sized_assumption =
        cf::check<cf::ranges::lifetime_suite>("borrowed-like API has cheap size", []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::sized_range<range>, "lifetime model is not sized");
        });
    assert(!borrowed_sized_assumption.ok());
    assert(borrowed_sized_assumption.failed() == 2);
}
