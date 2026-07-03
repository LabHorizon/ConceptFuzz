#!/usr/bin/env python3
import csv
import html
import sys
from pathlib import Path


families = {
    "allocator::allocator_suite": "Allocator",
    "callable::invocable_suite": "Callable",
    "compiletime::value_suite": "Compile-time",
    "exception::value_suite": "Exception",
    "iterator::forward_suite": "Iterator",
    "iterator::input_suite": "Iterator",
    "iterator::output_suite": "Iterator",
    "iterator::random_access_suite": "Iterator",
    "container::sequence_suite": "Storage",
    "numeric::arithmetic_suite": "Numeric",
    "concurrency::lockable_suite": "Locking",
    "ranges::all_suite": "Ranges",
    "ranges::forward_suite": "Ranges",
    "ranges::input_suite": "Ranges",
    "ranges::lifetime_suite": "Ranges",
    "ranges::sized_suite": "Ranges",
    "regular::value_suite": "Values",
    "strings::string_suite": "Strings",
}


def chart(title, rows, out, color):
    width = 1100
    left = 270
    right = 80
    top = 70
    row_h = 30
    height = top + len(rows) * row_h + 40
    max_value = max((value for _, value in rows), default=1)
    bar_w = width - left - right

    parts = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}">',
        '<rect width="100%" height="100%" fill="#ffffff"/>',
        f'<text x="24" y="38" font-family="Arial, sans-serif" font-size="24" font-weight="700" fill="#111827">{html.escape(title)}</text>',
    ]

    for i, (label, value) in enumerate(rows):
        y = top + i * row_h
        filled = int(bar_w * value / max_value)
        parts.append(
            f'<text x="24" y="{y + 19}" font-family="Arial, sans-serif" font-size="14" fill="#374151">{html.escape(label)}</text>'
        )
        parts.append(f'<rect x="{left}" y="{y + 5}" width="{bar_w}" height="18" fill="#f3f4f6"/>')
        parts.append(f'<rect x="{left}" y="{y + 5}" width="{filled}" height="18" fill="{color}"/>')
        parts.append(
            f'<text x="{left + filled + 8}" y="{y + 19}" font-family="Arial, sans-serif" font-size="13" fill="#111827">{value}</text>'
        )

    parts.append("</svg>")
    out.write_text("\n".join(parts))


def main():
    if len(sys.argv) != 3:
        print("usage: render_corpus_charts.py <corpus-report.csv> <out-dir>", file=sys.stderr)
        return 2

    inp = Path(sys.argv[1])
    out_dir = Path(sys.argv[2])
    out_dir.mkdir(parents=True, exist_ok=True)

    rows = list(csv.DictReader(inp.read_text().splitlines()))

    by_suite = {}
    by_family = {}
    for row in rows:
        suite = row["suite"]
        family = families.get(suite, "Other")
        failed = int(row["failed"])
        by_suite[suite] = by_suite.get(suite, 0) + failed
        by_family[family] = by_family.get(family, 0) + 1

    suite_rows = sorted(by_suite.items(), key=lambda item: (-item[1], item[0]))
    family_rows = sorted(by_family.items(), key=lambda item: (-item[1], item[0]))

    chart("ConceptFuzz++ Corpus Failures By Suite", suite_rows, out_dir / "corpus-suite-failures.svg", "#2563eb")
    chart("ConceptFuzz++ Corpus Cases By Family", family_rows, out_dir / "corpus-family-cases.svg", "#059669")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
