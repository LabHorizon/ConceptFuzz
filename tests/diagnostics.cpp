#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <string>

int main() {
    auto ok = cf::check<cf::ranges::forward_suite>(
        "forward ranges are forward ranges",
        []<class tag>(tag) {
            using range = typename tag::type;
            cf::expect(std::ranges::forward_range<range>);
        });
    assert(ok.ok());

    auto fail = cf::check<cf::iterator::random_access_suite>(
        "random access is contiguous",
        []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(std::contiguous_iterator<it>, "iterator is not contiguous");
        });
    assert(!fail.ok());

    auto stats = cf::summarize(fail);
    assert(stats.cases == 1);
    assert(stats.total == 1);
    assert(stats.passed == 0);
    assert(stats.failed == 1);
    assert(!stats.ok());
    assert(stats.pass_rate() == 0.0);
    assert(stats.fail_rate() == 1.0);

    auto models = cf::failed_models(fail);
    assert(models.size() == 1);
    assert(models[0].find("random_access_iterator") != std::string::npos);

    auto messages = cf::failure_messages(fail);
    assert(messages.size() == 1);
    assert(messages[0] == "iterator is not contiguous");

    assert(cf::count_failures_for_model(fail, "random_access_iterator") == 1);
    assert(cf::count_failures_with_message(fail, "not contiguous") == 1);
    assert(cf::contains_failure(fail, "random_access_iterator", "not contiguous"));
    assert(!cf::contains_failure(fail, "proxy_forward_iterator"));

    auto by_model = cf::group_failures_by_model(fail);
    assert(by_model.size() == 1);
    assert(by_model[0].count == 1);

    auto by_message = cf::group_failures_by_message(fail);
    assert(by_message.size() == 1);
    assert(by_message[0].key == "iterator is not contiguous");

    cf::report_bundle bundle;
    bundle.add(ok);
    bundle.add(fail);
    assert(!bundle.ok());
    assert(bundle.cases() == 2);
    assert(bundle.total() == 3);
    assert(bundle.passed() == 2);
    assert(bundle.failed() == 1);
    assert(bundle.summary().find("2 cases") != std::string::npos);

    auto md = bundle.to_markdown();
    assert(md.find("# ConceptFuzz++ Report Bundle") != std::string::npos);
    assert(md.find("random access is contiguous") != std::string::npos);
    assert(md.find("forward ranges are forward ranges") != std::string::npos);
}
