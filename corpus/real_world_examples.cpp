#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <memory>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace {
void add_expected(cf::report_bundle &bundle, cf::report out, std::size_t min_failures) {
    assert(!out.ok());
    assert(out.failed() >= min_failures);
    bundle.add(std::move(out));
}

std::string csv_escape(std::string_view text) {
    std::string out;
    bool quote = false;
    for (char ch : text) {
        if (ch == '"') {
            out += "\"\"";
            quote = true;
        } else {
            out += ch;
            quote = quote || ch == ',' || ch == '\n' || ch == '\r';
        }
    }
    if (!quote) {
        return out;
    }
    return "\"" + out + "\"";
}

void write_csv(const cf::report_bundle &bundle, std::ostream &out) {
    out << "case,suite,total,passed,failed,ok\n";
    for (const auto &item : bundle.reports()) {
        out << csv_escape(item.case_name) << ',';
        out << csv_escape(item.suite) << ',';
        out << item.total << ',';
        out << item.passed << ',';
        out << item.failed() << ',';
        out << (item.ok() ? "true" : "false") << '\n';
    }
}

void write_json(const cf::report_bundle &bundle, std::ostream &out) {
    const auto s = bundle.stats();
    out << "{\n";
    out << "  \"cases\": " << s.cases << ",\n";
    out << "  \"total\": " << s.total << ",\n";
    out << "  \"passed\": " << s.passed << ",\n";
    out << "  \"failed\": " << s.failed << ",\n";
    out << "  \"ok\": " << (s.ok() ? "true" : "false") << ",\n";
    out << "  \"reports\": [\n";
    for (std::size_t i = 0; i < bundle.reports().size(); ++i) {
        out << "    " << cf::to_json(bundle.reports()[i]);
        if (i + 1 != bundle.reports().size()) {
            out << ',';
        }
        out << '\n';
    }
    out << "  ]\n";
    out << "}\n";
}
}

int main(int argc, char **argv) {
    cf::report_bundle bundle;

    add_expected(
        bundle,
        cf::properties::forward_range<cf::ranges::input_suite>(
            "etl stream replay requires multi-pass input"),
        1);

    add_expected(
        bundle,
        cf::properties::common_range<cf::ranges::input_suite>(
            "parser token boundary assumes common range"),
        1);

    add_expected(
        bundle,
        cf::properties::sized_range<cf::ranges::input_suite>(
            "telemetry batch preallocation assumes sized input"),
        1);

    add_expected(
        bundle,
        cf::properties::contiguous_range<cf::container::sequence_suite>(
            "serialization buffer assumes contiguous sequence storage"),
        1);

    add_expected(
        bundle,
        cf::properties::has_data<cf::container::sequence_suite>(
            "compression dictionary assumes data member"),
        1);

    add_expected(
        bundle,
        cf::properties::copy_constructible<cf::regular::value_suite>(
            "entity cache copies values into slots"),
        1);

    add_expected(
        bundle,
        cf::properties::default_initializable<cf::regular::value_suite>(
            "object pool default constructs values"),
        1);

    add_expected(
        bundle,
        cf::properties::nothrow_move_constructible<cf::regular::value_suite>(
            "vector growth policy assumes nothrow moves"),
        1);

    add_expected(
        bundle,
        cf::properties::nothrow_copy_constructible<cf::exception::value_suite>(
            "snapshot copy assumes nothrow copies"),
        1);

    add_expected(
        bundle,
        cf::properties::has_c_str<cf::strings::string_suite>(
            "c api bridge assumes c_str on string-like inputs"),
        1);

    add_expected(
        bundle,
        cf::properties::copy_constructible<cf::strings::string_suite>(
            "request router copies string-like keys"),
        1);

    add_expected(
        bundle,
        cf::check<cf::strings::string_suite>(
            "log enrichment assumes append succeeds",
            []<class tag>(tag) {
                using text = typename tag::type;
                text value{std::string_view{"event"}};
                value.append(":ok");
            }),
        1);

    add_expected(
        bundle,
        cf::properties::implicitly_convertible_to_int<cf::numeric::arithmetic_suite>(
            "scoring model assumes numeric implicit int conversion"),
        1);

    add_expected(
        bundle,
        cf::properties::copy_constructible<cf::numeric::arithmetic_suite>(
            "metric cache copies numeric wrappers"),
        1);

    add_expected(
        bundle,
        cf::check<cf::numeric::arithmetic_suite>(
            "ratio calculation assumes nonzero division succeeds",
            []<class tag>(tag) {
                using number = typename tag::type;
                number a{8};
                number b{2};
                (void)(a / b);
            }),
        1);

    add_expected(
        bundle,
        cf::properties::copy_constructible<cf::callable::invocable_suite>(
            "task queue copies submitted callables"),
        1);

    add_expected(
        bundle,
        cf::check<cf::callable::invocable_suite>(
            "callback registry invokes callbacks through const storage",
            []<class tag>(tag) {
                using fn = typename tag::type;
                cf::expect(std::invocable<const fn &, int>, "callable is not const-invocable");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::callable::invocable_suite>(
            "deferred execution invokes callable as rvalue",
            []<class tag>(tag) {
                using fn = typename tag::type;
                cf::expect(std::invocable<fn &&, int>, "callable is not rvalue-invocable");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::callable::invocable_suite>(
            "signal dispatch assumes callbacks are noexcept",
            []<class tag>(tag) {
                using fn = typename tag::type;
                cf::expect(std::is_nothrow_invocable_v<fn &, int>, "invocation can throw");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::allocator::allocator_suite>(
            "arena container assumes allocators are always equal",
            []<class tag>(tag) {
                using alloc = typename tag::type;
                cf::expect(
                    std::allocator_traits<alloc>::is_always_equal::value,
                    "allocator has meaningful state");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::allocator::allocator_suite>(
            "storage reserve assumes allocation succeeds",
            []<class tag>(tag) {
                using alloc = typename tag::type;
                alloc a{};
                auto p = std::allocator_traits<alloc>::allocate(a, 1);
                std::allocator_traits<alloc>::deallocate(a, p, 1);
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::concurrency::lockable_suite>(
            "opportunistic cache lock assumes try_lock succeeds",
            []<class tag>(tag) {
                using mutex = typename tag::type;
                mutex m;
                cf::expect(m.try_lock(), "try_lock reported contention");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::concurrency::lockable_suite>(
            "critical section guard assumes lock does not throw",
            []<class tag>(tag) {
                using mutex = typename tag::type;
                mutex m;
                m.lock();
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::iterator::random_access_suite>(
            "iterator facade assumes random access means contiguous",
            []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(std::contiguous_iterator<it>, "iterator is not contiguous");
            }),
        1);

    add_expected(
        bundle,
        cf::properties::common_range<cf::ranges::sized_suite>(
            "csv chunk reader assumes sized ranges are common"),
        1);

    add_expected(
        bundle,
        cf::check<cf::ranges::lifetime_suite>(
            "temporary transform result assumes borrowed range",
            []<class tag>(tag) {
                using range = typename tag::type;
                cf::expect(std::ranges::borrowed_range<range>, "temporary range can dangle");
            }),
        1);

    add_expected(
        bundle,
        cf::properties::sized_range<cf::ranges::lifetime_suite>(
            "borrowed api assumes lifetime-safe range has cheap size"),
        1);

    add_expected(
        bundle,
        cf::properties::copy_constructible<cf::ranges::input_suite>(
            "retry pipeline copies input range handles"),
        1);

    add_expected(
        bundle,
        cf::check<cf::ranges::input_suite>(
            "record decoder stores references from range dereference",
            []<class tag>(tag) {
                using range = typename tag::type;
                cf::expect(
                    std::is_lvalue_reference_v<std::ranges::range_reference_t<range>>,
                    "range reference is not an lvalue reference");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::iterator::input_suite>(
            "token iterator facade stores dereference references",
            []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(
                    std::is_lvalue_reference_v<std::iter_reference_t<it>>,
                    "iterator reference is not an lvalue reference");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::iterator::forward_suite>(
            "multi-pass iterator cache assumes real references",
            []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(
                    std::is_lvalue_reference_v<std::iter_reference_t<it>>,
                    "forward iterator reference is a proxy");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::iterator::output_suite>(
            "sink adapter reads from output iterator for logging",
            []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(std::input_iterator<it>, "output iterator is not readable");
            }),
        1);

    add_expected(
        bundle,
        cf::properties::implicitly_convertible_to_int<cf::regular::value_suite>(
            "legacy serializer assumes values convert to int"),
        1);

    add_expected(
        bundle,
        cf::check<cf::exception::value_suite>(
            "undo journal assumes copy assignment is noexcept",
            []<class tag>(tag) {
                using value = typename tag::type;
                cf::expect(
                    std::is_nothrow_copy_assignable_v<value>,
                    "copy assignment can throw");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::exception::value_suite>(
            "dedupe index assumes equality comparison is noexcept",
            []<class tag>(tag) {
                using value = typename tag::type;
                cf::expect(
                    cf::archetypes::is_nothrow_equality_comparable_v<value>,
                    "equality can throw");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::exception::value_suite>(
            "ordered cache assumes less-than comparison is noexcept",
            []<class tag>(tag) {
                using value = typename tag::type;
                cf::expect(
                    cf::archetypes::is_nothrow_less_comparable_v<value>,
                    "ordering can throw");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::strings::string_suite>(
            "path builder assumes push_back succeeds",
            []<class tag>(tag) {
                using text = typename tag::type;
                text value{std::string_view{"root"}};
                value.push_back('/');
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::numeric::arithmetic_suite>(
            "hot metric path assumes division is noexcept",
            []<class tag>(tag) {
                using number = typename tag::type;
                constexpr bool ok = noexcept(std::declval<number &>() / std::declval<number &>());
                cf::expect(ok, "division is not noexcept");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::callable::invocable_suite>(
            "callback registry assumes callbacks are regular objects",
            []<class tag>(tag) {
                using fn = typename tag::type;
                cf::expect(std::regular<fn>, "callable is not regular");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::allocator::allocator_suite>(
            "container move assumes allocator state propagates",
            []<class tag>(tag) {
                using alloc = typename tag::type;
                cf::expect(
                    std::allocator_traits<alloc>::propagate_on_container_move_assignment::value,
                    "allocator does not propagate on move assignment");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::concurrency::lockable_suite>(
            "scope guard assumes unlock is noexcept",
            []<class tag>(tag) {
                using mutex = typename tag::type;
                constexpr bool ok = noexcept(std::declval<mutex &>().unlock());
                cf::expect(ok, "unlock is not noexcept");
            }),
        1);

    add_expected(
        bundle,
        cf::properties::copy_constructible<cf::concurrency::lockable_suite>(
            "lock registry copies lockable objects"),
        1);

    add_expected(
        bundle,
        cf::check<cf::compiletime::value_suite>(
            "static lookup table assumes literal values",
            []<class tag>(tag) {
                using value = typename tag::type;
                cf::expect(
                    cf::archetypes::is_literal_model_v<value>,
                    "value is regular but not literal");
            }),
        1);

    add_expected(
        bundle,
        cf::check<cf::container::sequence_suite>(
            "batch builder assumes push_back succeeds",
            []<class tag>(tag) {
                using container = typename tag::type;
                container xs;
                xs.push_back(1);
            }),
        1);

    add_expected(
        bundle,
        cf::properties::copy_constructible<cf::container::sequence_suite>(
            "container snapshot copies sequence state"),
        1);

    add_expected(
        bundle,
        cf::check<cf::ranges::input_suite>(
            "async iterator escape assumes borrowed input range",
            []<class tag>(tag) {
                using range = typename tag::type;
                cf::expect(std::ranges::borrowed_range<range>, "input range is not borrowed");
            }),
        1);

    add_expected(
        bundle,
        cf::properties::common_range<cf::ranges::forward_suite>(
            "forward cursor adapter assumes common range"),
        1);

    add_expected(
        bundle,
        cf::properties::nothrow_copy_constructible<cf::numeric::arithmetic_suite>(
            "metric snapshot assumes numeric copy is noexcept"),
        1);

    add_expected(
        bundle,
        cf::check<cf::strings::string_suite>(
            "logging adapter assumes string data is null-terminated",
            []<class tag>(tag) {
                using text = typename tag::type;
                cf::expect(cf::archetypes::has_c_str_v<text>, "string-like data is not c_str data");
            }),
        1);

    add_expected(
        bundle,
        cf::properties::forward_range<cf::ranges::all_suite>(
            "generic pipeline assumes every configured range is forward"),
        1);

    for (std::string_view name : {
             "message framing assumes token ranges are common",
             "windowed aggregation assumes replayable input cursors",
             "pagination helper assumes begin and end share a type",
             "audit stream diff assumes common input traversal",
             "schema scanner assumes sentinel is an iterator",
         }) {
        add_expected(bundle, cf::properties::common_range<cf::ranges::input_suite>(name), 1);
    }

    for (std::string_view name : {
             "undo stack copies command payload values",
             "state machine stores copyable transition values",
             "entity diff copies before mutation",
             "cache warming copies loaded records",
             "batch retry stores value snapshots",
         }) {
        add_expected(bundle, cf::properties::copy_constructible<cf::regular::value_suite>(name), 1);
    }

    for (std::string_view name : {
             "ffi bridge assumes string keys expose c_str",
             "database binder assumes text is null-terminated",
             "metrics label exporter assumes c_str",
             "legacy logger passes string-like data to printf",
             "plugin boundary assumes c-compatible strings",
         }) {
        add_expected(bundle, cf::properties::has_c_str<cf::strings::string_suite>(name), 1);
    }

    for (std::string_view name : {
             "ranking model narrows score wrappers to int",
             "histogram bucket assumes implicit numeric conversion",
             "feature flag rollout casts numeric wrapper implicitly",
             "quota calculator stores numeric model in int field",
             "priority scorer assumes scalar-like conversion",
         }) {
        add_expected(
            bundle,
            cf::properties::implicitly_convertible_to_int<cf::numeric::arithmetic_suite>(name),
            1);
    }

    for (std::string_view name : {
             "async task queue copies closures into worker slots",
             "retry policy copies callback for later execution",
             "event dispatcher stores callable by copy",
             "subscription registry duplicates handlers",
             "middleware chain copies function objects",
         }) {
        add_expected(bundle, cf::properties::copy_constructible<cf::callable::invocable_suite>(name), 1);
    }

    for (std::string_view name : {
             "arena reserve assumes allocation succeeds",
             "message buffer growth assumes allocator success",
             "temporary vector expansion assumes allocation success",
             "index rebuild assumes allocation cannot fail",
             "scratch storage reservation assumes allocator is infallible",
         }) {
        add_expected(
            bundle,
            cf::check<cf::allocator::allocator_suite>(name, []<class tag>(tag) {
                using alloc = typename tag::type;
                alloc a{};
                auto p = std::allocator_traits<alloc>::allocate(a, 1);
                std::allocator_traits<alloc>::deallocate(a, p, 1);
            }),
            1);
    }

    for (std::string_view name : {
             "memoization cache assumes opportunistic lock acquisition",
             "metrics flush assumes try_lock wins",
             "background sweeper assumes try_lock succeeds",
             "nonblocking update path assumes lock is acquired",
             "lazy initializer assumes try_lock cannot report contention",
         }) {
        add_expected(
            bundle,
            cf::check<cf::concurrency::lockable_suite>(name, []<class tag>(tag) {
                using mutex = typename tag::type;
                mutex m;
                cf::expect(m.try_lock(), "try_lock reported contention");
            }),
            1);
    }

    for (std::string_view name : {
             "wire encoder assumes sequence storage is contiguous",
             "checksum routine assumes raw container bytes",
             "gpu upload path assumes contiguous sequence data",
             "compression prepass assumes vector-like storage",
             "binary writer assumes container has contiguous layout",
         }) {
        add_expected(bundle, cf::properties::contiguous_range<cf::container::sequence_suite>(name), 1);
    }

    for (std::string_view name : {
             "compile-time registry assumes literal keys",
             "constexpr lookup assumes runtime values are literal",
             "static dispatch table assumes literal model values",
             "type-erased constants assume literal storage",
             "configuration defaults assume constexpr-capable values",
         }) {
        add_expected(
            bundle,
            cf::check<cf::compiletime::value_suite>(name, []<class tag>(tag) {
                using value = typename tag::type;
                cf::expect(
                    cf::archetypes::is_literal_model_v<value>,
                    "value is regular but not literal");
            }),
            1);
    }

    for (std::string_view name : {
             "output sink audit path reads assigned iterator",
             "stream writer verifies output iterator by reading",
             "serializer counts bytes by reading output iterator",
             "debug wrapper assumes output iterator is input iterator",
             "tee adapter assumes sink iterator is readable",
         }) {
        add_expected(
            bundle,
            cf::check<cf::iterator::output_suite>(name, []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(std::input_iterator<it>, "output iterator is not readable");
            }),
            1);
    }

    for (std::string_view name : {
             "csv reader assumes cheap input range size",
             "log compactor assumes stream length is available",
             "batch importer assumes input cursor exposes size",
             "rate limiter assumes event stream is sized",
             "page cache assumes incoming ids have size",
         }) {
        add_expected(bundle, cf::properties::sized_range<cf::ranges::input_suite>(name), 1);
    }

    for (std::string_view name : {
             "lazy transform escape assumes borrowed lifetime",
             "view cache stores temporary range iterator",
             "async scan stores cursor after source destruction",
             "deferred parser assumes view is borrowed",
             "filter pipeline returns iterator from temporary",
         }) {
        add_expected(
            bundle,
            cf::check<cf::ranges::lifetime_suite>(name, []<class tag>(tag) {
                using range = typename tag::type;
                cf::expect(std::ranges::borrowed_range<range>, "temporary range can dangle");
            }),
            1);
    }

    for (std::string_view name : {
             "packet writer assumes sequence exposes data",
             "hash adapter assumes container has raw data",
             "binary bridge assumes data member exists",
             "storage encoder assumes contiguous data handle",
             "ffi marshaller assumes sequence exposes pointer data",
         }) {
        add_expected(bundle, cf::properties::has_data<cf::container::sequence_suite>(name), 1);
    }

    for (std::string_view name : {
             "slot map default constructs values",
             "parser stack creates empty semantic values",
             "object recycler assumes default value state",
             "fixed array initializes objects by default",
             "deserializer reserves default output slots",
         }) {
        add_expected(bundle, cf::properties::default_initializable<cf::regular::value_suite>(name), 1);
    }

    for (std::string_view name : {
             "membership cache assumes equality is noexcept",
             "set reconciliation assumes comparison cannot throw",
             "dedupe pass assumes equality is cheap and safe",
             "identity map assumes key equality is noexcept",
             "change detector assumes equality is exception-free",
         }) {
        add_expected(
            bundle,
            cf::check<cf::exception::value_suite>(name, []<class tag>(tag) {
                using value = typename tag::type;
                cf::expect(
                    cf::archetypes::is_nothrow_equality_comparable_v<value>,
                    "equality can throw");
            }),
            1);
    }

    for (std::string_view name : {
             "url builder assumes append succeeds",
             "query formatter assumes string append is infallible",
             "template renderer assumes text append cannot fail",
             "diagnostic collector appends labels freely",
             "audit trail assumes append succeeds",
         }) {
        add_expected(
            bundle,
            cf::check<cf::strings::string_suite>(name, []<class tag>(tag) {
                using text = typename tag::type;
                text value{std::string_view{"seed"}};
                value.append(":next");
            }),
            1);
    }

    for (std::string_view name : {
             "percent calculator assumes division succeeds",
             "load balancer assumes ratio division is safe",
             "score normalizer assumes denominator cannot fail",
             "moving average assumes numeric division succeeds",
             "cost model assumes wrapped division works",
         }) {
        add_expected(
            bundle,
            cf::check<cf::numeric::arithmetic_suite>(name, []<class tag>(tag) {
                using number = typename tag::type;
                number a{10};
                number b{2};
                (void)(a / b);
            }),
            1);
    }

    for (std::string_view name : {
             "observer list invokes callbacks from const storage",
             "read-only dispatcher calls stored handlers",
             "subscription snapshot invokes const callable",
             "event replay stores callbacks behind const view",
             "metrics hook invokes const function object",
         }) {
        add_expected(
            bundle,
            cf::check<cf::callable::invocable_suite>(name, []<class tag>(tag) {
                using fn = typename tag::type;
                cf::expect(std::invocable<const fn &, int>, "callable is not const-invocable");
            }),
            1);
    }

    for (std::string_view name : {
             "small vector assumes allocator equality",
             "arena swap assumes allocators compare always equal",
             "pool transfer assumes allocator state is irrelevant",
             "node migration assumes allocator equality",
             "cache container assumes stateless allocator",
         }) {
        add_expected(
            bundle,
            cf::check<cf::allocator::allocator_suite>(name, []<class tag>(tag) {
                using alloc = typename tag::type;
                cf::expect(
                    std::allocator_traits<alloc>::is_always_equal::value,
                    "allocator has meaningful state");
            }),
            1);
    }

    for (std::string_view name : {
             "guard constructor assumes lock cannot throw",
             "critical path assumes mutex acquisition is infallible",
             "scheduler assumes lock operation succeeds",
             "flush coordinator assumes lock cannot throw",
             "singleton init assumes mutex lock succeeds",
         }) {
        add_expected(
            bundle,
            cf::check<cf::concurrency::lockable_suite>(name, []<class tag>(tag) {
                using mutex = typename tag::type;
                mutex m;
                m.lock();
            }),
            1);
    }

    for (std::string_view name : {
             "replayable log reader assumes forward input",
             "window join assumes input range can be traversed twice",
             "peek parser assumes cursor can restart",
             "validation pass assumes source is multi-pass",
             "sampling routine assumes input is forward range",
         }) {
        add_expected(bundle, cf::properties::forward_range<cf::ranges::input_suite>(name), 1);
    }

    for (std::string_view name : {
             "forward scan assumes sentinel is iterator",
             "lookahead adapter assumes common forward range",
             "checkpointed traversal assumes matching end type",
             "range zipper assumes common forward endpoints",
             "subrange bridge assumes common forward range",
         }) {
        add_expected(bundle, cf::properties::common_range<cf::ranges::forward_suite>(name), 1);
    }

    for (std::string_view name : {
             "input retry stores copied range object",
             "cursor checkpoint copies input range",
             "stream fanout copies input handle",
             "parser checkpoint copies source range",
             "diagnostic replay copies input cursor owner",
         }) {
        add_expected(bundle, cf::properties::copy_constructible<cf::ranges::input_suite>(name), 1);
    }

    for (std::string_view name : {
             "token buffer stores references from input iterator",
             "lexer assumes dereference gives stable reference",
             "stream parser takes address of input item",
             "trace collector stores iterator reference",
             "reader facade assumes input reference is lvalue",
         }) {
        add_expected(
            bundle,
            cf::check<cf::iterator::input_suite>(name, []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(
                    std::is_lvalue_reference_v<std::iter_reference_t<it>>,
                    "iterator reference is not an lvalue reference");
            }),
            1);
    }

    for (std::string_view name : {
             "forward cache assumes dereference is real reference",
             "node traversal stores forward iterator references",
             "graph walk assumes mutable forward references",
             "stable iterator adapter assumes reference identity",
             "range annotate assumes forward reference is lvalue",
         }) {
        add_expected(
            bundle,
            cf::check<cf::iterator::forward_suite>(name, []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(
                    std::is_lvalue_reference_v<std::iter_reference_t<it>>,
                    "forward iterator reference is a proxy");
            }),
            1);
    }

    for (std::string_view name : {
             "growth planner assumes value moves are noexcept",
             "ring buffer relocation assumes no throwing move",
             "cache compaction assumes move cannot throw",
             "vector-like storage assumes strong move guarantee",
             "message queue assumes relocation is noexcept",
         }) {
        add_expected(bundle, cf::properties::nothrow_move_constructible<cf::regular::value_suite>(name), 1);
    }

    for (std::string_view name : {
             "checkpoint snapshot copies sequence container",
             "undo buffer copies container payload",
             "replication log copies sequence data",
             "query planner duplicates container state",
             "batch scheduler copies queued sequence",
         }) {
        add_expected(bundle, cf::properties::copy_constructible<cf::container::sequence_suite>(name), 1);
    }

    for (std::string_view name : {
             "route table copies string keys",
             "template cache copies text fragments",
             "label registry duplicates string-like values",
             "request context copies path segments",
             "message catalog copies localized strings",
         }) {
        add_expected(bundle, cf::properties::copy_constructible<cf::strings::string_suite>(name), 1);
    }

    for (std::string_view name : {
             "telemetry snapshot assumes numeric copy is noexcept",
             "ranking cache assumes score copy cannot throw",
             "stats rollup assumes numeric wrapper copy is safe",
             "budget clone assumes numeric copy is noexcept",
             "model checkpoint assumes numeric copy cannot throw",
         }) {
        add_expected(bundle, cf::properties::nothrow_copy_constructible<cf::numeric::arithmetic_suite>(name), 1);
    }

    for (std::string_view name : {
             "interrupt handler assumes callback is noexcept",
             "cleanup hook assumes invocation cannot throw",
             "metrics fast path assumes handler is noexcept",
             "scheduler tick assumes callback cannot throw",
             "scope exit runner assumes callable is noexcept",
         }) {
        add_expected(
            bundle,
            cf::check<cf::callable::invocable_suite>(name, []<class tag>(tag) {
                using fn = typename tag::type;
                cf::expect(std::is_nothrow_invocable_v<fn &, int>, "invocation can throw");
            }),
            1);
    }

    for (std::string_view name : {
             "multipart parser assumes chunks have common endpoints",
             "incremental loader assumes input end is iterator",
             "row scanner assumes stream sentinel matches cursor",
             "protocol reader assumes common input range",
             "diff engine assumes same-type stream endpoints",
         }) {
        add_expected(bundle, cf::properties::common_range<cf::ranges::input_suite>(name), 1);
    }

    for (std::string_view name : {
             "temporary slice assumes lifetime view is sized",
             "borrowed cursor wrapper assumes cheap size",
             "view handoff assumes lifetime-safe size query",
             "range facade assumes borrowed view has size",
             "lazy window assumes lifetime range is sized",
         }) {
        add_expected(bundle, cf::properties::sized_range<cf::ranges::lifetime_suite>(name), 1);
    }

    for (std::string_view name : {
             "row collector assumes push_back succeeds",
             "buffer builder assumes insertion cannot fail",
             "packet accumulator assumes append-style insert works",
             "worklist builder assumes sequence push succeeds",
             "token collector assumes push_back is infallible",
         }) {
        add_expected(
            bundle,
            cf::check<cf::container::sequence_suite>(name, []<class tag>(tag) {
                using container = typename tag::type;
                container xs;
                xs.push_back(1);
            }),
            1);
    }

    for (std::string_view name : {
             "priority cache assumes ordering is noexcept",
             "range boundary sort assumes less-than cannot throw",
             "leaderboard assumes comparison is safe",
             "merge routine assumes ordering has no exceptions",
             "scheduler heap assumes less-than is noexcept",
         }) {
        add_expected(
            bundle,
            cf::check<cf::exception::value_suite>(name, []<class tag>(tag) {
                using value = typename tag::type;
                cf::expect(
                    cf::archetypes::is_nothrow_less_comparable_v<value>,
                    "ordering can throw");
            }),
            1);
    }

    for (std::string_view name : {
             "path normalizer assumes push_back succeeds",
             "csv writer assumes character append cannot fail",
             "header builder assumes delimiter push succeeds",
             "message formatter assumes char append is safe",
             "trace key builder assumes push_back cannot throw",
         }) {
        add_expected(
            bundle,
            cf::check<cf::strings::string_suite>(name, []<class tag>(tag) {
                using text = typename tag::type;
                text value{std::string_view{"root"}};
                value.push_back('/');
            }),
            1);
    }

    for (std::string_view name : {
             "analytics exporter narrows numeric wrapper",
             "id scoring casts wrapped score to int",
             "legacy bucketizer assumes implicit int",
             "throttle config narrows numeric type",
             "histogram writer assumes scalar int conversion",
         }) {
        add_expected(
            bundle,
            cf::properties::implicitly_convertible_to_int<cf::numeric::arithmetic_suite>(name),
            1);
    }

    for (std::string_view name : {
             "deferred task invokes callback after move",
             "continuation runner assumes rvalue invocation",
             "pipeline stage invokes moved handler",
             "one-shot event assumes rvalue callable works",
             "future callback runner invokes consumed callable",
         }) {
        add_expected(
            bundle,
            cf::check<cf::callable::invocable_suite>(name, []<class tag>(tag) {
                using fn = typename tag::type;
                cf::expect(std::invocable<fn &&, int>, "callable is not rvalue-invocable");
            }),
            1);
    }

    for (std::string_view name : {
             "container move assumes allocator propagation",
             "arena handoff assumes move assignment propagates allocator",
             "buffer transfer assumes allocator follows storage",
             "node table move assumes allocator propagation",
             "scratch vector move assumes allocator state moves",
         }) {
        add_expected(
            bundle,
            cf::check<cf::allocator::allocator_suite>(name, []<class tag>(tag) {
                using alloc = typename tag::type;
                cf::expect(
                    std::allocator_traits<alloc>::propagate_on_container_move_assignment::value,
                    "allocator does not propagate on move assignment");
            }),
            1);
    }

    for (std::string_view name : {
             "cleanup guard assumes unlock is noexcept",
             "scope release assumes unlock cannot fail",
             "lock wrapper destructor assumes unlock is safe",
             "transaction finalizer assumes unlock is noexcept",
             "shutdown guard assumes unlock cannot throw",
         }) {
        add_expected(
            bundle,
            cf::check<cf::concurrency::lockable_suite>(name, []<class tag>(tag) {
                using mutex = typename tag::type;
                constexpr bool ok = noexcept(std::declval<mutex &>().unlock());
                cf::expect(ok, "unlock is not noexcept");
            }),
            1);
    }

    for (std::string_view name : {
             "constexpr parser table assumes literal model",
             "static routing table assumes literal storage",
             "compile-time defaults assume literal values",
             "embedded registry assumes constexpr values",
             "type switch assumes literal payload",
         }) {
        add_expected(
            bundle,
            cf::check<cf::compiletime::value_suite>(name, []<class tag>(tag) {
                using value = typename tag::type;
                cf::expect(
                    cf::archetypes::is_literal_model_v<value>,
                    "value is regular but not literal");
            }),
            1);
    }

    for (std::string_view name : {
             "generic adapter assumes all ranges are forward",
             "view pipeline assumes configured ranges are replayable",
             "dataflow graph assumes every range is forward",
             "multi-stage scan assumes forward traversal",
             "report generator assumes all ranges are multi-pass",
         }) {
        add_expected(bundle, cf::properties::forward_range<cf::ranges::all_suite>(name), 1);
    }

    for (std::string_view name : {
             "decoder stores lvalue reference from input range",
             "filter callback takes address of range item",
             "record view assumes dereference is stable reference",
             "schema mapper assumes input range reference identity",
             "stream annotator stores range element references",
         }) {
        add_expected(
            bundle,
            cf::check<cf::ranges::input_suite>(name, []<class tag>(tag) {
                using range = typename tag::type;
                cf::expect(
                    std::is_lvalue_reference_v<std::ranges::range_reference_t<range>>,
                    "range reference is not an lvalue reference");
            }),
            1);
    }

    for (std::string_view name : {
             "span adapter assumes random access is contiguous",
             "memory mapper assumes random iterator is pointer-like",
             "slice view assumes random access has contiguous storage",
             "binary search helper assumes contiguous iterator",
             "index facade assumes random access iterator is contiguous",
         }) {
        add_expected(
            bundle,
            cf::check<cf::iterator::random_access_suite>(name, []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(std::contiguous_iterator<it>, "iterator is not contiguous");
            }),
            1);
    }

    for (std::string_view name : {
             "logging sink reads output iterator",
             "progress wrapper inspects sink iterator",
             "byte counter reads assigned output iterator",
             "debug tee assumes output iterator is readable",
             "audit writer verifies sink by reading",
         }) {
        add_expected(
            bundle,
            cf::check<cf::iterator::output_suite>(name, []<class tag>(tag) {
                using it = typename tag::type;
                cf::expect(std::input_iterator<it>, "output iterator is not readable");
            }),
            1);
    }

    for (std::string_view name : {
             "serializer stores value as int",
             "legacy protocol narrows value object",
             "metrics tag assumes implicit value conversion",
             "hash seed adapter casts value to int",
             "old api bridge assumes value converts to int",
         }) {
        add_expected(bundle, cf::properties::implicitly_convertible_to_int<cf::regular::value_suite>(name), 1);
    }

    for (std::string_view name : {
             "undo copy assumes assignment is noexcept",
             "journal replay assumes copy assignment cannot throw",
             "state snapshot assumes assignment is exception-free",
             "rollback buffer assumes copy assignment is safe",
             "checkpoint restore assumes assignment is noexcept",
         }) {
        add_expected(
            bundle,
            cf::check<cf::exception::value_suite>(name, []<class tag>(tag) {
                using value = typename tag::type;
                cf::expect(
                    std::is_nothrow_copy_assignable_v<value>,
                    "copy assignment can throw");
            }),
            1);
    }

    for (std::string_view name : {
             "native plugin assumes c_str",
             "syslog bridge assumes null-terminated string",
             "database driver assumes string has c_str",
             "filesystem adapter assumes c string path",
             "ffi callback assumes text exposes c_str",
         }) {
        add_expected(bundle, cf::properties::has_c_str<cf::strings::string_suite>(name), 1);
    }

    for (std::string_view name : {
             "hot loop assumes division is noexcept",
             "pricing path assumes numeric division cannot throw",
             "risk model assumes division is exception-free",
             "rate calculator assumes noexcept division",
             "statistic normalizer assumes safe division expression",
         }) {
        add_expected(
            bundle,
            cf::check<cf::numeric::arithmetic_suite>(name, []<class tag>(tag) {
                using number = typename tag::type;
                constexpr bool ok = noexcept(std::declval<number &>() / std::declval<number &>());
                cf::expect(ok, "division is not noexcept");
            }),
            1);
    }

    for (std::string_view name : {
             "plugin callback registry assumes regular handler",
             "scheduler queue assumes callable is regular",
             "middleware registry assumes regular function object",
             "retry planner assumes handler is regular",
             "event table assumes callback is regular object",
         }) {
        add_expected(
            bundle,
            cf::check<cf::callable::invocable_suite>(name, []<class tag>(tag) {
                using fn = typename tag::type;
                cf::expect(std::regular<fn>, "callable is not regular");
            }),
            1);
    }

    for (std::string_view name : {
             "lock table stores mutex by value",
             "striped lock vector copies lock objects",
             "registry snapshot copies lockables",
             "guard pool duplicates mutex entries",
             "lock map assumes copyable lock object",
         }) {
        add_expected(bundle, cf::properties::copy_constructible<cf::concurrency::lockable_suite>(name), 1);
    }

    assert(bundle.cases() == 300);
    assert(bundle.failed() >= 300);

    const std::string_view fmt = argc > 1 ? std::string_view{argv[1]} : std::string_view{"markdown"};
    if (fmt == "summary" || fmt == "--summary") {
        std::cout << bundle.summary() << '\n';
    } else if (fmt == "json" || fmt == "--json") {
        write_json(bundle, std::cout);
    } else if (fmt == "csv" || fmt == "--csv") {
        write_csv(bundle, std::cout);
    } else {
        std::cout << bundle.summary() << "\n\n";
        std::cout << bundle.to_markdown();
    }
}
