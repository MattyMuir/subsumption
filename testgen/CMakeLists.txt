# EXECUTABLE PROJECT - testgen

# === Create Executable ===
add_executable(testgen "testgen.cpp")

# === Libraries ===
target_link_libraries(testgen PRIVATE subsumption)
target_include_directories(testgen PRIVATE "../include/")

# === Feature Enables ===
if (SUBSUMPTION_MSVC_STATIC_RUNTIME)
	set_property(TARGET testgen PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
set_property(TARGET testgen PROPERTY CXX_STANDARD 23)
enable_ipo(testgen)
set_arch(testgen)