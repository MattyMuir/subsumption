# LIBRARY PROJECT - subsumption

# === Includes ===
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# === Create Library ===
add_library(subsumption "subsumptionSolver.h" "subsumptionSolver.cpp" "DomainRefiner.h" "DomainRefiner.cpp" "NetworkSignature.h" "NetworkSignature.cpp" "subsumptionResult.h")

# === Link Libraries ===
find_package(sortnetutils REQUIRED)
target_link_libraries(subsumption PUBLIC sortnetutils::sortnetutils)

# === Feature Enables ===
set_target_properties(subsumption PROPERTIES
    DEBUG_POSTFIX          "d"
    RELWITHDEBINFO_POSTFIX "rd"
)
if (SUBSUMPTION_MSVC_STATIC_RUNTIME)
    set_property(TARGET subsumption PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
set_property(TARGET subsumption PROPERTY CXX_STANDARD 23)
enable_ipo(subsumption)
set_arch(subsumption)

# === Install ===
# Install binaries and headers
install(TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Config
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR} # static library files
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} # includes
)

# Export includes
install(DIRECTORY "../include"
        DESTINATION ${CMAKE_INSTALL_PREFIX})
install(DIRECTORY "../src"
        DESTINATION ${CMAKE_INSTALL_PREFIX}
        FILES_MATCHING
        PATTERN "*.h")

# Configure the main config.cmake file
configure_package_config_file(
    ${CMAKE_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

# Install the export set and configuration files
install(EXPORT ${PROJECT_NAME}Config
    FILE      ${PROJECT_NAME}Targets.cmake
    NAMESPACE ${PROJECT_NAME}::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)