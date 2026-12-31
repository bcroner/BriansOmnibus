cmake_minimum_required(VERSION 3.20)
project(BriansOmnibus VERSION 0.2.0 LANGUAGES C CXX)
set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

option(OMNIBUS_ENABLE_VERILATOR "Build the RTL simulator and its tests" ON)
option(OMNIBUS_WERROR "Treat compiler warnings as errors" OFF)
option(OMNIBUS_SANITIZE "Build the C++ code with address and undefined-behaviour sanitizers" OFF)

# CHECK() in common/check.hpp stays active under NDEBUG; tests must use it instead of assert().
add_library(omnibus_common INTERFACE)
target_include_directories(omnibus_common INTERFACE common)
target_compile_options(omnibus_common INTERFACE -Wall -Wextra $<$<BOOL:${OMNIBUS_WERROR}>:-Werror>)
if(OMNIBUS_SANITIZE)
    target_compile_options(omnibus_common INTERFACE -fsanitize=address,undefined -fno-sanitize-recover=undefined -g)
    target_link_options(omnibus_common INTERFACE -fsanitize=address,undefined)
endif()

# Cross tools for the end-to-end tests. A test whose tools are missing is reported as skipped,
# or fails with -DOMNIBUS_REQUIRE_ALL_TESTS=ON (used in CI).
option(OMNIBUS_REQUIRE_ALL_TESTS "A missing cross tool fails its test instead of skipping it" OFF)

enable_testing()
add_subdirectory(compiler)
add_subdirectory(hypervisor)
if(OMNIBUS_ENABLE_VERILATOR)
    add_subdirectory(hardware)
endif()
