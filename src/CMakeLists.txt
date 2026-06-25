# EXECUTABLE PROJECT - Subsumption

# === Create Executable ===
add_executable(Subsumption "main.cpp" "ClaudeSolver.h" "ClaudeSolver.cpp" "SubsumptionResult.h" "NaiveSolver.h" "NaiveSolver.cpp"   "TableSolver.h" "TableSolver.cpp" "Timer.h")

# === Libraries ===
find_package(sortnetutils REQUIRED)
target_link_libraries(Subsumption PUBLIC sortnetutils::sortnetutils)

# === Feature Enables ===
if (SUB_MSVC_STATIC_RUNTIME)
    set_property(TARGET Subsumption PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
target_compile_features(Subsumption PRIVATE cxx_std_23)
enable_ipo(Subsumption)
set_arch(Subsumption)