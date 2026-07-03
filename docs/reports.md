# Reports

`cf::check` returns a `cf::report`. The report is intentionally simple enough
to inspect directly in tests and rich enough to print in examples.

## Fields

Each `cf::failure` contains:

| Field | Meaning |
|---|---|
| `suite` | suite name used for the run |
| `model` | concrete archetype that triggered the failure |
| `case_name` | user-provided case name |
| `message` | failed expectation or exception text |
| `assumption` | model-specific hidden assumption hint |
| `suggestion` | model-specific fix direction |

## Formatting

`cf::report::summary()` returns one line:

```txt
bad assumption: values are copyable: 5/6 passed
```

`cf::report::to_string()` returns the summary plus failure details:

```txt
bad assumption: values are copyable: 5/6 passed
  cf::archetypes::move_only_value: value is move-only
    assumption: value is movable but not copy constructible
    try: move the value, take by forwarding reference, or require copy_constructible
```

`operator<<` prints `to_string()` by default. Use `to_string(false)` when a
compact report without hints is preferable.

## Structured Formats

`include/conceptfuzz/core/format.hpp` adds:

| API | Output |
|---|---|
| `cf::to_markdown(report)` | Markdown summary plus failure table |
| `cf::to_json(report)` | compact JSON for scripts and dashboards |
| `cf::to_junit(report)` | JUnit-style XML for CI artifact ingestion |
| `cf::format_report(report, cf::report_format::text)` | plain text |
| `cf::format_report(report, cf::report_format::markdown)` | Markdown |
| `cf::format_report(report, cf::report_format::json)` | JSON |
| `cf::format_report(report, cf::report_format::junit)` | JUnit XML |

The format helpers escape JSON and XML strings so model names, messages, hints,
and user-provided case names can be emitted safely.
