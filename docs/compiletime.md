# Compile-Time Value Archetypes

The compile-time suite focuses on hidden assumptions that regular values are
also safe for constant-evaluation-oriented APIs.

## Value Suite

`cf::compiletime::value_suite` currently contains:

| Model | Purpose |
|---|---|
| `constexpr_value` | friendly literal value usable during constant evaluation |
| `runtime_constructed_value` | regular value whose construction is runtime-only |
| `non_literal_value` | regular value with runtime object semantics |

`cf::compiletime::all_suite` and `cf::compiletime::suite` are aliases for
`value_suite`.

## Current Demo Failures

The built `conceptfuzzpp_bad_compiletime` example demonstrates:

- regular values are not necessarily literal or compile-time-oriented models
- compile-time assumptions should be separate from ordinary `std::regular`
  value requirements
