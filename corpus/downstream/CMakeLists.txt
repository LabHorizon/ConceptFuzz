cmake_minimum_required(VERSION 3.24)

project(conceptfuzzpp_downstream_corpus LANGUAGES CXX)

find_package(conceptfuzzpp CONFIG REQUIRED)

add_executable(downstream_corpus main.cpp)
target_link_libraries(downstream_corpus PRIVATE conceptfuzzpp::conceptfuzzpp)
