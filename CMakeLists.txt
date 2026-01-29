# ==============================================================================
# IOT101 Smart Classroom - Modern CMake Configuration
# ==============================================================================
# This CMakeLists.txt follows Modern CMake practices from "Modern CMake for C++"
# by Rafal Swidzinski. Key principles applied:
#   - Target-centric approach (Ch. 5)
#   - Transitive dependencies via INTERFACE libraries
#   - Generator expressions for conditional configuration (Ch. 6)
#   - FetchContent for dependency management (Ch. 9)
#   - CTest integration with labels (Ch. 11)
#   - Analysis tool integration (Ch. 12)
#   - CMake Presets for reproducible builds (Ch. 16)
# ==============================================================================

cmake_minimum_required(VERSION 3.21)

project(IOT101_SmartClassroom
    VERSION 1.0.0
    DESCRIPTION "Smart Classroom IoT Teaching Project"
    HOMEPAGE_URL "https://github.com/example/iot101"
    LANGUAGES C CXX
)

# Prevent in-source builds (Modern CMake best practice)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "In-source builds are not allowed. Use: cmake -B build")
endif()

# ==============================================================================
# Build Options
# ==============================================================================
option(BUILD_TESTING "Build unit tests" ON)
option(FETCH_DEPENDENCIES "Use FetchContent for external dependencies" ON)
option(ENABLE_COVERAGE "Enable code coverage instrumentation" OFF)
option(ENABLE_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(ENABLE_CLANG_TIDY "Enable clang-tidy static analysis" OFF)

# ==============================================================================
# Global Settings
# ==============================================================================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build type default (for single-config generators)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type" FORCE)
    message(STATUS "Build type not specified, defaulting to Debug")
endif()

# ==============================================================================
# INTERFACE Library: Common Project Settings (Ch. 5 - Transitive Dependencies)
# ==============================================================================
# This INTERFACE library propagates common settings to all project targets.
# Any target linking to this inherits these properties automatically.

add_library(project_options INTERFACE)
add_library(IOT101::Options ALIAS project_options)

# C++ standard propagation
target_compile_features(project_options INTERFACE cxx_std_17)

# Native build flag (excludes Arduino-specific code paths)
target_compile_definitions(project_options INTERFACE
    NATIVE_BUILD
    $<$<CONFIG:Debug>:DEBUG_MODE>
    $<$<CONFIG:Release>:NDEBUG>
)

# ==============================================================================
# INTERFACE Library: Compiler Warnings (Ch. 5 + Ch. 6 Generator Expressions)
# ==============================================================================
add_library(project_warnings INTERFACE)
add_library(IOT101::Warnings ALIAS project_warnings)

# Platform-specific warning flags using generator expressions
target_compile_options(project_warnings INTERFACE
    # GCC/Clang warnings
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
        -Wcast-align
        -Wunused
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
    >
    # GCC-specific warnings
    $<$<CXX_COMPILER_ID:GNU>:
        -Wmisleading-indentation
        -Wduplicated-cond
        -Wduplicated-branches
        -Wlogical-op
    >
    # Clang-specific warnings
    $<$<CXX_COMPILER_ID:Clang,AppleClang>:
        -Wshadow-all
    >
    # MSVC warnings
    $<$<CXX_COMPILER_ID:MSVC>:
        /W4
        /permissive-
    >
)

# Warnings as errors (optional, enabled via preset or option)
target_compile_options(project_warnings INTERFACE
    $<$<AND:$<BOOL:${ENABLE_WARNINGS_AS_ERRORS}>,$<CXX_COMPILER_ID:GNU,Clang,AppleClang>>:-Werror>
    $<$<AND:$<BOOL:${ENABLE_WARNINGS_AS_ERRORS}>,$<CXX_COMPILER_ID:MSVC>>:/WX>
)

# ==============================================================================
# Code Coverage Support (Ch. 11)
# ==============================================================================
add_library(project_coverage INTERFACE)
add_library(IOT101::Coverage ALIAS project_coverage)

if(ENABLE_COVERAGE)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(project_coverage INTERFACE --coverage -O0 -g)
        target_link_options(project_coverage INTERFACE --coverage)
        message(STATUS "Code coverage enabled")
    else()
        message(WARNING "Code coverage requires GCC or Clang")
    endif()
endif()

# ==============================================================================
# Clang-Tidy Integration (Ch. 12 - Program Analysis)
# ==============================================================================
if(ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy)
    if(CLANG_TIDY_EXE)
        set(CMAKE_CXX_CLANG_TIDY
            ${CLANG_TIDY_EXE}
            -checks=*,-llvmlibc-*,-fuchsia-*,-altera-*
            --warnings-as-errors=*
        )
        message(STATUS "clang-tidy enabled: ${CLANG_TIDY_EXE}")
    else()
        message(WARNING "clang-tidy requested but not found")
    endif()
endif()

# ==============================================================================
# FetchContent: External Dependencies (Ch. 9)
# ==============================================================================
include(FetchContent)

if(FETCH_DEPENDENCIES)
    # --------------------------------------------------------------------------
    # Unity Test Framework
    # Lightweight C testing framework, perfect for embedded systems
    # --------------------------------------------------------------------------
    message(STATUS "Fetching Unity test framework...")
    FetchContent_Declare(
        unity
        GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
        GIT_TAG        v2.5.2
        GIT_SHALLOW    TRUE  # Faster clone
    )
    FetchContent_MakeAvailable(unity)

    # Create modern Unity target with proper include propagation
    if(NOT TARGET Unity::Framework)
        add_library(unity_lib STATIC ${unity_SOURCE_DIR}/src/unity.c)
        target_include_directories(unity_lib PUBLIC ${unity_SOURCE_DIR}/src)
        add_library(Unity::Framework ALIAS unity_lib)
    endif()

    # --------------------------------------------------------------------------
    # ArduinoJson - Efficient JSON for embedded systems
    # --------------------------------------------------------------------------
    message(STATUS "Fetching ArduinoJson...")
    FetchContent_Declare(
        arduinojson
        GIT_REPOSITORY https://github.com/bblanchon/ArduinoJson.git
        GIT_TAG        v7.0.4
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(arduinojson)

    # --------------------------------------------------------------------------
    # Embedded Template Library (ETL) - STL-like for embedded
    # --------------------------------------------------------------------------
    message(STATUS "Fetching Embedded Template Library (ETL)...")
    FetchContent_Declare(
        etl
        GIT_REPOSITORY https://github.com/ETLCPP/etl.git
        GIT_TAG        20.38.0
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(etl)
endif()

# ==============================================================================
# Project Libraries (Ch. 5 - Target-Centric Approach)
# ==============================================================================
# Each library is self-contained with its own include directories.
# Linking automatically propagates include paths via PUBLIC/INTERFACE.

# ------------------------------------------------------------------------------
# SensorValidator Library
# ------------------------------------------------------------------------------
add_library(SensorValidator STATIC
    lib/SensorValidator/SensorValidator.cpp
)
add_library(IOT101::SensorValidator ALIAS SensorValidator)

target_include_directories(SensorValidator
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lib/SensorValidator>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_link_libraries(SensorValidator
    PRIVATE IOT101::Options IOT101::Warnings IOT101::Coverage
)

# ------------------------------------------------------------------------------
# ComfortAnalyzer Library
# ------------------------------------------------------------------------------
add_library(ComfortAnalyzer STATIC
    lib/ComfortAnalyzer/ComfortAnalyzer.cpp
)
add_library(IOT101::ComfortAnalyzer ALIAS ComfortAnalyzer)

target_include_directories(ComfortAnalyzer
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lib/ComfortAnalyzer>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_link_libraries(ComfortAnalyzer
    PRIVATE IOT101::Options IOT101::Warnings IOT101::Coverage
)

# ------------------------------------------------------------------------------
# AlertManager Library
# ------------------------------------------------------------------------------
add_library(AlertManager STATIC
    lib/AlertManager/AlertManager.cpp
)
add_library(IOT101::AlertManager ALIAS AlertManager)

target_include_directories(AlertManager
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lib/AlertManager>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_link_libraries(AlertManager
    PRIVATE IOT101::Options IOT101::Warnings IOT101::Coverage
)

# ------------------------------------------------------------------------------
# CloudConnector Library (uses mocks in native build)
# ------------------------------------------------------------------------------
add_library(CloudConnector STATIC
    lib/CloudConnector/CloudConnector.cpp
)
add_library(IOT101::CloudConnector ALIAS CloudConnector)

target_include_directories(CloudConnector
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lib/CloudConnector>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_link_libraries(CloudConnector
    PRIVATE IOT101::Options IOT101::Warnings IOT101::Coverage
)

# ==============================================================================
# Unit Tests (Ch. 11 - Testing Frameworks)
# ==============================================================================
if(BUILD_TESTING)
    enable_testing()
    include(CTest)

    # Test for SensorValidator
    add_executable(test_sensor_validator
        test/native/test_sensor_validator/test_main.cpp
    )
    target_link_libraries(test_sensor_validator
        PRIVATE
            Unity::Framework
            IOT101::SensorValidator
            IOT101::Options
            IOT101::Coverage
    )
    add_test(NAME SensorValidatorTests COMMAND test_sensor_validator)
    set_tests_properties(SensorValidatorTests PROPERTIES
        LABELS "unit;sensor"
        TIMEOUT 30
    )

    # Test for ComfortAnalyzer
    add_executable(test_comfort_analyzer
        test/native/test_comfort_analyzer/test_main.cpp
    )
    target_link_libraries(test_comfort_analyzer
        PRIVATE
            Unity::Framework
            IOT101::ComfortAnalyzer
            IOT101::Options
            IOT101::Coverage
    )
    add_test(NAME ComfortAnalyzerTests COMMAND test_comfort_analyzer)
    set_tests_properties(ComfortAnalyzerTests PROPERTIES
        LABELS "unit;comfort"
        TIMEOUT 30
    )

    # Convenience target to run all tests
    add_custom_target(run_tests
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure -C $<CONFIG>
        DEPENDS test_sensor_validator test_comfort_analyzer
        COMMENT "Running all unit tests..."
        VERBATIM
    )
endif()

# ==============================================================================
# Analysis Targets (Ch. 12 - Program Analysis Tools)
# ==============================================================================

# Collect all source files for analysis
file(GLOB_RECURSE PROJECT_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/test/*.cpp
)

# ------------------------------------------------------------------------------
# clang-format target
# ------------------------------------------------------------------------------
find_program(CLANG_FORMAT_EXE NAMES clang-format)
if(CLANG_FORMAT_EXE)
    add_custom_target(format
        COMMAND ${CLANG_FORMAT_EXE} -i ${PROJECT_SOURCES}
        COMMENT "Running clang-format on all source files..."
        VERBATIM
    )
    add_custom_target(format-check
        COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror ${PROJECT_SOURCES}
        COMMENT "Checking clang-format compliance..."
        VERBATIM
    )
    message(STATUS "clang-format targets available: 'format', 'format-check'")
endif()

# ------------------------------------------------------------------------------
# cppcheck target (if available)
# ------------------------------------------------------------------------------
find_program(CPPCHECK_EXE NAMES cppcheck)
if(CPPCHECK_EXE)
    add_custom_target(cppcheck
        COMMAND ${CPPCHECK_EXE}
            --enable=all
            --std=c++17
            --suppress=missingIncludeSystem
            --quiet
            ${CMAKE_CURRENT_SOURCE_DIR}/lib
        COMMENT "Running cppcheck static analysis..."
        VERBATIM
    )
    message(STATUS "cppcheck target available")
endif()

# ------------------------------------------------------------------------------
# Coverage report generation (requires lcov)
# ------------------------------------------------------------------------------
if(ENABLE_COVERAGE)
    find_program(LCOV_EXE NAMES lcov)
    find_program(GENHTML_EXE NAMES genhtml)
    if(LCOV_EXE AND GENHTML_EXE)
        add_custom_target(coverage
            COMMAND ${LCOV_EXE} --capture --directory . --output-file coverage.info
            COMMAND ${LCOV_EXE} --remove coverage.info '/usr/*' '*/test/*' --output-file coverage.info
            COMMAND ${GENHTML_EXE} coverage.info --output-directory coverage_report
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Generating code coverage report..."
            VERBATIM
        )
        message(STATUS "Coverage report target available: 'coverage'")
    endif()
endif()

# ==============================================================================
# Installation (Ch. 14) - Simplified for teaching project
# ==============================================================================
# Note: For a full production project, you would also export INTERFACE libraries
# and create a proper package config. For this teaching project, we keep it simple.

include(GNUInstallDirs)

install(TARGETS SensorValidator ComfortAnalyzer AlertManager CloudConnector
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/SensorValidator/
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/ComfortAnalyzer/
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/AlertManager/
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/CloudConnector/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
)

# ==============================================================================
# Configuration Summary
# ==============================================================================
message(STATUS "")
message(STATUS "========================================")
message(STATUS " IOT101 Smart Classroom Configuration")
message(STATUS "========================================")
message(STATUS "CMake version:       ${CMAKE_VERSION}")
message(STATUS "Generator:           ${CMAKE_GENERATOR}")
message(STATUS "Build type:          ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard:        ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler:            ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "")
message(STATUS "Options:")
message(STATUS "  BUILD_TESTING:     ${BUILD_TESTING}")
message(STATUS "  FETCH_DEPENDENCIES: ${FETCH_DEPENDENCIES}")
message(STATUS "  ENABLE_COVERAGE:   ${ENABLE_COVERAGE}")
message(STATUS "  ENABLE_CLANG_TIDY: ${ENABLE_CLANG_TIDY}")
message(STATUS "  WARNINGS_AS_ERRORS: ${ENABLE_WARNINGS_AS_ERRORS}")
message(STATUS "========================================")
message(STATUS "")
