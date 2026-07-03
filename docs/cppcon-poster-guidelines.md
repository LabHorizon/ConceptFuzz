# CppCon Poster Submission Guidelines

Source pages checked on 2026-06-22:

- <https://cppcon.org/poster-submissions/>
- <https://cppcon.org/submissions/>

## Poster Target

CppCon's poster session is for conversation around C++ projects, approaches,
design patterns, and technical work. The poster page says submissions should
report measurable work, such as implementation, benchmarking, or technical
analysis, and the work must have a strong C++ focus.

ConceptFuzz++ fits best as a poster on a C++ testing/tooling library for
generic programming. The strongest angle is practical: ordinary concrete-type
tests pass, then ConceptFuzz++ exposes hidden concept assumptions.

## Required Abstract Packet

The poster submission should be a single PDF attachment, no longer than three
pages. The required sections are:

- Introduction: title and brief overview of what the poster reports on.
- Relevance: why the work is interesting and what problems it addresses.
- Discussion: technical description of the presented topic.
- Completion Status: completed work and work expected before the CppCon poster
  presentation.

Supporting material such as results, references, and GitHub links can be
included. Poster presenters must also include full contact information and a
brief biography in the same PDF.

## 2026 Dates

- Submissions open: 1 June 2026
- Submission deadline: 15 July 2026
- Decision notifications by: 3 August 2026

## Poster Format

- Board size: landscape, 93 inches wide by 45 inches high usable area.
- Content should include author names/contact information, concise title,
  abstract/summary, technical description, results/conclusions, and links to
  supporting material.
- CppCon strongly suggests QR codes for links.
- At least one presenter is expected onsite before and during the opening-night
  reception.

## Main-Program Advice Worth Reusing

The main-program page is not the poster form, but its title/abstract advice is
useful:

- The title and first two abstract sentences should make the topic and audience
  value clear.
- The abstract should focus on practical C++ takeaways.
- Avoid unexplained jargon and insider language.
- Do not overpack code-heavy material; reviewers and attendees need time to
  absorb details.

## Implications For ConceptFuzz++

- Open with the familiar failure pattern, not the framework internals.
- Use the top three hooks: `std::vector<bool>` proxy references, single-pass
  input ranges, and random-access iterators that are not contiguous.
- Show the local evidence package: 300 corpus cases, 1,661 model evaluations,
  622 expected failures, 9 poster-hook cases, downstream smoke examples, and
  debug/release test status.
- Keep limitations explicit: ConceptFuzz++ is executable assumption testing,
  not formal verification, arbitrary concept synthesis, or broad production
  discovery-rate evidence.
