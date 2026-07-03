#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <string>

int main() {
    auto result =
        cf::check<cf::regular::value_suite>("value can be copied", []<class tag>(tag) {
            using value = typename tag::type;
            cf::expect(std::copy_constructible<value>, "value is move-only");
        });

    assert(!result.ok());
    assert(result.failed() == 1);
    assert(result.summary() == "value can be copied: 5/6 passed");
    assert(result.failures[0].model.find("move_only_value") != std::string::npos);
    assert(result.failures[0].assumption.find("not copy constructible") != std::string::npos);
    assert(result.failures[0].suggestion.find("require copy_constructible") != std::string::npos);

    const auto text = result.to_string();
    assert(text.find("value can be copied: 5/6 passed") != std::string::npos);
    assert(text.find("assumption: value is movable but not copy constructible") !=
           std::string::npos);
    assert(text.find("try: move the value") != std::string::npos);

    const auto compact = result.to_string(false);
    assert(compact.find("assumption:") == std::string::npos);
    assert(compact.find("try:") == std::string::npos);
}
