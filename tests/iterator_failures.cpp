#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <iterator>
#include <type_traits>

int main() {
    auto input_ref_assumption =
        cf::check<cf::iterator::input_suite>("input iterator returns lvalue reference", []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(
                std::is_lvalue_reference_v<std::iter_reference_t<it>>,
                "dereference is not an lvalue reference");
        });
    assert(!input_ref_assumption.ok());
    assert(input_ref_assumption.failed() == 2);

    auto forward_ref_assumption =
        cf::check<cf::iterator::forward_suite>("forward iterator returns lvalue reference", []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(
                std::is_lvalue_reference_v<std::iter_reference_t<it>>,
                "dereference is a proxy");
        });
    assert(!forward_ref_assumption.ok());
    assert(forward_ref_assumption.failed() == 1);

    auto contiguous_assumption =
        cf::check<cf::iterator::random_access_suite>("random access iterator is contiguous", []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(std::contiguous_iterator<it>, "iterator is not contiguous");
        });
    assert(!contiguous_assumption.ok());
    assert(contiguous_assumption.failed() == 1);

    auto readable_output_assumption =
        cf::check<cf::iterator::output_suite>("output iterator can be read", []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(std::input_iterator<it>, "iterator is output-only");
        });
    assert(!readable_output_assumption.ok());
    assert(readable_output_assumption.failed() == 1);
}
