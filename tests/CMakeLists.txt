# EXECUTABLE PROJECT - tests

# === Create Executable ===
add_executable(tests "tests.cpp" "BruteSolver.h" "BruteSolver.cpp")

# === Libraries ===
target_link_libraries(tests PRIVATE subsumption)
target_include_directories(tests PRIVATE "../include/")

# === Feature Enables ===
if (SUBSUMPTION_MSVC_STATIC_RUNTIME)
	set_property(TARGET tests PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
set_property(TARGET tests PROPERTY CXX_STANDARD 23)
enable_ipo(tests)
set_arch(tests)

target_compile_definitions(tests PRIVATE
    PROJECT_DIR="${PROJECT_SOURCE_DIR}"
)