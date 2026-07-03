#!/usr/bin/env python3
from pathlib import Path

from reportlab.lib import colors
from reportlab.lib.enums import TA_LEFT
from reportlab.lib.pagesizes import letter
from reportlab.lib.styles import ParagraphStyle, getSampleStyleSheet
from reportlab.lib.units import inch
from reportlab.platypus import (
    ListFlowable,
    ListItem,
    PageBreak,
    Paragraph,
    SimpleDocTemplate,
    Spacer,
    Table,
    TableStyle,
)


root = Path(__file__).resolve().parents[1]
out = root / "output" / "pdf" / "conceptfuzzpp-cppcon-poster-abstract.pdf"
out.parent.mkdir(parents=True, exist_ok=True)

styles = getSampleStyleSheet()
styles.add(
    ParagraphStyle(
        name="TitleBlock",
        parent=styles["Title"],
        alignment=TA_LEFT,
        fontName="Helvetica-Bold",
        fontSize=20,
        leading=24,
        spaceAfter=12,
    )
)
styles.add(
    ParagraphStyle(
        name="Section",
        parent=styles["Heading2"],
        fontName="Helvetica-Bold",
        fontSize=13,
        leading=16,
        spaceBefore=8,
        spaceAfter=5,
    )
)
styles.add(
    ParagraphStyle(
        name="Body",
        parent=styles["BodyText"],
        fontName="Helvetica",
        fontSize=9.5,
        leading=12.2,
        spaceAfter=5,
    )
)
styles.add(
    ParagraphStyle(
        name="Small",
        parent=styles["BodyText"],
        fontName="Helvetica",
        fontSize=8.4,
        leading=10.2,
        spaceAfter=3,
    )
)
styles.add(
    ParagraphStyle(
        name="CodeBlock",
        parent=styles["Code"],
        fontName="Courier",
        fontSize=7.4,
        leading=9.0,
        borderColor=colors.HexColor("#C7CED8"),
        borderWidth=0.4,
        borderPadding=5,
        backColor=colors.HexColor("#F7F8FA"),
        spaceBefore=4,
        spaceAfter=6,
    )
)


def p(text, style="Body"):
    return Paragraph(text, styles[style])


def bullets(items):
    return ListFlowable(
        [ListItem(p(item, "Body"), leftIndent=12) for item in items],
        bulletType="bullet",
        leftIndent=14,
        bulletFontSize=7,
        bulletOffsetY=2,
        spaceAfter=4,
    )


def page_footer(canvas, doc):
    canvas.saveState()
    canvas.setFont("Helvetica", 8)
    canvas.setFillColor(colors.HexColor("#657083"))
    canvas.drawString(0.58 * inch, 0.42 * inch, "ConceptFuzz++ CppCon poster abstract draft")
    canvas.drawRightString(7.92 * inch, 0.42 * inch, f"Page {doc.page}")
    canvas.restoreState()


doc = SimpleDocTemplate(
    str(out),
    pagesize=letter,
    leftMargin=0.58 * inch,
    rightMargin=0.58 * inch,
    topMargin=0.55 * inch,
    bottomMargin=0.62 * inch,
)

story = []

story.append(p("ConceptFuzz++: Fuzzing the Type Space of Generic C++", "TitleBlock"))
story.append(p("Introduction", "Section"))
story.append(
    p(
        "C++20 concepts check whether required expressions are valid; they do not check "
        "whether generic code respects the semantic shape of every conforming model. A "
        "function that passes tests with <b>std::vector&lt;int&gt;</b>, <b>std::string</b>, "
        "<b>std::function</b>, pointers, and <b>std::allocator</b> can still fail for valid "
        "single-pass ranges, proxy references, non-contiguous random-access iterators, "
        "non-borrowed views, move-only callables, and stateful or failing allocators."
    )
)
story.append(
    p(
        "ConceptFuzz++ is a header-only C++20/23 test library that treats types as "
        "fuzzing inputs. Users write a property once and run it across curated suites of "
        "conforming but inconvenient archetypes. Each failure report names the model, "
        "the hidden assumption, and a concrete fix direction, such as caching an input "
        "range before replaying it or requiring <b>std::ranges::forward_range</b> when a "
        "multi-pass algorithm really needs multi-pass traversal."
    )
)

story.append(p("Relevance", "Section"))
story.append(
    p(
        "The poster addresses a common gap in C++ testing: value fuzzers and ordinary "
        "unit tests are strong at exploring inputs for a chosen type, but generic C++ "
        "often fails because the chosen type was too friendly. ConceptFuzz++ makes that "
        "type-space risk visible in a form C++ developers can run in ordinary tests."
    )
)
story.append(
    p(
        "The most reviewer-friendly examples are familiar C++ traps. A "
        "<b>std::vector&lt;bool&gt;</b>-style proxy reference breaks code that assumes "
        "<b>*it</b> is a real <b>T&amp;</b>. A stream-like input range breaks code that "
        "consumes the same range twice. A random-access iterator breaks code that treats "
        "pointer tests as proof of contiguous storage."
    )
)

hook_rows = [
    ["Hook", "Suite", "Result"],
    ["vector fuzz passes; single-pass stream fails replay", "ranges::input_suite", "10/11"],
    ["pointer tests pass; random-access is not contiguous", "iterator::random_access_suite", "0/1"],
    ["vector<bool>-style proxy breaks address-taking", "iterator::forward_suite", "1/2"],
    ["string literal tests pass; temporary dangles", "ranges::lifetime_suite", "1/3"],
    ["vector iterator passes; output iterator cannot be read", "iterator::output_suite", "0/1"],
]
table = Table(hook_rows, colWidths=[3.58 * inch, 2.25 * inch, 0.68 * inch], repeatRows=1)
table.setStyle(
    TableStyle(
        [
            ("BACKGROUND", (0, 0), (-1, 0), colors.HexColor("#EEF2F7")),
            ("TEXTCOLOR", (0, 0), (-1, 0), colors.HexColor("#1F2937")),
            ("FONTNAME", (0, 0), (-1, 0), "Helvetica-Bold"),
            ("FONTNAME", (0, 1), (-1, -1), "Helvetica"),
            ("FONTSIZE", (0, 0), (-1, -1), 7.7),
            ("LEADING", (0, 0), (-1, -1), 9.2),
            ("GRID", (0, 0), (-1, -1), 0.25, colors.HexColor("#CBD5E1")),
            ("VALIGN", (0, 0), (-1, -1), "TOP"),
            ("ALIGN", (2, 1), (2, -1), "RIGHT"),
            ("LEFTPADDING", (0, 0), (-1, -1), 4),
            ("RIGHTPADDING", (0, 0), (-1, -1), 4),
        ]
    )
)
story.append(table)
story.append(Spacer(1, 5))
story.append(
    p(
        "The full poster hook run currently covers 9 cases and reports 29/39 model "
        "evaluations passing, with 10 intentional failures that ordinary friendly tests miss.",
        "Small",
    )
)

story.append(PageBreak())

story.append(p("Discussion", "Section"))
story.append(
    p(
        "ConceptFuzz++ provides named suites for ranges, iterators, regular values, "
        "compile-time values, exception-safety values, containers, strings, numeric-like "
        "values, callables, allocators, and lockable-like objects. A test looks like this:"
    )
)
story.append(
    p(
        "auto report = cf::check&lt;cf::ranges::input_suite&gt;(<br/>"
        "&nbsp;&nbsp;&nbsp;&nbsp;\"input range consumed twice\",<br/>"
        "&nbsp;&nbsp;&nbsp;&nbsp;[]&lt;class tag&gt;(tag) {<br/>"
        "&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;using rng = typename tag::type;<br/>"
        "&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;rng xs{std::array&lt;int, 4&gt;{1, 2, 3, 4}};<br/>"
        "&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;cf::expect(replay_checksum(xs) == 20,<br/>"
        "&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;\"input range cannot be replayed\");<br/>"
        "&nbsp;&nbsp;&nbsp;&nbsp;});",
        "CodeBlock",
    )
)
story.append(
    p(
        "For a single-pass model, the report points at the stronger-than-declared "
        "assumption and gives a fix direction: cache values before replaying, or require "
        "<b>std::ranges::forward_range</b>. The same pattern applies to "
        "<b>contiguous_range</b> requirements, borrowed-range lifetime requirements, "
        "copyability assumptions, and allocator behavior."
    )
)
story.append(
    p(
        "The design intentionally favors curated, explainable archetypes over arbitrary "
        "type generation. That makes the failures useful in code review: the developer "
        "can see which standard-library boundary was crossed and decide whether to "
        "weaken the implementation or strengthen the concept constraint."
    )
)
story.append(p("Current evidence in the repository:", "Body"))
story.append(
    bullets(
        [
            "300 real-world-style corpus cases.",
            "1,661 model evaluations with 622 expected failures.",
            "9 poster-hook examples that pass ordinary STL/value-style checks first.",
            "5 installed-package downstream smoke examples.",
            "Debug and release CTest runs passing 34/34 tests.",
            "Generated Markdown, JSON, CSV, SVG, transcript, benchmark, and downstream report artifacts.",
        ]
    )
)

story.append(PageBreak())

story.append(p("Completion Status", "Section"))
story.append(
    p(
        "Completed work includes the header-only library, CMake/package smoke tests, "
        "the concept suites listed above, demo executables, corpus runner, benchmark "
        "snapshot, downstream smoke corpus, report formatting, and poster-specific hook "
        "examples. The repository currently verifies through the <b>tools/verify_all.sh</b> workflow."
    )
)
story.append(p("Work expected before the poster presentation:", "Body"))
story.append(
    bullets(
        [
            "Add more independent downstream examples from real open-source generic code.",
            "Turn the top three hooks into a polished poster board panel with QR links.",
            "Include one fixed-code walkthrough for each of the top examples.",
            "Replace the contact and biography placeholders below before submission.",
        ]
    )
)
story.append(
    p(
        "<b>Limitations:</b> ConceptFuzz++ does not prove generic code correct, synthesize "
        "arbitrary concepts, or replace value fuzzing. The current claim is narrower: it is "
        "an executable assumption-testing layer that finds concept-boundary bugs ordinary "
        "friendly-type tests miss."
    )
)

story.append(p("Supporting Material", "Section"))
story.append(
    bullets(
        [
            "docs/poster-impact-hooks.md",
            "build/demo-transcript.md",
            "build/benchmark/benchmark.md",
            "build/corpus-summary.txt",
            "build/downstream-corpus-report.md",
        ]
    )
)
story.append(
    p("<b>Presenter contact:</b> Satwik Sinha, singh.vais@northeastern.edu, independent.")
)
story.append(
    p(
        "<b>Brief biography:</b> Satwik Sinha is an independent C++ developer and the "
        "author of ConceptFuzz++. His work focuses on generic programming, C++20 "
        "concepts, and test tooling that makes template contracts executable. "
        "ConceptFuzz++ grew out of investigating why concept-constrained code still "
        "breaks on conforming but inconvenient types."
    )
)

doc.build(story, onFirstPage=page_footer, onLaterPages=page_footer)
print(out)
