# Allocator Archetypes

The allocator suite focuses on assumptions generic containers and storage code
often make about allocator state, propagation, and allocation failure.

## Allocator Suite

`cf::allocator::allocator_suite` currently contains:

| Model | Purpose |
|---|---|
| `regular_allocator<int>` | friendly stateless allocator baseline |
| `stateful_allocator<int>` | exposes incorrect always-equal allocator assumptions |
| `non_propagating_allocator<int>` | exposes ignored allocator propagation traits |
| `throwing_allocator<int>` | exposes missing allocation-failure paths |
| `counted_allocator<int>` | measures allocation and deallocation behavior |

`cf::allocator::all_suite` and `cf::allocator::suite` are currently aliases for
`allocator_suite`.

## Current Demo Failures

The built `conceptfuzzpp_bad_allocators` example demonstrates:

- allocators are not always equal
- allocator state does not always propagate on move assignment
- default allocation can fail
- counted allocators make allocation/deallocation balance visible
