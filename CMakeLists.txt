cmake_minimum_required(VERSION 3.14)
project(ColumnDB VERSION 0.1.0 LANGUAGES CXX)

# Require modern C++ (C++17 or C++20 for std::variant and concepts)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic -Werror")
    # -march=native tells the compiler to use all CPU features (like AVX2/AVX-512 for SIMD)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -march=native")
endif()

# We compile the src/ files into a static library
add_library(columndb src/column.cpp)

# Tell the library where to find its headers
target_include_directories(columndb PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

add_executable(db_cli src/main.cpp)
target_link_libraries(db_cli PRIVATE columndb)

add_executable(benchmark src/benchmark.cpp)
target_link_libraries(benchmark PRIVATE columndb)
