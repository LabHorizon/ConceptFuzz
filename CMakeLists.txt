cmake_minimum_required(VERSION 3.24)

project(conceptfuzzpp VERSION 0.1.0 LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(CONCEPTFUZZPP_BUILD_EXAMPLES "Build conceptfuzzpp examples" ON)
option(CONCEPTFUZZPP_BUILD_TESTS "Build conceptfuzzpp tests" ON)
option(CONCEPTFUZZPP_BUILD_CORPUS "Build conceptfuzzpp real-world corpus" ON)

add_library(conceptfuzzpp INTERFACE)
add_library(conceptfuzzpp::conceptfuzzpp ALIAS conceptfuzzpp)

target_compile_features(conceptfuzzpp INTERFACE cxx_std_20)
target_include_directories(
    conceptfuzzpp
    INTERFACE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Tests, corpus programs, and examples verify behaviour with <cassert>.
# Undefine NDEBUG for those targets so release-configuration runs still
# execute the assertions instead of compiling them out.
if(MSVC)
    set(conceptfuzzpp_keep_asserts /UNDEBUG)
else()
    set(conceptfuzzpp_keep_asserts -UNDEBUG)
endif()

if(CONCEPTFUZZPP_BUILD_EXAMPLES)
    set(conceptfuzzpp_examples
        bad_ranges
        bad_range_lifetimes
        bad_values
        bad_compiletime
        bad_exceptions
        bad_containers
        bad_concurrency
        bad_strings
        bad_numerics
        bad_callables
        bad_allocators
        bad_iterators
        report_formats
        adapter_showcase
        fix_patterns
        diagnostics_showcase
        property_showcase
        poster_hooks
    )
    foreach(example IN LISTS conceptfuzzpp_examples)
        add_executable(conceptfuzzpp_${example} examples/${example}.cpp)
        target_link_libraries(conceptfuzzpp_${example} PRIVATE conceptfuzzpp::conceptfuzzpp)
        target_compile_options(conceptfuzzpp_${example} PRIVATE ${conceptfuzzpp_keep_asserts})
    endforeach()
endif()

if(CONCEPTFUZZPP_BUILD_TESTS)
    enable_testing()

    # Keep MSVC's debug CRT from turning a failed assert into an interactive
    # dialog box, which would hang headless CI runners.
    if(MSVC)
        set(conceptfuzzpp_test_support tests/support/msvc_crt_report.cpp)
    else()
        set(conceptfuzzpp_test_support "")
    endif()

    set(conceptfuzzpp_tests
        smoke
        meta
        ranges
        values
        compiletime
        exceptions
        containers
        concurrency
        strings
        numerics
        callables
        allocators
        adapters
        framework_macros
        iterators
        runner
        report
        formats
        diagnostics
        properties
        range_failures
        range_lifetimes
        value_failures
        compiletime_failures
        exception_failures
        container_failures
        concurrency_failures
        string_failures
        numeric_failures
        callable_failures
        allocator_failures
        iterator_failures
    )
    foreach(test IN LISTS conceptfuzzpp_tests)
        add_executable(conceptfuzzpp_${test} tests/${test}.cpp ${conceptfuzzpp_test_support})
        target_link_libraries(conceptfuzzpp_${test} PRIVATE conceptfuzzpp::conceptfuzzpp)
        target_compile_options(conceptfuzzpp_${test} PRIVATE ${conceptfuzzpp_keep_asserts})
        add_test(NAME conceptfuzzpp_${test} COMMAND conceptfuzzpp_${test})
    endforeach()

    if(CONCEPTFUZZPP_BUILD_CORPUS)
        add_executable(
            conceptfuzzpp_corpus_real_world
            corpus/real_world_examples.cpp
            ${conceptfuzzpp_test_support}
        )
        target_link_libraries(conceptfuzzpp_corpus_real_world PRIVATE conceptfuzzpp::conceptfuzzpp)
        target_compile_options(conceptfuzzpp_corpus_real_world PRIVATE ${conceptfuzzpp_keep_asserts})
        add_test(NAME conceptfuzzpp_corpus_real_world COMMAND conceptfuzzpp_corpus_real_world)

        add_executable(
            conceptfuzzpp_corpus_friendly_baselines
            corpus/friendly_baselines.cpp
            ${conceptfuzzpp_test_support}
        )
        target_link_libraries(conceptfuzzpp_corpus_friendly_baselines PRIVATE conceptfuzzpp::conceptfuzzpp)
        target_compile_options(conceptfuzzpp_corpus_friendly_baselines PRIVATE ${conceptfuzzpp_keep_asserts})
        add_test(NAME conceptfuzzpp_corpus_friendly_baselines COMMAND conceptfuzzpp_corpus_friendly_baselines)
    endif()
endif()

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(TARGETS conceptfuzzpp EXPORT conceptfuzzppTargets)
install(
    EXPORT conceptfuzzppTargets
    NAMESPACE conceptfuzzpp::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/conceptfuzzpp
)

configure_package_config_file(
    cmake/conceptfuzzppConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/conceptfuzzppConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/conceptfuzzpp
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/conceptfuzzppConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/conceptfuzzppConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/conceptfuzzppConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/conceptfuzzpp
)
