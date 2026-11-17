# GLOBAL - subsumption

# === Includes ===
cmake_policy(SET CMP0069 NEW)
include(cmake/macros.cmake)

# === Configuration ===
cmake_minimum_required(VERSION 3.21)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Enable multi-processor build
enable_mp()

# Options
set(WARNINGS OFF CACHE BOOL "Enables clang-tidy and warnings on clang-like compilers")
if (WARNINGS)
	add_compile_options("-Wall")
    add_compile_options("-Wextra")
    add_compile_options("-Wpedantic")
    enable_clangtidy()
endif()

set(SUBSUMPTION_NO_ITERATOR_DEBUGGING OFF CACHE BOOL "Disable iterator debugging")
if (SUBSUMPTION_NO_ITERATOR_DEBUGGING)
    add_compile_definitions(_HAS_ITERATOR_DEBUGGING=0)
endif()

set(SUBSUMPTION_MSVC_STATIC_RUNTIME, OFF CACHE BOOL "Use static C runtime library when taregting MSVC ABI")
if (SUBSUMPTION_MSVC_STATIC_RUNTIME)
    use_static_msvc_crt()
endif()

# === Projects ===
project("subsumption")
add_subdirectory("src")

add_subdirectory("examples")
add_subdirectory("profile")
add_subdirectory("testgen")

# === Tests ===
enable_testing()
set(CTEST_OUTPUT_ON_FAILURE ON)

add_subdirectory("tests")

add_test(NAME net_unsym_n3d2 COMMAND tests 0)
add_test(NAME net_unsym_n3d3 COMMAND tests 1)
add_test(NAME net_unsym_n4d2 COMMAND tests 2)
add_test(NAME net_unsym_n4d3 COMMAND tests 3)
add_test(NAME net_unsym_n5d2 COMMAND tests 4)
add_test(NAME net_unsym_n5d3 COMMAND tests 5)
add_test(NAME net_unsym_n6d2 COMMAND tests 6)
add_test(NAME net_unsym_n6d3 COMMAND tests 7)
add_test(NAME net_unsym_n7d2 COMMAND tests 8)
add_test(NAME net_unsym_n7d3 COMMAND tests 9)
add_test(NAME net_unsym_n8d2 COMMAND tests 10)
add_test(NAME net_unsym_n8d3 COMMAND tests 11)

add_test(NAME net_sym_n4d2 COMMAND tests 12)
add_test(NAME net_sym_n4d3 COMMAND tests 13)
add_test(NAME net_sym_n6d2 COMMAND tests 14)
add_test(NAME net_sym_n6d3 COMMAND tests 15)
add_test(NAME net_sym_n8d2 COMMAND tests 16)
add_test(NAME net_sym_n8d3 COMMAND tests 17)
add_test(NAME net_sym_n10d2 COMMAND tests 18)
add_test(NAME net_sym_n10d3 COMMAND tests 19)

add_test(NAME unit_unsym_n17d3 COMMAND tests 20)
add_test(NAME unit_unsym_n18d3 COMMAND tests 21)
add_test(NAME unit_sym_n18d3 COMMAND tests 22)

add_test(NAME set_unsym_n3 COMMAND tests 23)
add_test(NAME set_unsym_n4 COMMAND tests 24)
add_test(NAME set_unsym_n5 COMMAND tests 25)
add_test(NAME set_unsym_n6 COMMAND tests 26)
add_test(NAME set_unsym_n7 COMMAND tests 27)
add_test(NAME set_unsym_n8 COMMAND tests 28)

add_test(NAME set_sym_n4 COMMAND tests 29)
add_test(NAME set_sym_n6 COMMAND tests 30)
add_test(NAME set_sym_n8 COMMAND tests 31)
add_test(NAME set_sym_n10 COMMAND tests 32)