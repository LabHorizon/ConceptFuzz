# FAQ

## Is ConceptFuzz++ a fuzzer?

It fuzzes the type space of generic C++ code. It does not generate random
runtime values.

Traditional fuzzing asks:

> What inputs break this implementation?

ConceptFuzz++ asks:

> What conforming types break this generic assumption?

## Does a passing suite prove my algorithm correct?

No.

A passing suite means the property held for the curated model set in that
suite. It is regression evidence and design feedback, not formal proof.

## Why not fuzz arbitrary C++ concepts automatically?

Arbitrary concept fuzzing is too vague for a practical header-only library.
ConceptFuzz++ uses named suites because named suites have clear semantics,
clear failure messages, and clear fix directions.

## Should I weaken my implementation or strengthen my concept?

Both can be correct.

If the algorithm truly needs random access, contiguity, copyability, or
`c_str()`, strengthen the public contract.

If the algorithm can be written against a weaker concept, fix the
implementation and keep the broader API.

## Why are some archetypes not friendly?

The point is to represent legal but inconvenient types. Friendly tests with
`std::vector<int>`, `std::string`, and simple lambdas already cover the happy
path.

## Why do failure reports include suggestions?

A model name alone is not enough for a poster or CI report. Each model has a
hint explaining the hidden assumption and a likely fix direction.

## Can I use this with Catch2 or GoogleTest?

Yes. The project includes dependency-light Catch2-style and GoogleTest-style
macros. The core library does not depend on either framework.

## Can I use it in plain CTest?

Yes. Build a normal executable and use the plain adapter. Pass an existing
report to `cf::adapters::plain::require_ok`, which throws
`cf::expectation_failure` when the report has failures:

```cpp
int main() {
    auto out = cf::properties::common_range<cf::ranges::input_suite>();
    cf::adapters::plain::require_ok(out);
}
```

`cf::adapters::plain::require<suite>(name, fn)` runs a property and performs
the same throwing check in one step.

## Why are property helpers separate from suites?

Suites describe model sets. Property helpers describe common assumptions.
Keeping them separate lets the same suite be used for many properties.

## Why include diagnostics when reports already exist?

Reports are case-level. Diagnostics summarize and group one or more reports,
which is useful for dashboards, demo bundles, and CI summaries.
