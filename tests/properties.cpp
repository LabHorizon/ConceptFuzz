#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <string>

int main() {
    auto copy_values = cf::properties::copy_constructible<cf::regular::value_suite>();
    assert(!copy_values.ok());
    assert(copy_values.failed() == 1);
    assert(cf::contains_failure(copy_values, "move_only_value"));

    auto default_values = cf::properties::default_initializable<cf::regular::value_suite>();
    assert(!default_values.ok());
    assert(default_values.failed() == 1);
    assert(cf::contains_failure(default_values, "no_default_value"));

    auto move_values = cf::properties::move_constructible<cf::regular::value_suite>();
    assert(move_values.ok());

    auto nothrow_exception_values =
        cf::properties::nothrow_copy_constructible<cf::exception::value_suite>();
    assert(!nothrow_exception_values.ok());
    assert(cf::contains_failure(nothrow_exception_values, "throwing_copy_value"));

    auto common_ranges = cf::properties::common_range<cf::ranges::input_suite>();
    assert(!common_ranges.ok());
    assert(common_ranges.failed() >= 1);

    auto sized_ranges = cf::properties::sized_range<cf::ranges::sized_suite>();
    assert(!sized_ranges.ok());
    assert(sized_ranges.failed() >= 1);

    auto forward_ranges = cf::properties::forward_range<cf::ranges::forward_suite>();
    assert(forward_ranges.ok());

    auto contiguous_containers = cf::properties::contiguous_range<cf::container::sequence_suite>();
    assert(!contiguous_containers.ok());
    assert(cf::contains_failure(contiguous_containers, "node_container"));

    auto data_containers = cf::properties::has_data<cf::container::sequence_suite>();
    assert(!data_containers.ok());
    assert(cf::contains_failure(data_containers, "node_container"));

    auto c_strings = cf::properties::has_c_str<cf::strings::string_suite>();
    assert(!c_strings.ok());
    assert(cf::contains_failure(c_strings, "non_null_terminated_string"));

    auto int_numbers = cf::properties::implicitly_convertible_to_int<cf::numeric::arithmetic_suite>();
    assert(!int_numbers.ok());
    assert(cf::contains_failure(int_numbers, "explicit_number"));

    cf::report_bundle bundle;
    bundle.add(copy_values);
    bundle.add(c_strings);
    bundle.add(int_numbers);
    assert(!bundle.ok());
    assert(bundle.failed() == 3);
}
