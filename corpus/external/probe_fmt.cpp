// ConceptFuzz++ external probe: {fmt} 11.1.4 (123913715afeb8a437e6388b4473fcc4753e1c9a)
//
// Targets: fmt::join and the range formatter fmt::format("{}", range), fed with
// "conforming but inconvenient" C++20 ranges from cf::archetypes.
//
// Build (AppleClang):
//   c++ -std=c++20 \
//     -I <repo>/include \
//     -I <repo>/build/external/deps/fmt/include \
//     corpus/external/probe_fmt.cpp -o probe_fmt && ./probe_fmt
//
// Probes that do not compile are kept behind -DPROBE_<NAME> so each failure is
// reproducible in isolation; the observed first error line is documented above
// each block.

#define FMT_HEADER_ONLY
#include <fmt/ranges.h>

#include <conceptfuzz/archetypes/ranges.hpp>
#include <conceptfuzz/archetypes/values.hpp>

#include <array>
#include <cstdio>
#include <string>

namespace arch = cf::archetypes;

// move_only_value is not formattable out of the box; give it a formatter so the
// probe isolates how fmt handles ranges of move-only ELEMENTS, not formattability.
template <>
struct fmt::formatter<arch::move_only_value> : fmt::formatter<int> {
    auto format(const arch::move_only_value &v, fmt::format_context &ctx) const {
        return fmt::formatter<int>::format(v.value(), ctx);
    }
};

namespace {
void report(const char *name, const std::string &got, const std::string &want) {
    if (got == want) {
        std::printf("PROBE %s: ok (\"%s\")\n", name, got.c_str());
    } else {
        std::printf("PROBE %s: FAILED: got \"%s\", expected \"%s\"\n", name, got.c_str(),
                    want.c_str());
    }
}
}  // namespace

int main() {
    // 1. Range formatter over a single-pass input range: OK. fmt calls begin()
    //    exactly once while formatting, so the one allowed pass is enough.
    {
        arch::single_pass_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
        report("format_range_single_pass", fmt::format("{}", r), "[1, 2, 3, 4]");
    }

    // 2. fmt::join over a single-pass input range: OK for the same reason.
    {
        arch::single_pass_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
        report("join_single_pass", fmt::format("{}", fmt::join(r, ", ")), "1, 2, 3, 4");
    }

    // 3. Range formatter over a non-common range (sentinel type != iterator type): OK.
    {
        arch::non_common_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
        report("format_range_non_common", fmt::format("{}", r), "[1, 2, 3, 4]");
    }

    // 4. fmt::join over a non-common range: OK. join_view is sentinel-aware.
    {
        arch::non_common_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
        report("join_non_common", fmt::format("{}", fmt::join(r, ", ")), "1, 2, 3, 4");
    }

    // 5. fmt::join over a proxy-reference range (operator* yields proxy_ref<int>,
    //    not int&): OK. The join formatter selects the element formatter from the
    //    iterator's VALUE type (int), so the proxy reference is looked through.
    {
        arch::proxy_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
        report("join_proxy_reference", fmt::format("{}", fmt::join(r, ", ")), "1, 2, 3, 4");
    }

    // 6. Range formatter over a range of move-only elements: OK. Elements are
    //    formatted through references; no copies of move_only_value are required.
    {
        using mo_range = arch::common_input_range<arch::move_only_value, 3>;
        mo_range r(std::array<arch::move_only_value, 3>{1, 2, 3});
        report("format_range_move_only_value", fmt::format("{}", r), "[1, 2, 3]");
    }

    // 7. fmt::join over a range of move-only elements: OK, same reason.
    {
        using mo_range = arch::common_input_range<arch::move_only_value, 3>;
        mo_range r(std::array<arch::move_only_value, 3>{1, 2, 3});
        report("join_move_only_value", fmt::format("{}", fmt::join(r, ", ")), "1, 2, 3");
    }

// 8. Range formatter over a proxy-reference range: DOES NOT COMPILE, while the
//    same range works through fmt::join (probe 5). The range formatter keys the
//    element formatter off the range's REFERENCE type (proxy_ref<int>), which has
//    no formatter, so fmt rejects the whole range at the argument-capture boundary
//    with its deliberate diagnostic type (a clean, intentional rejection rather
//    than an error deep in the formatting internals):
//
//    Observed first error (AppleClang, fmt 11.1.4):
//      fmt/base.h:2235:45: error: implicit instantiation of undefined template
//      'fmt::detail::type_is_unformattable_for<cf::archetypes::proxy_input_range<>, char>'
//
//    Reproduce: add -DPROBE_PROXY_RANGE_FORMAT to the build command above.
#if defined(PROBE_PROXY_RANGE_FORMAT)
    {
        arch::proxy_input_range<int, 4> r(std::array<int, 4>{1, 2, 3, 4});
        report("format_range_proxy_reference", fmt::format("{}", r), "[1, 2, 3, 4]");
    }
#endif

    return 0;
}
