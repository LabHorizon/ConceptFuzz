# API Reference

This reference lists the public API exposed by the umbrella header.

## Umbrella Header

```cpp
#include <conceptfuzz/conceptfuzz.hpp>
```

The umbrella header includes:

- meta utilities
- core runner and reporting
- diagnostics
- property helpers
- archetype suites
- adapters
- version constants

## Meta

Namespace: `cf::meta`

| API | Purpose |
|---|---|
| `typelist<Ts...>` | compile-time type list |
| `list_size_v<list>` | number of types in a typelist |
| `list_empty_v<list>` | true when the typelist is empty |
| `front_t<list>` | first type in a typelist |
| `at_t<list, i>` | type at index `i` |
| `push_front_t<list, T>` | prepend a type |
| `push_back_t<list, T>` | append a type |
| `concat_t<a, b>` | concatenate two typelists |
| `contains_v<list, T>` | true when `T` appears in the list |
| `type_tag<T>` | value-level carrier for a type |
| `for_each_type<list>(fn)` | invoke a callable once per type |
| `for_each<list>(fn)` | alias-style convenience over type iteration |
| `type_name<T>()` | implementation-aware human-readable type name |

## Suites

Namespace: `cf`

| API | Purpose |
|---|---|
| `suite<id, typelist>` | named collection of models |
| `suite_types_t<suite>` | typelist behind a suite |
| `suite_size_v<suite>` | number of models in a suite |
| `for_each_model<suite>(fn)` | invoke a callable once per model tag |

Every suite id provides:

```cpp
static constexpr std::string_view name;
```

The runner uses that name in reports.

## Runner

Namespace: `cf`

| API | Purpose |
|---|---|
| `expect(bool, message)` | fail the current model with a message |
| `check<suite>(case_name, fn)` | run a property over every model |
| `check<suite>(case_name, config, fn)` | run with explicit runner config |
| `expectation_failure` | exception type thrown by `expect` |

Property lambdas use templated call syntax:

```cpp
auto out = cf::check<cf::ranges::input_suite>(
    "case name",
    []<class tag>(tag) {
        using model = typename tag::type;
    });
```

## Config

Namespace: `cf`

| Field | Purpose |
|---|---|
| `exhaustive` | continue after failures when true |
| `stop_on_first_failure` | stop after first failure when true and not exhaustive |

The default `check` overload runs exhaustively.

## Reports

Namespace: `cf`

| API | Purpose |
|---|---|
| `failure` | one failing model result |
| `report` | case-level suite result |
| `report::ok()` | true when no failures occurred |
| `report::failed()` | number of failures |
| `report::summary()` | compact text summary |
| `report::to_string(hints)` | text report |
| `operator<<` | stream text report |

Failure fields:

- `suite`
- `model`
- `case_name`
- `message`
- `assumption`
- `suggestion`

## Formatting

Namespace: `cf`

| API | Purpose |
|---|---|
| `report_format::text` | text output |
| `report_format::markdown` | Markdown output |
| `report_format::json` | JSON output |
| `report_format::junit` | JUnit-style XML output |
| `to_markdown(report)` | Markdown formatter |
| `to_json(report)` | JSON formatter |
| `to_junit(report)` | JUnit-style XML formatter |
| `format_report(report, format)` | format switch |
| `escape_json(text)` | JSON string escaping helper |
| `escape_xml(text)` | XML escaping helper |

## Diagnostics

Namespace: `cf`

| API | Purpose |
|---|---|
| `report_stats` | aggregate count structure |
| `failure_group` | grouped failure count |
| `summarize(report)` | summarize one report |
| `summarize(vector<report>)` | summarize many reports |
| `failed_models(report)` | list failing model names |
| `failure_messages(report)` | list failure messages |
| `count_failures_for_model(report, text)` | substring model count |
| `count_failures_with_message(report, text)` | substring message count |
| `contains_failure(report, model, message)` | substring failure lookup |
| `group_failures_by_model(report)` | group failures by model |
| `group_failures_by_message(report)` | group failures by message |
| `report_bundle` | aggregate multiple reports |

`report_bundle` methods:

- `add(report)`
- `reports()`
- `ok()`
- `cases()`
- `total()`
- `passed()`
- `failed()`
- `stats()`
- `summary()`
- `to_markdown()`

## Properties

Namespace: `cf::properties`

| API | Purpose |
|---|---|
| `copy_constructible<suite>()` | all models are copy constructible |
| `default_initializable<suite>()` | all models are default initializable |
| `move_constructible<suite>()` | all models are move constructible |
| `nothrow_move_constructible<suite>()` | all models move without throwing |
| `nothrow_copy_constructible<suite>()` | all models copy without throwing |
| `common_range<suite>()` | all models are common ranges |
| `sized_range<suite>()` | all models are sized ranges |
| `forward_range<suite>()` | all models are forward ranges |
| `contiguous_range<suite>()` | all models are contiguous ranges |
| `has_data<suite>()` | all models expose `data()` |
| `has_c_str<suite>()` | all models expose `c_str()` |
| `implicitly_convertible_to_int<suite>()` | all models convert implicitly to `int` |

Every property helper accepts an optional case name.

## Adapters

Namespaces:

- `cf::adapters::plain`
- `cf::adapters::static_asserts`
- `cf::adapters::catch2`
- `cf::adapters::gtest`

Plain adapter:

| API | Purpose |
|---|---|
| `plain::check<suite>(name, fn)` | run a property and return the `report` |
| `plain::check<suite>(name, config, fn)` | run with explicit runner config |
| `plain::require<suite>(name, fn)` | run a property and throw `expectation_failure` on failure |
| `plain::require<suite>(name, config, fn)` | run with config and throw on failure |
| `plain::require_ok(report)` | throw `expectation_failure` when a report has failures |

Static assertion helpers:

| API | Purpose |
|---|---|
| `all_models_v<suite, pred>` | every model satisfies predicate |
| `any_model_v<suite, pred>` | at least one model satisfies predicate |
| `passing_models_v<suite, pred>` | passing model count |
| `failing_models_v<suite, pred>` | failing model count |

Macros:

- `CF_CHECK_SUITE`
- `CF_CHECK_SUITE_WITH_CONFIG`
- `CF_EXPECT`
- `CF_EXPECT_MSG`
- `CF_MODEL_TYPE`
- `CF_FUZZ_RANGE`
- `CF_FUZZ_VALUE`
- `CF_FUZZ_CALLABLE`
- `CF_FUZZ_ALLOCATOR`
- `CF_STATIC_ASSERT_SUITE`
- `CF_STATIC_ASSERT_ANY`
- `CF_CATCH2_CHECK_SUITE`
- `CF_CATCH2_REQUIRE_SUITE`
- `CF_GTEST_EXPECT_SUITE`
- `CF_GTEST_ASSERT_SUITE`

## Main Suites

| Namespace | Suite |
|---|---|
| `cf::ranges` | `input_suite` |
| `cf::ranges` | `forward_suite` |
| `cf::ranges` | `sized_suite` |
| `cf::ranges` | `lifetime_suite` |
| `cf::iterator` | `input_suite` |
| `cf::iterator` | `forward_suite` |
| `cf::iterator` | `random_access_suite` |
| `cf::iterator` | `output_suite` |
| `cf::regular` | `value_suite` |
| `cf::compiletime` | `value_suite` |
| `cf::exception` | `value_suite` |
| `cf::container` | `sequence_suite` |
| `cf::concurrency` | `lockable_suite` |
| `cf::strings` | `string_suite` |
| `cf::numeric` | `arithmetic_suite` |
| `cf::callable` | `invocable_suite` |
| `cf::allocator` | `allocator_suite` |

Most namespaces also expose `all_suite` and `suite` aliases for their current
primary suite.

## Version

Namespace: `cf`

The version header exposes project version constants. Use them for compile-time
diagnostics and package smoke tests, not for feature detection yet.
