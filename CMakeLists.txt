cmake_minimum_required(VERSION 3.14)
project(IOT101_SmartClassroom
    VERSION 1.0.0
    DESCRIPTION "Smart Classroom IoT Teaching Project"
    LANGUAGES CXX
)

# ==============================================================================
# C++ Standard Configuration
# ==============================================================================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for IDE integration
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ==============================================================================
# Build Options
# ==============================================================================
option(BUILD_TESTING "Build unit tests" ON)
option(FETCH_DEPENDENCIES "Use FetchContent for dependencies" ON)

# ==============================================================================
# Compiler Flags
# ==============================================================================
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Native build flag (excludes Arduino-specific code)
add_compile_definitions(NATIVE_BUILD)

# ==============================================================================
# FetchContent - External Dependencies
# ==============================================================================
include(FetchContent)

# ------------------------------------------------------------------------------
# Unity Test Framework
# https://github.com/ThrowTheSwitch/Unity
# Lightweight C testing framework, perfect for embedded systems
# ------------------------------------------------------------------------------
if(FETCH_DEPENDENCIES)
    message(STATUS "Fetching Unity test framework...")
    FetchContent_Declare(
        unity
        GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
        GIT_TAG        v2.5.2
    )
    FetchContent_MakeAvailable(unity)

    # Create Unity library target
    add_library(unity STATIC
        ${unity_SOURCE_DIR}/src/unity.c
    )
    target_include_directories(unity PUBLIC
        ${unity_SOURCE_DIR}/src
    )
endif()

# ------------------------------------------------------------------------------
# ArduinoJson
# https://github.com/bblanchon/ArduinoJson
# Efficient JSON library for embedded systems
# Used for: Cloud API communication, configuration parsing
# ------------------------------------------------------------------------------
if(FETCH_DEPENDENCIES)
    message(STATUS "Fetching ArduinoJson...")
    FetchContent_Declare(
        arduinojson
        GIT_REPOSITORY https://github.com/bblanchon/ArduinoJson.git
        GIT_TAG        v7.0.4
    )
    FetchContent_MakeAvailable(arduinojson)
endif()

# ------------------------------------------------------------------------------
# Embedded Template Library (ETL)
# https://github.com/ETLCPP/etl
# STL-like containers designed for embedded systems
# Used for: Fixed-size containers, memory-safe data structures
# ------------------------------------------------------------------------------
if(FETCH_DEPENDENCIES)
    message(STATUS "Fetching Embedded Template Library (ETL)...")
    FetchContent_Declare(
        etl
        GIT_REPOSITORY https://github.com/ETLCPP/etl.git
        GIT_TAG        20.38.0
    )
    FetchContent_MakeAvailable(etl)
endif()

# ==============================================================================
# Project Libraries
# ==============================================================================

# SensorValidator Library
add_library(SensorValidator STATIC
    lib/SensorValidator/SensorValidator.cpp
)
target_include_directories(SensorValidator PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/SensorValidator
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# ComfortAnalyzer Library
add_library(ComfortAnalyzer STATIC
    lib/ComfortAnalyzer/ComfortAnalyzer.cpp
)
target_include_directories(ComfortAnalyzer PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/ComfortAnalyzer
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# AlertManager Library
add_library(AlertManager STATIC
    lib/AlertManager/AlertManager.cpp
)
target_include_directories(AlertManager PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/AlertManager
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# CloudConnector Library (header-only for native, uses mocks)
add_library(CloudConnector STATIC
    lib/CloudConnector/CloudConnector.cpp
)
target_include_directories(CloudConnector PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/CloudConnector
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# ==============================================================================
# Unit Tests
# ==============================================================================
if(BUILD_TESTING)
    enable_testing()

    # Test executable for SensorValidator
    add_executable(test_sensor_validator
        test/native/test_sensor_validator/test_main.cpp
    )
    target_link_libraries(test_sensor_validator PRIVATE
        unity
        SensorValidator
    )
    target_include_directories(test_sensor_validator PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    add_test(NAME SensorValidatorTests COMMAND test_sensor_validator)

    # Test executable for ComfortAnalyzer
    add_executable(test_comfort_analyzer
        test/native/test_comfort_analyzer/test_main.cpp
    )
    target_link_libraries(test_comfort_analyzer PRIVATE
        unity
        ComfortAnalyzer
    )
    target_include_directories(test_comfort_analyzer PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    add_test(NAME ComfortAnalyzerTests COMMAND test_comfort_analyzer)

    # Combined test target
    add_custom_target(run_tests
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
        DEPENDS test_sensor_validator test_comfort_analyzer
        COMMENT "Running all unit tests..."
    )
endif()

# ==============================================================================
# Installation (optional)
# ==============================================================================
install(TARGETS SensorValidator ComfortAnalyzer AlertManager CloudConnector
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

install(DIRECTORY
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/SensorValidator/
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/ComfortAnalyzer/
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/AlertManager/
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/CloudConnector/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)

# ==============================================================================
# Print Configuration Summary
# ==============================================================================
message(STATUS "")
message(STATUS "========================================")
message(STATUS "IOT101 Smart Classroom Configuration")
message(STATUS "========================================")
message(STATUS "CMake version:     ${CMAKE_VERSION}")
message(STATUS "C++ Standard:      ${CMAKE_CXX_STANDARD}")
message(STATUS "Build type:        ${CMAKE_BUILD_TYPE}")
message(STATUS "Build testing:     ${BUILD_TESTING}")
message(STATUS "Fetch dependencies: ${FETCH_DEPENDENCIES}")
message(STATUS "========================================")
message(STATUS "")
