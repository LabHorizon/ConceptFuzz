#pragma once

#include <conceptfuzz/core/runner.hpp>

#include <concepts>
#include <ranges>
#include <string_view>
#include <type_traits>

namespace cf::properties {
template <class suite>
report copy_constructible(std::string_view name = "model is copy constructible") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using model = typename tag::type;
        cf::expect(std::copy_constructible<model>, "model is not copy constructible");
    });
}

template <class suite>
report default_initializable(std::string_view name = "model is default initializable") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using model = typename tag::type;
        cf::expect(std::default_initializable<model>, "model is not default initializable");
    });
}

template <class suite>
report move_constructible(std::string_view name = "model is move constructible") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using model = typename tag::type;
        cf::expect(std::move_constructible<model>, "model is not move constructible");
    });
}

template <class suite>
report nothrow_move_constructible(std::string_view name = "model move construction is noexcept") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using model = typename tag::type;
        cf::expect(
            std::is_nothrow_move_constructible_v<model>,
            "move construction can throw");
    });
}

template <class suite>
report nothrow_copy_constructible(std::string_view name = "model copy construction is noexcept") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using model = typename tag::type;
        cf::expect(
            std::is_nothrow_copy_constructible_v<model>,
            "copy construction can throw");
    });
}

template <class suite>
report common_range(std::string_view name = "range is common") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using range = typename tag::type;
        cf::expect(std::ranges::common_range<range>, "range is not common");
    });
}

template <class suite>
report sized_range(std::string_view name = "range is sized") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using range = typename tag::type;
        cf::expect(std::ranges::sized_range<range>, "range is not sized");
    });
}

template <class suite>
report forward_range(std::string_view name = "range is forward") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using range = typename tag::type;
        cf::expect(std::ranges::forward_range<range>, "range is not forward");
    });
}

template <class suite>
report contiguous_range(std::string_view name = "range is contiguous") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using range = typename tag::type;
        cf::expect(std::ranges::contiguous_range<range>, "range is not contiguous");
    });
}

template <class suite>
report has_data(std::string_view name = "model has data member") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using model = typename tag::type;
        constexpr bool ok = requires(model &x) {
            x.data();
        };
        cf::expect(ok, "model has no data member");
    });
}

template <class suite>
report has_c_str(std::string_view name = "model has c_str member") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using model = typename tag::type;
        constexpr bool ok = requires(const model &x) {
            { x.c_str() } -> std::convertible_to<const char *>;
        };
        cf::expect(ok, "model has no c_str member");
    });
}

template <class suite>
report implicitly_convertible_to_int(std::string_view name = "model implicitly converts to int") {
    return cf::check<suite>(name, []<class tag>(tag) {
        using model = typename tag::type;
        cf::expect(std::convertible_to<model, int>, "model is not implicitly convertible to int");
    });
}
}
