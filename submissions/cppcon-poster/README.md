# CppCon Poster Submission Packet

This folder contains the working CppCon poster abstract packet for
ConceptFuzz++.

Current files:

- `conceptfuzzpp-poster-abstract.md`: editable three-page abstract source.
- `conceptfuzzpp-poster-abstract.tex`: LaTeX source for a TeX-based build.
- `../../output/pdf/conceptfuzzpp-poster-abstract.pdf`: generated PDF built
  from the LaTeX source with `tectonic`.
- `tools/build_cppcon_poster_pdf.py` (repository root) can regenerate a
  ReportLab-based fallback PDF when no TeX engine is available.

Build the LaTeX PDF with the `tectonic` engine
(https://tectonic-typesetting.github.io) from the repository root:

```sh
tectonic -o output/pdf submissions/cppcon-poster/conceptfuzzpp-poster-abstract.tex
```

Build the fallback PDF from the repository root:

```sh
python3 tools/build_cppcon_poster_pdf.py
```

The fallback build requires the `reportlab` package (`python3 -m pip install reportlab`).

When a TeX distribution is available, build the LaTeX source from the
repository root:

```sh
latexmk -pdf -interaction=nonstopmode -halt-on-error -outdir=output/pdf submissions/cppcon-poster/conceptfuzzpp-poster-abstract.tex
```

## Submission constraints

- single PDF, at most 3 pages
- required sections: Introduction, Relevance, Discussion, Completion Status
- full contact information and a brief biography must appear in the PDF
- CppCon 2026 deadline: 15 July 2026
