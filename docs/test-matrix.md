# Test Matrix

## Range Models

| Model | Hidden Assumption Exposed |
|---|---|
| `single_pass_input_range<>` | algorithm consumes input twice |
| `non_common_input_range<>` | iterator and sentinel assumed identical |
| `sized_non_common_input_range<>` | sized range assumed to be common |
| `value_input_range<>` | dereference assumed to return real lvalue references |
| `proxy_input_range<>` | proxy-reference range mishandled |
| `move_only_input_range<>` | range copied unnecessarily |
| `move_only_input_view<>` | view copied unnecessarily and treated as borrowed |
| `borrowed_input_view<>` | validates APIs that safely return iterators from temporaries |
| `non_borrowed_input_view<>` | code returns iterators/views past lifetime |
| `common_forward_range<>` | validates that multi-pass assumptions belong under stronger constraints |

## Value Models

| Model | Hidden Assumption Exposed |
|---|---|
| `move_only_value` | accidental copy requirement |
| `no_default_value` | accidental default construction |
| `throwing_move_value` | missing exception-safety path |
| `counted_copy_value` | unintended copies |
| `explicit_value` | accidental implicit conversion |

## Compile-Time Value Models

| Model | Hidden Assumption Exposed |
|---|---|
| `runtime_constructed_value` | regular value assumed to be literal/compile-time-oriented |
| `non_literal_value` | runtime object semantics ignored by constant-evaluation APIs |

## Exception-Safety Value Models

| Model | Hidden Assumption Exposed |
|---|---|
| `throwing_copy_value` | copy construction or assignment assumed `noexcept` |
| `throwing_equality_value` | equality comparison assumed `noexcept` |
| `throwing_less_value` | ordering comparison assumed `noexcept` |
| `counted_exception_value` | copy and comparison operations hidden by friendly values |

## Container Models

| Model | Hidden Assumption Exposed |
|---|---|
| `contiguous_container<int>` | validates the friendly vector-like baseline |
| `node_container<int>` | sequence container assumed contiguous or assumed to expose `data()` |
| `move_only_container<int>` | sequence container copied unnecessarily |
| `throwing_push_container<int>` | insertion assumed infallible |
| `counted_container<int>` | iteration and insertion costs hidden by friendly containers |

## Concurrency Models

| Model | Hidden Assumption Exposed |
|---|---|
| `regular_mutex` | validates the friendly non-copyable lockable baseline |
| `failing_try_lock_mutex` | `try_lock` assumed to acquire immediately |
| `throwing_lock_mutex` | lock acquisition assumed non-throwing |
| `throwing_unlock_mutex` | lock release assumed non-throwing for all lockable-like models |
| `counted_mutex` | extra acquisition/release attempts hidden by friendly lockables |

## String Models

| Model | Hidden Assumption Exposed |
|---|---|
| `plain_string` | validates the friendly string-like baseline |
| `non_null_terminated_string` | string-like value assumed to expose `c_str()` or null-terminated storage |
| `move_only_string` | string-like value copied unnecessarily |
| `throwing_append_string` | append or push-back assumed infallible |
| `counted_string` | repeated observation and mutation hidden by friendly strings |

## Numeric Models

| Model | Hidden Assumption Exposed |
|---|---|
| `regular_number` | validates the friendly arithmetic-like baseline |
| `explicit_number` | numeric-like value assumed implicitly convertible to `int` |
| `move_only_number` | numeric-like value copied unnecessarily |
| `throwing_division_number` | nonzero division assumed infallible |
| `counted_number` | arithmetic operations and conversions hidden by friendly numbers |

## Callable Models

| Model | Hidden Assumption Exposed |
|---|---|
| `move_only_callable` | accidental copy requirement |
| `mutable_callable` | incorrect const invocation |
| `lvalue_only_callable` | forced rvalue invocation |
| `throwing_callable` | incorrect noexcept assumption |
| `counted_callable` | unintended copies, moves, assignments, and calls |

## Iterator Models

| Model | Hidden Assumption Exposed |
|---|---|
| `value_input_iterator<int>` | dereference assumed to return an lvalue reference |
| `proxy_input_iterator<int>` | proxy dereference mishandled |
| `proxy_forward_iterator<int>` | forward iterator assumed to return a real reference |
| `random_access_iterator<int>` | random-access iterator assumed to be contiguous |
| `counting_output_iterator<int>` | output iterator assumed to be readable |
| `throwing_increment_iterator<int>` | iterator increment assumed non-throwing |

## Allocator Models

| Model | Hidden Assumption Exposed |
|---|---|
| `stateful_allocator<int>` | allocator state discarded or ignored |
| `non_propagating_allocator<int>` | incorrect propagation assumption |
| `throwing_allocator<int>` | missing allocation-failure path |
| `counted_allocator<int>` | extra allocations or missing deallocations |
