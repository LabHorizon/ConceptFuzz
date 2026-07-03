#include <conceptfuzz/conceptfuzz.hpp>

static_assert(cf::version_major == 0);
static_assert(cf::version_minor == 1);
static_assert(cf::meta::list_empty_v<cf::meta::typelist<>>);

int main() {
    return 0;
}
