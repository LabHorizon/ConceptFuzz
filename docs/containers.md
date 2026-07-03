# Container Archetypes

The container suite focuses on sequence-container assumptions that generic
algorithms often inherit from tests written only with `std::vector`.

## Sequence Suite

`cf::container::sequence_suite` currently contains:

| Model | Purpose |
|---|---|
| `contiguous_container<int>` | friendly vector-like sized, contiguous, copyable baseline |
| `node_container<int>` | sized iterable sequence with no contiguity and no `data()` member |
| `move_only_container<int>` | contiguous sequence that cannot be copied |
| `throwing_push_container<int>` | vector-like sequence whose `push_back` can fail |
| `counted_container<int>` | measures iteration and insertion behavior |

`cf::container::all_suite` and `cf::container::suite` are aliases for
`sequence_suite`.

## Current Demo Failures

The built `conceptfuzzpp_bad_containers` example demonstrates:

- sequence containers are not always contiguous
- sequence containers do not always expose `data()`
- sequence containers are not always copy constructible
- insertion may throw
- counted containers make repeated traversal and insertion behavior visible
