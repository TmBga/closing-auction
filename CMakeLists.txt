cmake_minimum_required(VERSION 3.20)
project(ClosingAuction LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/extern
)

add_library(core
    src/order.cpp
    src/order_book.cpp
    src/closing_auction_engine.cpp
    src/auction_result.cpp
    src/closing_auction.cpp
    src/order_reader.cpp
)

# Executable pour l'enchère de clôture
add_executable(auction src/main.cpp)
target_link_libraries(auction core)

include(FetchContent)

cmake_policy(SET CMP0135 NEW)

# Tests sous gtests
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

file(GLOB TEST_SOURCES 
    "${PROJECT_SOURCE_DIR}/tests/*/*.cpp")

# Executable pour les tests
add_executable(run_tests
    ${TEST_SOURCES}
)

target_link_libraries(run_tests
    gtest_main
    pthread
    core
)

set_target_properties(auction PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/
)

set_target_properties(run_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/
)