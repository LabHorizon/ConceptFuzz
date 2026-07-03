# Hidden-Assumption Catalog

This catalog maps common generic-code assumptions to the ConceptFuzz++ suite
that exposes them.

## Ranges

| Assumption | Suite | Model | Fix Direction |
|---|---|---|---|
| An input range can be consumed twice | `cf::ranges::input_suite` | `single_pass_input_range<>` | require `forward_range` or store the first pass |
| Iterator and sentinel have the same type | `cf::ranges::input_suite` | `non_common_input_range<>` | use sentinel-aware algorithms or require `common_range` |
| A sized range is also common | `cf::ranges::sized_suite` | `sized_non_common_input_range<>` | keep size and commonness separate |
| Dereference returns an lvalue reference | `cf::ranges::input_suite` | `value_input_range<>` | use `range_reference_t` and avoid reference-only assumptions |
| Proxy references behave like real references | `cf::ranges::input_suite` | `proxy_input_range<>` | avoid storing addresses of dereference results |
| A view can be copied freely | `cf::ranges::input_suite` | `move_only_input_view<>` | move or reference the view |
| Iterators from temporaries are safe | `cf::ranges::lifetime_suite` | `non_borrowed_input_view<>` | require `borrowed_range` or keep the owner alive |

## Iterators

| Assumption | Suite | Model | Fix Direction |
|---|---|---|---|
| Input iterator dereference is an lvalue | `cf::iterator::input_suite` | `value_input_iterator<int>` | work with `iter_reference_t` |
| Input iterator dereference is non-proxy | `cf::iterator::input_suite` | `proxy_input_iterator<int>` | avoid address/reference identity assumptions |
| Forward iterator dereference is a real reference | `cf::iterator::forward_suite` | `proxy_forward_iterator<int>` | support proxy references or strengthen constraints |
| Random-access iterator is contiguous | `cf::iterator::random_access_suite` | `random_access_iterator<int>` | require `contiguous_iterator` for raw storage |
| Output iterator can be read | `cf::iterator::output_suite` | `counting_output_iterator<int>` | do not read through output-only iterators |
| Increment cannot throw | `cf::iterator::input_suite` | `throwing_increment_iterator<int>` | handle exceptions or require nothrow operations |

## Regular Values

| Assumption | Suite | Model | Fix Direction |
|---|---|---|---|
| Values are copyable | `cf::regular::value_suite` | `move_only_value` | avoid copies or require `copy_constructible` |
| Values are default constructible | `cf::regular::value_suite` | `no_default_value` | construct from real inputs or require default initialization |
| Values implicitly convert from `int` | `cf::regular::value_suite` | `explicit_value` | use explicit construction |
| Move construction is `noexcept` | `cf::regular::value_suite` | `throwing_move_value` | handle exception paths or require nothrow move |
| Copies are cheap/invisible | `cf::regular::value_suite` | `counted_copy_value` | inspect counts and reduce unnecessary copies |

## Compile-Time Values

| Assumption | Suite | Model | Fix Direction |
|---|---|---|---|
| Regular values are literal types | `cf::compiletime::value_suite` | `runtime_constructed_value` | separate runtime and constant-evaluation APIs |
| Runtime values can be forced into constexpr paths | `cf::compiletime::value_suite` | `non_literal_value` | avoid accidental literal-type requirements |

## Exception Safety

| Assumption | Suite | Model | Fix Direction |
|---|---|---|---|
| Copy construction cannot throw | `cf::exception::value_suite` | `throwing_copy_value` | handle copy failure or require nothrow copy |
| Copy assignment cannot throw | `cf::exception::value_suite` | `throwing_copy_value` | avoid partially updated states |
| Equality cannot throw | `cf::exception::value_suite` | `throwing_equality_value` | do not hide comparison exceptions |
| Ordering cannot throw | `cf::exception::value_suite` | `throwing_less_value` | guard sorting/indexing assumptions |
| Copy/comparison counts are invisible | `cf::exception::value_suite` | `counted_exception_value` | inspect operation volume |

## Containers

| Assumption | Suite | Model | Fix Direction |
|---|---|---|---|
| Sequence containers are contiguous | `cf::container::sequence_suite` | `node_container<int>` | require `contiguous_range` only when needed |
| Sequence containers expose `data()` | `cf::container::sequence_suite` | `node_container<int>` | use iterators or require a data member |
| Containers are copyable | `cf::container::sequence_suite` | `move_only_container<int>` | move/reference containers or strengthen constraints |
| `push_back` cannot fail | `cf::container::sequence_suite` | `throwing_push_container<int>` | handle insertion failure |
| Traversal and insertion are invisible | `cf::container::sequence_suite` | `counted_container<int>` | inspect counts |

## Concurrency

| Assumption | Suite | Model | Fix Direction |
|---|---|---|---|
| `try_lock` always succeeds | `cf::concurrency::lockable_suite` | `failing_try_lock_mutex` | handle contention |
| `lock` never throws | `cf::concurrency::lockable_suite` | `throwing_lock_mutex` | handle acquisition failure |
| `unlock` never throws for lockable-like models | `cf::concurrency::lockable_suite` | `throwing_unlock_mutex` | require a nothrow unlock contract |
| Lock attempts are invisible | `cf::concurrency::lockable_suite` | `counted_mutex` | inspect lock counts |

## Strings

| Assumption | Suite | Model | Fix Direction |
|---|---|---|---|
| String-like values expose `c_str()` | `cf::strings::string_suite` | `non_null_terminated_string` | require `c_str` only for C interop |
| Contiguous character data is null-terminated | `cf::strings::string_suite` | `non_null_terminated_string` | pass size with pointer data |
| String-like values are copyable | `cf::strings::string_suite` | `move_only_string` | avoid copies or require copyability |
| Append cannot fail | `cf::strings::string_suite` | `throwing_append_string` | handle growth failure |
| Observation is free | `cf::strings::string_suite` | `counted_string` | reduce repeated scans and conversions |

## Numeric Values

| Assumption | Suite | Model | Fix Direction |
|---|---|---|---|
| Numeric-like values implicitly convert to `int` | `cf::numeric::arithmetic_suite` | `explicit_number` | cast explicitly or constrain conversion |
| Numeric-like values are copyable | `cf::numeric::arithmetic_suite` | `move_only_number` | avoid copies or require copyability |
| Nonzero division cannot fail | `cf::numeric::arithmetic_suite` | `throwing_division_number` | handle arithmetic exceptions |
| Arithmetic operations are invisible | `cf::numeric::arithmetic_suite` | `counted_number` | inspect operation counts |

## Callables

| Assumption | Suite | Model | Fix Direction |
|---|---|---|---|
| Callables are copyable | `cf::callable::invocable_suite` | `move_only_callable` | store by move or reference |
| Callables can be invoked through `const` | `cf::callable::invocable_suite` | `mutable_callable` | preserve mutability or constrain const calls |
| Callables can be invoked as rvalues | `cf::callable::invocable_suite` | `lvalue_only_callable` | preserve value category |
| Calls cannot throw | `cf::callable::invocable_suite` | `throwing_callable` | handle call exceptions |
| Calls/copies are invisible | `cf::callable::invocable_suite` | `counted_callable` | inspect counts |

## Allocators

| Assumption | Suite | Model | Fix Direction |
|---|---|---|---|
| Allocators are always equal | `cf::allocator::allocator_suite` | `stateful_allocator<int>` | respect allocator state |
| Allocator state propagates | `cf::allocator::allocator_suite` | `non_propagating_allocator<int>` | inspect propagation traits |
| Allocation cannot fail | `cf::allocator::allocator_suite` | `throwing_allocator<int>` | handle allocation failure |
| Allocation/deallocation balance is invisible | `cf::allocator::allocator_suite` | `counted_allocator<int>` | inspect allocation counts |

## Property Helper Mapping

| Helper | Common Use |
|---|---|
| `copy_constructible` | expose accidental copy requirements |
| `default_initializable` | expose accidental default construction |
| `move_constructible` | smoke-test move-only-friendly APIs |
| `nothrow_move_constructible` | expose exception-safety assumptions |
| `nothrow_copy_constructible` | expose nothrow-copy assumptions |
| `common_range` | expose iterator/sentinel equality assumptions |
| `sized_range` | expose size-query assumptions |
| `forward_range` | expose multi-pass assumptions |
| `contiguous_range` | expose raw-storage assumptions |
| `has_data` | expose direct storage access assumptions |
| `has_c_str` | expose C-string interop assumptions |
| `implicitly_convertible_to_int` | expose scalar conversion assumptions |
