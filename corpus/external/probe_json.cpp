// ConceptFuzz++ external probe: nlohmann/json v3.11.3 (single header)
// Pinned: tag v3.11.3, commit 9cca280a4d0ccf0c08f47a99aa71d1b0e52f8d03
//
// Build (from repo root):
//   c++ -std=c++20 -I include \
//       -I build/external/deps/nlohmann_json/single_include \
//       corpus/external/probe_json.cpp && ./a.out
//
// Probes that do NOT compile live behind -DPROBE_<NAME> blocks so each failure
// is reproducible in isolation; the observed first error line (AppleClang 17)
// is documented above each block.
//
// Headline: nlohmann::json's iterator entry points require *Cpp17* iterators
// (legacy std::iterator_traits), so conforming C++20 std::input_iterator types
// (void-returning post-increment, proxy references, non-common sentinels) are
// rejected -- mostly with errors surfacing inside detail::input_adapter rather
// than a named constraint.

#include <conceptfuzz/archetypes/allocators.hpp>
#include <conceptfuzz/archetypes/ranges.hpp>
#include <conceptfuzz/archetypes/values.hpp>

#include <nlohmann/json.hpp>

#include <array>
#include <cstdio>

namespace arch = cf::archetypes;
using nlohmann::json;

static void report(const char *name, bool ok, const char *why = "") {
    std::printf("PROBE %s: %s%s\n", name, ok ? "ok" : "FAILED: ", ok ? "" : why);
}

// ---------------------------------------------------------------------------
// PROBE parse_forward_iterator (COMPILES, PASSES)
// json::parse(first, last) with cf ref_forward_iterator<char>: a minimal
// Cpp17-compatible forward iterator works fine. Contrast with the two
// rejected C++20 input iterators below.
// ---------------------------------------------------------------------------
static void probe_parse_forward_iterator() {
    char text[] = {'[', '1', ',', '2', ']'};
    json j = json::parse(arch::ref_forward_iterator<char>(text),
                         arch::ref_forward_iterator<char>(text + sizeof(text)));
    report("parse_forward_iterator", j.is_array() && j.size() == 2 && j[1] == 2);
}

// ---------------------------------------------------------------------------
// PROBE parse_proxy_input_iterator
// json::parse(first, last) with cf proxy_input_iterator<char> (conforming
// C++20 std::input_iterator; operator* yields proxy_ref<char>, post-increment
// returns void). DOES NOT COMPILE: parse is declared template<typename
// IteratorType> with no constraint; legacy iterator_traits is empty for a
// C++20-only iterator, and the error erupts inside detail::input_adapter.
// First error line observed:
//   json.hpp:6498:58: error: no type named 'value_type' in
//   'std::iterator_traits<cf::archetypes::proxy_input_iterator<char>>'
// ---------------------------------------------------------------------------
#if defined(PROBE_PARSE_PROXY_INPUT_ITERATOR)
static void probe_parse_proxy_input_iterator() {
    char text[] = {'[', '1', ',', '2', ']'};
    json j = json::parse(arch::proxy_input_iterator<char>(text),
                         arch::proxy_input_iterator<char>(text + sizeof(text)));
    report("parse_proxy_input_iterator", j.is_array() && j.size() == 2);
}
#endif

// ---------------------------------------------------------------------------
// PROBE parse_single_pass_range
// json::parse(range) with cf single_pass_input_range<char> (C++20 input_range
// with a non-common sentinel). DOES NOT COMPILE: no input_adapter overload
// matches a range whose begin/end types differ and whose iterator is
// C++20-only; the failure surfaces from inside parse's body, not a constraint
// on parse itself.
// First error line observed:
//   json.hpp:23323:16: error: no matching function for call to 'input_adapter'
// ---------------------------------------------------------------------------
#if defined(PROBE_PARSE_SINGLE_PASS_RANGE)
static void probe_parse_single_pass_range() {
    arch::single_pass_input_range<char, 5> r({'[', '1', ',', '2', ']'});
    json j = json::parse(r);
    report("parse_single_pass_range", j.is_array() && j.size() == 2);
}
#endif

// ---------------------------------------------------------------------------
// PROBE ctor_iter_pair_foreign_input
// json(first, last) with cf ref_input_iterator<int> (conforming C++20
// std::input_iterator over int). DOES NOT COMPILE: the iterator-pair
// constructor is SFINAE-restricted to json's OWN iterator/const_iterator, so
// any foreign iterator is rejected cleanly at the API boundary.
// First error line observed:
//   probe_json.cpp: error: no matching constructor for initialization of
//   'json' (aka 'basic_json<>')
// ---------------------------------------------------------------------------
#if defined(PROBE_CTOR_ITER_PAIR_FOREIGN_INPUT)
static void probe_ctor_iter_pair_foreign_input() {
    std::array<int, 3> a{1, 2, 3};
    json j(arch::ref_input_iterator<int>(a.data()),
           arch::ref_input_iterator<int>(a.data() + a.size()));
    report("ctor_iter_pair_foreign_input", j.size() == 3);
}
#endif

// ---------------------------------------------------------------------------
// PROBE insert_foreign_iterators
// json::insert(pos, first, last) with cf ref_input_iterator<int>.
// DOES NOT COMPILE: all range-insert overloads require json's own
// const_iterator; a foreign iterator pair is rejected cleanly at the boundary.
// First error line observed:
//   probe_json.cpp: error: no matching member function for call to 'insert'
// ---------------------------------------------------------------------------
#if defined(PROBE_INSERT_FOREIGN_ITERATORS)
static void probe_insert_foreign_iterators() {
    std::array<int, 3> a{1, 2, 3};
    json j = json::array();
    j.insert(j.end(), arch::ref_input_iterator<int>(a.data()),
             arch::ref_input_iterator<int>(a.data() + a.size()));
    report("insert_foreign_iterators", j.size() == 3);
}
#endif

// ---------------------------------------------------------------------------
// PROBE from_move_only_value
// json j = cf move_only_value (implicitly convertible to int, not copyable).
// DOES NOT COMPILE: the CompatibleType conversion constructor SFINAEs away
// (clean rejection), even though the value converts to int.
// First error line observed:
//   probe_json.cpp: error: no viable conversion from 'arch::move_only_value'
//   to 'json' (aka 'basic_json<>')
// ---------------------------------------------------------------------------
#if defined(PROBE_FROM_MOVE_ONLY_VALUE)
static void probe_from_move_only_value() {
    json j = arch::move_only_value(7);
    report("from_move_only_value", j.is_number_integer() && j == 7);
}
#endif

// ---------------------------------------------------------------------------
// PROBE basic_json_counted_allocator (COMPILES, PASSES)
// basic_json instantiated with cf counted_allocator (stateful,
// is_always_equal == false) round-trips a document. Note: basic_json
// default-constructs its allocators internally, so a stateful counting
// instance cannot actually be injected -- state is silently ignored.
// ---------------------------------------------------------------------------
using counted_json = nlohmann::basic_json<std::map, std::vector, std::string, bool,
                                          std::int64_t, std::uint64_t, double,
                                          arch::counted_allocator>;
static void probe_basic_json_counted_allocator() {
    counted_json j = counted_json::parse(R"({"k":[1,2,3]})");
    report("basic_json_counted_allocator",
           j["k"].size() == 3 && j.dump() == R"({"k":[1,2,3]})");
}

int main() {
    probe_parse_forward_iterator();
    probe_basic_json_counted_allocator();
#if defined(PROBE_PARSE_PROXY_INPUT_ITERATOR)
    probe_parse_proxy_input_iterator();
#endif
#if defined(PROBE_PARSE_SINGLE_PASS_RANGE)
    probe_parse_single_pass_range();
#endif
#if defined(PROBE_CTOR_ITER_PAIR_FOREIGN_INPUT)
    probe_ctor_iter_pair_foreign_input();
#endif
#if defined(PROBE_INSERT_FOREIGN_ITERATORS)
    probe_insert_foreign_iterators();
#endif
#if defined(PROBE_FROM_MOVE_ONLY_VALUE)
    probe_from_move_only_value();
#endif
    return 0;
}
