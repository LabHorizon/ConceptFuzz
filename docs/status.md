# Status

## Implemented

- `cf::meta::typelist`
- `cf::meta::list_size_v`
- `cf::meta::list_empty_v`
- `cf::meta::front_t`
- `cf::meta::at_t`
- `cf::meta::push_front_t`
- `cf::meta::push_back_t`
- `cf::meta::concat_t`
- `cf::meta::contains_v`
- `cf::meta::type_tag`
- `cf::meta::for_each_type`
- `cf::meta::for_each`
- `cf::meta::type_name`
- `cf::suite`
- `cf::suite_types_t`
- `cf::suite_size_v`
- `cf::for_each_model`
- `cf::hint_text`
- `cf::model_hint`
- `cf::model_hint_v`
- `cf::failure`
- `cf::report`
- `cf::report::summary`
- `cf::report::to_string`
- `cf::report_format`
- `cf::to_markdown`
- `cf::to_json`
- `cf::to_junit`
- `cf::format_report`
- `cf::report_stats`
- `cf::failure_group`
- `cf::summarize`
- `cf::failed_models`
- `cf::failure_messages`
- `cf::count_failures_for_model`
- `cf::count_failures_with_message`
- `cf::contains_failure`
- `cf::group_failures_by_model`
- `cf::group_failures_by_message`
- `cf::report_bundle`
- `cf::properties::copy_constructible`
- `cf::properties::default_initializable`
- `cf::properties::move_constructible`
- `cf::properties::nothrow_move_constructible`
- `cf::properties::nothrow_copy_constructible`
- `cf::properties::common_range`
- `cf::properties::sized_range`
- `cf::properties::forward_range`
- `cf::properties::contiguous_range`
- `cf::properties::has_data`
- `cf::properties::has_c_str`
- `cf::properties::implicitly_convertible_to_int`
- `cf::expect`
- `cf::check`
- `cf::check` with `cf::config`
- `CF_CHECK_SUITE`
- `CF_CHECK_SUITE_WITH_CONFIG`
- `CF_EXPECT`
- `CF_EXPECT_MSG`
- `cf::archetypes::ref_input_iterator`
- `cf::archetypes::value_input_iterator`
- `cf::archetypes::proxy_input_iterator`
- `cf::archetypes::ref_forward_iterator`
- `cf::archetypes::proxy_forward_iterator`
- `cf::archetypes::random_access_iterator`
- `cf::archetypes::output_counts`
- `cf::archetypes::counting_output_iterator`
- `cf::archetypes::throwing_increment_iterator`
- `cf::iterator::input_suite`
- `cf::iterator::forward_suite`
- `cf::iterator::random_access_suite`
- `cf::iterator::output_suite`
- `cf::iterator::all_suite`
- `cf::archetypes::common_input_range`
- `cf::archetypes::non_common_input_range`
- `cf::archetypes::value_input_range`
- `cf::archetypes::sized_input_range`
- `cf::archetypes::sized_non_common_input_range`
- `cf::archetypes::move_only_input_range`
- `cf::archetypes::single_pass_input_range`
- `cf::archetypes::proxy_input_range`
- `cf::archetypes::move_only_input_view`
- `cf::archetypes::borrowed_input_view`
- `cf::archetypes::non_borrowed_input_view`
- `cf::archetypes::common_forward_range`
- `cf::archetypes::non_common_forward_range`
- `cf::ranges::input_suite`
- `cf::ranges::forward_suite`
- `cf::ranges::sized_suite`
- `cf::ranges::lifetime_suite`
- `cf::ranges::all_suite`
- `cf::archetypes::regular_value`
- `cf::archetypes::move_only_value`
- `cf::archetypes::no_default_value`
- `cf::archetypes::explicit_value`
- `cf::archetypes::throwing_move_value`
- `cf::archetypes::value_counts`
- `cf::archetypes::counted_copy_value`
- `cf::regular::value_suite`
- `cf::regular::boundary_suite`
- `cf::archetypes::constexpr_value`
- `cf::archetypes::runtime_constructed_value`
- `cf::archetypes::non_literal_value`
- `cf::archetypes::is_literal_model_v`
- `cf::compiletime::value_suite`
- `cf::compiletime::all_suite`
- `cf::archetypes::noexcept_value`
- `cf::archetypes::throwing_copy_value`
- `cf::archetypes::throwing_equality_value`
- `cf::archetypes::throwing_less_value`
- `cf::archetypes::exception_counts`
- `cf::archetypes::counted_exception_value`
- `cf::archetypes::is_nothrow_equality_comparable_v`
- `cf::archetypes::is_nothrow_less_comparable_v`
- `cf::exception::value_suite`
- `cf::exception::all_suite`
- `cf::archetypes::contiguous_container`
- `cf::archetypes::node_container`
- `cf::archetypes::move_only_container`
- `cf::archetypes::throwing_push_container`
- `cf::archetypes::container_counts`
- `cf::archetypes::counted_container`
- `cf::archetypes::has_data_v`
- `cf::archetypes::has_push_back_v`
- `cf::container::sequence_suite`
- `cf::container::all_suite`
- `cf::archetypes::lock_counts`
- `cf::archetypes::regular_mutex`
- `cf::archetypes::failing_try_lock_mutex`
- `cf::archetypes::throwing_lock_mutex`
- `cf::archetypes::throwing_unlock_mutex`
- `cf::archetypes::counted_mutex`
- `cf::archetypes::is_basic_lockable_v`
- `cf::archetypes::is_try_lockable_v`
- `cf::concurrency::lockable_suite`
- `cf::concurrency::all_suite`
- `cf::archetypes::plain_string`
- `cf::archetypes::non_null_terminated_string`
- `cf::archetypes::move_only_string`
- `cf::archetypes::throwing_append_string`
- `cf::archetypes::string_counts`
- `cf::archetypes::counted_string`
- `cf::archetypes::has_c_str_v`
- `cf::archetypes::is_string_like_v`
- `cf::strings::string_suite`
- `cf::strings::all_suite`
- `cf::archetypes::regular_number`
- `cf::archetypes::explicit_number`
- `cf::archetypes::move_only_number`
- `cf::archetypes::throwing_division_number`
- `cf::archetypes::number_counts`
- `cf::archetypes::counted_number`
- `cf::archetypes::is_arithmetic_like_v`
- `cf::archetypes::is_implicitly_int_convertible_v`
- `cf::numeric::arithmetic_suite`
- `cf::numeric::all_suite`
- `cf::archetypes::regular_callable`
- `cf::archetypes::move_only_callable`
- `cf::archetypes::mutable_callable`
- `cf::archetypes::lvalue_only_callable`
- `cf::archetypes::throwing_callable`
- `cf::archetypes::call_counts`
- `cf::archetypes::counted_callable`
- `cf::callable::invocable_suite`
- `cf::callable::callable_suite`
- `cf::callable::all_suite`
- `cf::archetypes::regular_allocator`
- `cf::archetypes::stateful_allocator`
- `cf::archetypes::non_propagating_allocator`
- `cf::archetypes::throwing_allocator`
- `cf::archetypes::allocator_counts`
- `cf::archetypes::counted_allocator`
- `cf::allocator::allocator_suite`
- `cf::allocator::all_suite`
- `cf::adapters::static_asserts::all_models_v`
- `cf::adapters::static_asserts::any_model_v`
- `cf::adapters::static_asserts::passing_models_v`
- `cf::adapters::static_asserts::failing_models_v`
- `cf::adapters::plain::check`
- `cf::adapters::plain::require`
- `cf::adapters::catch2::check`
- `cf::adapters::catch2::require`
- `cf::adapters::gtest::check`
- `cf::adapters::gtest::require`
- `tools/package_smoke.sh`
- `tools/capture_demos.sh`
- `tools/benchmark.sh`
- `tools/verify_all.sh`
- GitHub Actions compiler/platform matrix
- `examples/adapter_showcase.cpp`
- `examples/fix_patterns.cpp`
- `docs/frameworks.md`
- `docs/one-page-api.md`
- `docs/fix-patterns.md`

## Verified

`./tools/check.sh` builds the examples and runs:

- `conceptfuzzpp_smoke`
- `conceptfuzzpp_meta`
- `conceptfuzzpp_ranges`
- `conceptfuzzpp_values`
- `conceptfuzzpp_compiletime`
- `conceptfuzzpp_exceptions`
- `conceptfuzzpp_containers`
- `conceptfuzzpp_concurrency`
- `conceptfuzzpp_strings`
- `conceptfuzzpp_numerics`
- `conceptfuzzpp_callables`
- `conceptfuzzpp_allocators`
- `conceptfuzzpp_adapters`
- `conceptfuzzpp_framework_macros`
- `conceptfuzzpp_iterators`
- `conceptfuzzpp_runner`
- `conceptfuzzpp_report`
- `conceptfuzzpp_formats`
- `conceptfuzzpp_diagnostics`
- `conceptfuzzpp_properties`
- `conceptfuzzpp_range_failures`
- `conceptfuzzpp_range_lifetimes`
- `conceptfuzzpp_value_failures`
- `conceptfuzzpp_compiletime_failures`
- `conceptfuzzpp_exception_failures`
- `conceptfuzzpp_container_failures`
- `conceptfuzzpp_concurrency_failures`
- `conceptfuzzpp_string_failures`
- `conceptfuzzpp_numeric_failures`
- `conceptfuzzpp_callable_failures`
- `conceptfuzzpp_allocator_failures`
- `conceptfuzzpp_iterator_failures`
- `conceptfuzzpp_corpus_real_world`
- `conceptfuzzpp_corpus_friendly_baselines`

That is 34 ctest targets in total: 32 test targets plus the 2 corpus runners.
All 34 pass in both the Debug and Release presets.

It also runs:

- `tools/package_smoke.sh`
- `tools/capture_demos.sh`
- `tools/benchmark.sh`
- `tools/run_corpus.sh`
- `tools/downstream_corpus_smoke.sh`
- release preset build and test

## Next Step

The library, corpus, and evidence tooling are implemented. A separate
real-world-style corpus now has 300 cases producing 1,661 model evaluations
with 622 expected failures, along with generated Markdown, JSON, CSV,
summary, and suite/family analysis artifacts. A friendly-baseline corpus also
shows examples that pass ordinary STL-style checks before adversarial models
expose hidden assumptions. A separate downstream CMake consumer now verifies
the installed-package path. Remaining proof work is to add more external
projects.
