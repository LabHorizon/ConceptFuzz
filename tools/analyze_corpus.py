#!/usr/bin/env python3
import csv
import sys
from pathlib import Path


families = {
    "ranges::input_suite": "Range traversal",
    "ranges::forward_suite": "Range traversal",
    "ranges::sized_suite": "Range traversal",
    "ranges::lifetime_suite": "Range lifetime",
    "ranges::all_suite": "Range traversal",
    "iterator::input_suite": "Iterator reference",
    "iterator::forward_suite": "Iterator reference",
    "iterator::random_access_suite": "Iterator category",
    "iterator::output_suite": "Iterator direction",
    "container::sequence_suite": "Storage layout",
    "regular::value_suite": "Value regularity",
    "exception::value_suite": "Exception boundary",
    "strings::string_suite": "String interop",
    "numeric::arithmetic_suite": "Numeric interop",
    "callable::invocable_suite": "Callable storage",
    "allocator::allocator_suite": "Allocator behavior",
    "concurrency::lockable_suite": "Lock behavior",
    "compiletime::value_suite": "Compile-time use",
}


def pct(num, den):
    if den == 0:
        return "0.0%"
    return f"{(100.0 * num / den):.1f}%"


def main():
    if len(sys.argv) != 3:
        print("usage: analyze_corpus.py <corpus-report.csv> <out.md>", file=sys.stderr)
        return 2

    inp = Path(sys.argv[1])
    outp = Path(sys.argv[2])
    rows = list(csv.DictReader(inp.read_text().splitlines()))

    by_suite = {}
    failing_cases = 0
    for row in rows:
        suite = row["suite"]
        total = int(row["total"])
        passed = int(row["passed"])
        failed = int(row["failed"])
        if failed > 0:
            failing_cases += 1
        item = by_suite.setdefault(
            suite,
            {
                "family": families.get(suite, "Unclassified"),
                "cases": 0,
                "total": 0,
                "passed": 0,
                "failed": 0,
            },
        )
        item["cases"] += 1
        item["total"] += total
        item["passed"] += passed
        item["failed"] += failed

    cases = len(rows)
    total = sum(item["total"] for item in by_suite.values())
    passed = sum(item["passed"] for item in by_suite.values())
    failed = sum(item["failed"] for item in by_suite.values())

    lines = [
        "# Corpus Analysis",
        "",
        f"- cases: {cases}",
        f"- expected-failure cases: {failing_cases}",
        f"- model evaluations: {total}",
        f"- passing evaluations: {passed}",
        f"- failing evaluations: {failed}",
        f"- failure density: {pct(failed, total)}",
        "",
        "| Family | Suite | Cases | Model Evaluations | Failures | Failure Density |",
        "|---|---|---:|---:|---:|---:|",
    ]

    for suite, item in sorted(by_suite.items(), key=lambda pair: (pair[1]["family"], pair[0])):
        lines.append(
            "| "
            + item["family"]
            + " | `"
            + suite
            + "` | "
            + str(item["cases"])
            + " | "
            + str(item["total"])
            + " | "
            + str(item["failed"])
            + " | "
            + pct(item["failed"], item["total"])
            + " |"
        )

    lines.append("")
    outp.write_text("\n".join(lines))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
