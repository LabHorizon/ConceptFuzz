// ConceptFuzz++ external probe: cppitertools v2.1 (539a5be8359c4330b3f88ed1821f32bb5c89f5f6)
//
// Build (from repo root):
//   c++ -std=c++20 -I include -I build/external/deps \
//       corpus/external/probe_cppitertools.cpp -o probe_cppitertools && ./probe_cppitertools
//
// Each probe pairs one public cppitertools entry point with one ConceptFuzz++
// archetype. Probes that compile run in main() and print one line each.
// Probes that do NOT compile live behind #if defined(PROBE_<NAME>) with the
// observed first error line documented above the block.

#include <conceptfuzz/archetypes/ranges.hpp>

#include <cppitertools/chunked.hpp>
#include <cppitertools/cycle.hpp>
#include <cppitertools/sliding_window.hpp>
#include <cppitertools/sorted.hpp>
#include <cppitertools/unique_everseen.hpp>

#include <array>
#include <cstdio>
#include <vector>

using cf::archetypes::proxy_input_range;
using cf::archetypes::single_pass_input_range;

namespace {
bool report(const char *name, const std::vector<int> &got, const std::vector<int> &want) {
    if (got == want) {
        std::printf("PROBE %s: ok\n", name);
        return true;
    }
    std::printf("PROBE %s: FAILED: got", name);
    for (int v : got) std::printf(" %d", v);
    std::printf(", want");
    for (int v : want) std::printf(" %d", v);
    std::printf("\n");
    return false;
}
}  // namespace

int main() {
    bool ok = true;

    // iter::chunked over a single-pass input range with a non-common sentinel.
    // Observed: compiles and yields the right chunks.
    {
        single_pass_input_range<int, 4> r(std::array{1, 2, 3, 4});
        std::vector<int> out;
        for (auto &&chunk : iter::chunked(r, 2))
            for (auto &&v : chunk) out.push_back(v);
        ok &= report("chunked_single_pass", out, {1, 2, 3, 4});
    }

    // iter::sorted over a single-pass input range. sorted must buffer; observed
    // it does so without calling begin() a second time.
    {
        single_pass_input_range<int, 4> r(std::array{3, 1, 4, 2});
        std::vector<int> out;
        for (auto &&v : iter::sorted(r)) out.push_back(v);
        ok &= report("sorted_single_pass", out, {1, 2, 3, 4});
    }

    // iter::sorted over a range whose dereference is a proxy object, not int&.
    // Observed: proxy converts to int for comparison; correct order comes out.
    {
        proxy_input_range<int, 4> r(std::array{3, 1, 4, 2});
        std::vector<int> out;
        for (auto &&v : iter::sorted(r)) out.push_back(v);
        ok &= report("sorted_proxy", out, {1, 2, 3, 4});
    }

    // iter::sliding_window over a single-pass input range.
    {
        single_pass_input_range<int, 4> r(std::array{1, 2, 3, 4});
        std::vector<int> out;
        for (auto &&w : iter::sliding_window(r, 2))
            for (auto &&v : w) out.push_back(v);
        ok &= report("sliding_window_single_pass", out, {1, 2, 2, 3, 3, 4});
    }

    // iter::cycle over a single-pass input range. cycle.hpp never calls begin()
    // twice: it copies the first iterator into sub_begin_ and reassigns it on
    // wrap-around (multi-pass use of an input iterator). This "works" here only
    // because the archetype's storage stays valid; a true one-shot stream
    // (e.g. istream) would not replay.
    {
        single_pass_input_range<int, 4> r(std::array{1, 2, 3, 4});
        std::vector<int> out;
        int budget = 8;
        for (auto &&v : iter::cycle(r)) {
            out.push_back(v);
            if (--budget == 0) break;
        }
        ok &= report("cycle_single_pass", out, {1, 2, 3, 4, 1, 2, 3, 4});
    }

    // iter::unique_everseen over a single-pass input range (control: value
    // type int is hashable, so this one works).
    {
        single_pass_input_range<int, 4> r(std::array{1, 1, 2, 2});
        std::vector<int> out;
        for (auto &&v : iter::unique_everseen(r)) out.push_back(v);
        ok &= report("unique_everseen_single_pass", out, {1, 2});
    }

    return ok ? 0 : 1;
}

// DOES NOT COMPILE. Reproduce with -DPROBE_UNIQUE_EVERSEEN_PROXY.
// unique_everseen.hpp builds std::unordered_set<std::decay_t<iterator_deref<C>>>,
// i.e. it hashes the decayed *dereference* type (cf::archetypes::proxy_ref<int>)
// instead of the value type (int). No concept/static_assert names the
// requirement; the failure surfaces deep inside libc++. First error observed
// (AppleClang, c++ -std=c++20):
//   /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include/c++/v1/__hash_table:1029:50:
//   error: call to implicitly-deleted default constructor of 'hasher'
//   (aka 'std::hash<cf::archetypes::proxy_ref<int>>')
#if defined(PROBE_UNIQUE_EVERSEEN_PROXY)
void probe_unique_everseen_proxy() {
    proxy_input_range<int, 4> r(std::array{1, 1, 2, 2});
    for (auto &&v : iter::unique_everseen(r)) (void)v;
}
#endif
