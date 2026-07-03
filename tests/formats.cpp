#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <string>
#include <type_traits>

int main() {
    assert(cf::escape_json("a\"b\\c\n") == "a\\\"b\\\\c\\n");
    assert(cf::escape_xml("a<b&c>\"'") == "a&lt;b&amp;c&gt;&quot;&apos;");

    auto ok = cf::check<cf::ranges::forward_suite>(
        "format ok",
        []<class tag>(tag) {
            using r = typename tag::type;
            cf::expect(std::ranges::forward_range<r>);
        });
    assert(ok.ok());

    auto ok_md = cf::to_markdown(ok);
    assert(ok_md.find("## format ok") != std::string::npos);
    assert(ok_md.find("2/2 passed") != std::string::npos);

    auto ok_json = cf::to_json(ok);
    assert(ok_json.find("\"ok\":true") != std::string::npos);
    assert(ok_json.find("\"failed\":0") != std::string::npos);

    auto ok_xml = cf::to_junit(ok);
    assert(ok_xml.find("<testsuite") != std::string::npos);
    assert(ok_xml.find("failures=\"0\"") != std::string::npos);

    auto fail = cf::check<cf::iterator::random_access_suite>(
        "random access is contiguous",
        []<class tag>(tag) {
            using it = typename tag::type;
            cf::expect(std::contiguous_iterator<it>, "iterator is not contiguous");
        });
    assert(!fail.ok());
    assert(fail.failed() == 1);

    auto fail_text = cf::format_report(fail, cf::report_format::text);
    assert(fail_text.find("iterator is not contiguous") != std::string::npos);

    auto fail_md = cf::format_report(fail, cf::report_format::markdown);
    assert(fail_md.find("| Model | Message | Hidden Assumption | Suggested Fix |") != std::string::npos);
    assert(fail_md.find("random_access_iterator") != std::string::npos);

    auto fail_json = cf::format_report(fail, cf::report_format::json);
    assert(fail_json.find("\"ok\":false") != std::string::npos);
    assert(fail_json.find("\"model\":\"cf::archetypes::random_access_iterator<int>\"") != std::string::npos);
    assert(fail_json.find("require contiguous_iterator") != std::string::npos);

    auto fail_xml = cf::format_report(fail, cf::report_format::junit);
    assert(fail_xml.find("failures=\"1\"") != std::string::npos);
    assert(fail_xml.find("<failure message=\"iterator is not contiguous\">") != std::string::npos);
    assert(fail_xml.find("try: require contiguous_iterator") != std::string::npos);
}
