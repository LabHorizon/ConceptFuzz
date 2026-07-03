#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <type_traits>

int main() {
    auto copy_assumption =
        cf::check<cf::exception::value_suite>("copy is noexcept", []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::is_nothrow_copy_constructible_v<value>, "copy construction can throw");
        });
    assert(!copy_assumption.ok());
    assert(copy_assumption.failed() == 1);

    auto copy_assign_assumption =
        cf::check<cf::exception::value_suite>("copy assignment is noexcept", []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::is_nothrow_copy_assignable_v<value>, "copy assignment can throw");
        });
    assert(!copy_assign_assumption.ok());
    assert(copy_assign_assumption.failed() == 1);

    auto equality_assumption =
        cf::check<cf::exception::value_suite>("equality is noexcept", []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(
                cf::archetypes::is_nothrow_equality_comparable_v<value>,
                "equality can throw");
        });
    assert(!equality_assumption.ok());
    assert(equality_assumption.failed() == 1);

    auto less_assumption =
        cf::check<cf::exception::value_suite>("ordering is noexcept", []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(
                cf::archetypes::is_nothrow_less_comparable_v<value>,
                "ordering can throw");
        });
    assert(!less_assumption.ok());
    assert(less_assumption.failed() == 1);
}
