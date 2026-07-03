# Diagnostics API

The diagnostics layer summarizes one or more `cf::report` values after suite
execution. It stays header-only and does not replace the text, Markdown, JSON,
or JUnit formatters.

## Single Report Helpers

`cf::summarize(report)` returns `cf::report_stats`:

| Field | Meaning |
|---|---|
| `cases` | number of checked cases, always `1` for a single report |
| `total` | total model evaluations |
| `passed` | passing model evaluations |
| `failed` | failing model evaluations |
| `ok()` | true when `failed == 0` |
| `pass_rate()` | `passed / total`, or `1.0` for an empty report |
| `fail_rate()` | `failed / total`, or `0.0` for an empty report |

Other helpers:

- `cf::failed_models(report)`
- `cf::failure_messages(report)`
- `cf::count_failures_for_model(report, "name")`
- `cf::count_failures_with_message(report, "message")`
- `cf::contains_failure(report, "model", "message")`
- `cf::group_failures_by_model(report)`
- `cf::group_failures_by_message(report)`

These helpers are intentionally substring-based where a filter is involved.
That keeps them usable with implementation-defined type spelling while still
being deterministic for tests.

## Report Bundles

`cf::report_bundle` stores multiple reports and exposes aggregate counts:

```cpp
cf::report_bundle bundle;
bundle.add(cf::properties::copy_constructible<cf::regular::value_suite>());
bundle.add(cf::properties::common_range<cf::ranges::input_suite>());

std::cout << bundle.summary() << '\n';
std::cout << bundle.to_markdown();
```

Bundle methods:

- `reports()`
- `ok()`
- `cases()`
- `total()`
- `passed()`
- `failed()`
- `stats()`
- `summary()`
- `to_markdown()`

The bundle Markdown table is meant for demo transcripts, CI summaries, and
poster snippets. It does not include every individual failure because full
failure details are still available through each underlying `cf::report`.

## Demo

`conceptfuzzpp_diagnostics_showcase` builds a three-case bundle across ranges,
strings, and numeric values. It prints a short summary followed by a Markdown
table that is stable enough to paste into a README or poster draft.
