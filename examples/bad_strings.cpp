#include <conceptfuzz/conceptfuzz.hpp>

#include <iostream>
#include <string>
#include <string_view>
#include <type_traits>

int main() {
    std::cout << cf::check<cf::strings::string_suite>(
        "bad assumption: string-like types expose c_str",
        []<class tag>(tag) {
            using text = typename tag::type;
            cf::expect(cf::archetypes::has_c_str_v<text>, "no c_str member");
        }) << "\n\n";

    std::cout << cf::check<cf::strings::string_suite>(
        "bad assumption: string-like types are copyable",
        []<class tag>(tag) {
            using text = typename tag::type;
            cf::expect(std::copy_constructible<text>, "string-like type is move-only");
        }) << "\n\n";

    std::cout << cf::check<cf::strings::string_suite>(
        "bad assumption: append cannot fail",
        []<class tag>(tag) {
            using text = typename tag::type;
            text x{std::string_view{"a"}};
            x.append("b");
        }) << "\n\n";

    cf::archetypes::string_counts c;
    cf::archetypes::counted_string text{c, "ab"};
    std::string out;
    for (char ch : text) {
        out.push_back(ch);
    }
    text.append("c");
    (void)text.size();
    (void)text.c_str();

    std::cout << "counted_string text: " << out << '\n';
    std::cout << "counted_string begin calls: " << c.begins << '\n';
    std::cout << "counted_string end calls: " << c.ends << '\n';
    std::cout << "counted_string size calls: " << c.sizes << '\n';
    std::cout << "counted_string c_str calls: " << c.c_str_calls << '\n';
    std::cout << "counted_string appends: " << c.appends << '\n';
}
