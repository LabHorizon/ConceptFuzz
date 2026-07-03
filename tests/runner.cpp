#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <cassert>
#include <string>

template <class range>
int sum(range &xs) {
    int out = 0;
    for (auto x : xs) {
        out += x;
    }
    return out;
}

int main() {
    auto good = cf::check<cf::ranges::input_suite>("sum works for input suite", []<class tag>(tag) {
        using range = typename tag::type;
        range xs{std::array<int, 4>{1, 2, 3, 4}};
        cf::expect(sum(xs) == 10, "sum mismatch");
    });

    assert(good.ok());
    assert(good.total == 11);
    assert(good.passed == 11);
    assert(good.failed() == 0);

    auto bad = cf::check<cf::ranges::input_suite>("intentional failure", []<class tag>(tag) {
        using range = typename tag::type;
        range xs{std::array<int, 4>{1, 2, 3, 4}};
        cf::expect(sum(xs) == 11, "intentional mismatch");
    });

    assert(!bad.ok());
    assert(bad.total == 11);
    assert(bad.passed == 0);
    assert(bad.failed() == 11);
    assert(!bad.failures[0].model.empty());
    assert(bad.failures[0].message == "intentional mismatch");
    assert(!bad.failures[0].assumption.empty());
    assert(!bad.failures[0].suggestion.empty());
    assert(bad.to_string().find("assumption:") != std::string::npos);
}
