# Iterator Archetypes

The iterator suites focus on assumptions generic algorithms often make after
checking only a broad iterator category.

## Input Suite

`cf::iterator::input_suite` contains:

| Model | Purpose |
|---|---|
| `ref_input_iterator<int>` | friendly input iterator baseline |
| `value_input_iterator<int>` | exposes dereference-by-value assumptions |
| `proxy_input_iterator<int>` | exposes proxy-reference assumptions |
| `throwing_increment_iterator<int>` | exposes ignored iterator-operation exceptions |

## Forward Suite

`cf::iterator::forward_suite` contains:

| Model | Purpose |
|---|---|
| `ref_forward_iterator<int>` | friendly reusable forward iterator baseline |
| `proxy_forward_iterator<int>` | exposes proxy dereference on multi-pass iterators |

## Other Suites

`cf::iterator::random_access_suite` contains `random_access_iterator<int>`,
which is random-access but not contiguous.

`cf::iterator::output_suite` contains `counting_output_iterator<int>`, which is
output-only and records writes and increments.

`cf::iterator::all_suite` concatenates the input, forward, random-access, and
output suites.

## Current Demo Failures

The built `conceptfuzzpp_bad_iterators` example demonstrates:

- input iterators do not always return lvalue references
- forward iterators do not always return lvalue references
- random-access iterators are not necessarily contiguous
- output iterators are not readable input iterators
- counted output iterators make write behavior visible
