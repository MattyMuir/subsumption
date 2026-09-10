# EXECUTABLE PROJECT - Subsumption

# === Create Executable ===
add_executable(Subsumption "main.cpp" "SubsumptionResult.h" "NaiveSolver.h" "NaiveSolver.cpp" "SubsumptionSolverOld.h" "SubsumptionSolverOld.cpp" "Timer.h" "tests.cpp" "tests.h" "random.cpp" "random.h"   "NetworkSignature.cpp" "NetworkSignature.h" "DomainRefiner.h" "DomainRefiner.cpp" "SubsumptionSolver.cpp" "SubsumptionSolver.h")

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