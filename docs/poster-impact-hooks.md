# Poster Impact Hooks

Use this as the three-page impact filter. The goal is not to show every suite;
it is to show a reviewer a familiar C++ trap, then show that ConceptFuzz++ makes
the trap executable.

## Top Three

| Rank | Hook | Why It Lands | ConceptFuzz++ Check |
|---:|---|---|---|
| 1 | `std::vector<bool>`-style proxy references | Widely recognized proxy-reference trap; breaks code that assumes `*it` is a real `T&`. | `cf::iterator::forward_suite` |
| 2 | Single-pass input stream consumed twice | Familiar from `istream_iterator`/stream-like ranges; normal `std::vector` tests hide it. | `cf::ranges::input_suite` |
| 3 | Random-access is not contiguous | Pointer tests pass, but random-access does not imply raw storage. | `cf::iterator::random_access_suite` |

## Strong Backups

| Hook | Why It Lands | ConceptFuzz++ Check |
|---|---|---|
| `std::string`/C API assumption | `std::string` works, but string-like data is not always null-terminated or `c_str`-backed. | `cf::strings::string_suite` |
| Node-based sequence is not raw contiguous storage | `std::vector<int>` passes `data()`-style raw-buffer uploads, but a conforming node-based sequence has no contiguous buffer. | `cf::container::sequence_suite` |
| Non-borrowed temporary range | `string_view` and borrowed views are safe, but not every view can return iterators from temporaries. | `cf::ranges::lifetime_suite` |
| Output iterator is write-only | `vector<int>::iterator` tests pass because it is readable and writable; real output iterators are not readable. | `cf::iterator::output_suite` |
| Stateful/throwing allocator | `std::allocator` hides allocation failure and state/propagation assumptions. | `cf::allocator::allocator_suite` |
| Move-only callable | `std::function` hides copy requirements; modern callback-style APIs often need move-only callables. | `cf::callable::invocable_suite` |

## Web-Backed Anchors

- cppreference documents that `std::vector<bool>` does not necessarily store
  elements contiguously and returns a proxy `reference` from element access:
  <https://en.cppreference.com/w/cpp/container/vector_bool>
- cppreference documents `std::vector<bool>::reference` as a proxy for a single
  bit:
  <https://en.cppreference.com/w/cpp/container/vector_bool/reference>
- cppreference describes `std::input_iterator` separately from
  `std::forward_iterator`, where forward iteration adds multi-pass support:
  <https://en.cppreference.com/w/cpp/iterator/input_iterator>
- cppreference states that `std::contiguous_iterator` refines
  `std::random_access_iterator` by guaranteeing contiguous memory:
  <https://en.cppreference.com/w/cpp/iterator/contiguous_iterator>
- cppreference notes that `std::output_iterator` is writable and algorithms on
  output iterators should be single-pass:
  <https://en.cppreference.com/w/cpp/iterator/output_iterator>
- cppreference notes that `std::string_view` lifetime is the programmer's
  responsibility:
  <https://en.cppreference.com/w/cpp/string/basic_string_view>

## Three-Page Recommendation

Page 1 should open with the generated poster-hook transcript, but visually
highlight only the top three hooks. Page 2 can show the failure report anatomy:
model, hidden assumption, fix direction. Page 3 should show the corpus evidence
and limitations.
