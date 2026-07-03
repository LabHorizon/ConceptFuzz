#include <conceptfuzz/conceptfuzz.hpp>

#include <cassert>
#include <concepts>
#include <memory>
#include <ranges>

namespace {
int checks = 0;

struct stream_sink {
    template <class t>
    stream_sink &operator<<(const t &) {
        return *this;
    }
};
}

#define INFO(msg) \
    do { \
        (void)(msg); \
    } while (false)

#define CHECK(cond) \
    do { \
        ++checks; \
        assert(static_cast<bool>(cond)); \
    } while (false)

#define REQUIRE(cond) \
    do { \
        ++checks; \
        assert(static_cast<bool>(cond)); \
    } while (false)

#define EXPECT_TRUE(cond) (assert(static_cast<bool>(cond)), ++checks, stream_sink{})
#define ASSERT_TRUE(cond) (assert(static_cast<bool>(cond)), ++checks, stream_sink{})

int main() {
    CF_CATCH2_CHECK_SUITE(cf::ranges::forward_suite, "catch2 forward ranges", {
        using r = CF_MODEL_TYPE;
        CF_EXPECT(std::ranges::forward_range<r>);
    });

    CF_CATCH2_REQUIRE_SUITE(cf::regular::value_suite, "catch2 movable values", {
        using value = CF_MODEL_TYPE;
        CF_EXPECT(std::movable<value>);
    });

    CF_GTEST_EXPECT_SUITE(cf::callable::invocable_suite, "gtest invocable callables", {
        using fn = CF_MODEL_TYPE;
        CF_EXPECT(std::invocable<fn &, int>);
    });

    CF_GTEST_ASSERT_SUITE(cf::allocator::allocator_suite, "gtest allocator value type", {
        using alloc = CF_MODEL_TYPE;
        CF_EXPECT((std::same_as<typename std::allocator_traits<alloc>::value_type, int>));
    });

    assert(checks == 4);
}

#undef ASSERT_TRUE
#undef EXPECT_TRUE
#undef REQUIRE
#undef CHECK
#undef INFO
