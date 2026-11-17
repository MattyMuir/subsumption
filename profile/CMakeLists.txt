# EXECUTABLE PROJECT - profile

# === Create Executable ===
add_executable(profile "profile.cpp" "Timer.h")

# === Libraries ===
target_link_libraries(profile PRIVATE subsumption)
target_include_directories(profile PRIVATE "../include/")

# === Feature Enables ===
if (SUBSUMPTION_MSVC_STATIC_RUNTIME)
	set_property(TARGET profile PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
set_property(TARGET profile PROPERTY CXX_STANDARD 23)
enable_ipo(profile)
set_arch(profile)

target_compile_definitions(profile PRIVATE
    PROJECT_DIR="${PROJECT_SOURCE_DIR}"
)