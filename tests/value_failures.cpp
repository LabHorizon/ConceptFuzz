#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <type_traits>

int main() {
    auto default_assumption =
        cf::check<cf::regular::value_suite>("value can be default constructed", []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::default_initializable<value>, "value has no default constructor");
        });
    assert(!default_assumption.ok());
    assert(default_assumption.failed() == 1);

    auto copy_assumption =
        cf::check<cf::regular::value_suite>("value can be copied", []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::copy_constructible<value>, "value is move-only");
        });
    assert(!copy_assumption.ok());
    assert(copy_assumption.failed() == 1);

    auto implicit_conversion_assumption =
        cf::check<cf::regular::value_suite>("value converts implicitly to int", []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::convertible_to<value, int>, "value requires explicit conversion");
        });
    assert(!implicit_conversion_assumption.ok());
    assert(implicit_conversion_assumption.failed() == 1);

    auto noexcept_move_assumption =
        cf::check<cf::regular::value_suite>("value move is noexcept", []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(
                std::is_nothrow_move_constructible_v<value>,
                "move construction can throw");
        });
    assert(!noexcept_move_assumption.ok());
    assert(noexcept_move_assumption.failed() == 1);

    cf::archetypes::value_counts counts;
    cf::archetypes::counted_copy_value x{counts, 5};
    auto y = x;
    assert(y.value() == 5);
    assert(counts.copies == 1);
}
