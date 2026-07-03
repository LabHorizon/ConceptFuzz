#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <ranges>

int main() {
    auto contiguous_assumption =
        cf::check<cf::container::sequence_suite>("container is contiguous", []<class tag>(tag) {
            using container = typename tag::type;
            cf::expect(std::ranges::contiguous_range<container>, "container is not contiguous");
        });
    assert(!contiguous_assumption.ok());
    assert(contiguous_assumption.failed() == 1);

    auto data_assumption =
        cf::check<cf::container::sequence_suite>("container has data", []<class tag>(tag) {
            using container = typename tag::type;
            cf::expect(cf::archetypes::has_data_v<container>, "container has no data()");
        });
    assert(!data_assumption.ok());
    assert(data_assumption.failed() == 1);

    auto copyable_assumption =
        cf::check<cf::container::sequence_suite>("container is copyable", []<class tag>(tag) {
            using container = typename tag::type;
            cf::expect(std::copy_constructible<container>, "container is move-only");
        });
    assert(!copyable_assumption.ok());
    assert(copyable_assumption.failed() == 1);

    auto push_assumption =
        cf::check<cf::container::sequence_suite>("push_back always succeeds", []<class tag>(tag) {
            using container = typename tag::type;
            container xs;
            xs.push_back(1);
        });
    assert(!push_assumption.ok());
    assert(push_assumption.failed() == 1);
}
