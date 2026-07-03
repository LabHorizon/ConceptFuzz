#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
install_dir="${root}/build/install"
smoke_dir="${root}/build/package-smoke"

cmake --preset debug
cmake --build --preset debug
cmake --install "${root}/build/debug" --prefix "${install_dir}"

rm -rf "${smoke_dir}"
mkdir -p "${smoke_dir}"

cat > "${smoke_dir}/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.24)
project(conceptfuzzpp_package_smoke LANGUAGES CXX)

find_package(conceptfuzzpp CONFIG REQUIRED)

add_executable(package_smoke main.cpp)
target_link_libraries(package_smoke PRIVATE conceptfuzzpp::conceptfuzzpp)
CMAKE

cat > "${smoke_dir}/main.cpp" <<'CPP'
#include <conceptfuzz/conceptfuzz.hpp>

#include <array>
#include <cassert>
#include <ranges>

int main() {
    auto out = cf::check<cf::ranges::forward_suite>(
        "package smoke",
        []<class tag>(tag) {
            using r = typename tag::type;
            static_assert(std::ranges::forward_range<r>);
            r xs{std::array<int, 4>{1, 2, 3, 4}};
            int s = 0;
            for (auto x : xs) {
                s += x;
            }
            cf::expect(s == 10, "sum mismatch");
        });
    assert(out.ok());
}
CPP

cmake -S "${smoke_dir}" -B "${smoke_dir}/build" \
    -DCMAKE_PREFIX_PATH="${install_dir}" \
    -DCMAKE_BUILD_TYPE=Debug
cmake --build "${smoke_dir}/build"
"${smoke_dir}/build/package_smoke"
