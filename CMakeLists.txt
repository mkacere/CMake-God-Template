cmake_minimum_required(VERSION 3.25)

project(
    MyProject
    VERSION 1.0.0
    DESCRIPTION "A modular C++ project"
    LANGUAGES CXX
)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "In-source builds are not allowed.")
endif()

# ── Global settings ─────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ── Shared include root (all modules reference this) ────────────────────────
set(PROJECT_INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include)

# ── Options ─────────────────────────────────────────────────────────────────
option(MYPROJECT_BUILD_TESTS       "Build unit tests"            ${PROJECT_IS_TOP_LEVEL})
option(MYPROJECT_BUILD_BENCHMARKS  "Build benchmarks"            ${PROJECT_IS_TOP_LEVEL})
option(MYPROJECT_ENABLE_SANITIZERS "Enable ASan/UBSan in Debug"  OFF)
option(MYPROJECT_ENABLE_LTO        "Enable LTO in Release"       OFF)
option(MYPROJECT_ENABLE_CLANG_TIDY "Enable clang-tidy"           OFF)

# ── Compiler warnings ──────────────────────────────────────────────────────
include(cmake/CompilerWarnings.cmake)

# ── Clang Tidy ──────────────────────────────────────────────────────
if(MYPROJECT_ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy)
    if(CLANG_TIDY_EXE)
        set(CMAKE_CXX_CLANG_TIDY
                ${CLANG_TIDY_EXE}
                --extra-arg=/EHsc
        )
    else()
        message(WARNING "clang-tidy not found")
    endif()
endif()

# ── Sanitizers ──────────────────────────────────────────────────────────────
add_library(project_sanitizers INTERFACE)

if(MYPROJECT_ENABLE_SANITIZERS)
    if(WIN32)
        message(STATUS "Sanitizers disabled on Windows – use Linux/CI instead.")
    else()
        target_compile_options(project_sanitizers
                INTERFACE
                -fsanitize=address,undefined -fno-omit-frame-pointer
        )
        target_link_options(project_sanitizers
                INTERFACE
                -fsanitize=address,undefined
        )
    endif()
endif()

# ── LTO ─────────────────────────────────────────────────────────────────────
if(MYPROJECT_ENABLE_LTO)
    include(CheckIPOSupported)
    check_ipo_supported(RESULT ipo_supported OUTPUT ipo_output)
    if(ipo_supported)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)
    else()
        message(WARNING "LTO not supported: ${ipo_output}")
    endif()
endif()

# ── Dependencies ────────────────────────────────────────────────────────────
include(FetchContent)

if(MYPROJECT_BUILD_TESTS OR MYPROJECT_BUILD_BENCHMARKS)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.15.2
        GIT_SHALLOW    TRUE
        FIND_PACKAGE_ARGS NAMES GTest
    )
    set(BUILD_GMOCK ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
endif()

if(MYPROJECT_BUILD_BENCHMARKS)
    FetchContent_Declare(
        googlebenchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG        v1.9.1
        GIT_SHALLOW    TRUE
        FIND_PACKAGE_ARGS NAMES benchmark
    )
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
endif()

if(MYPROJECT_BUILD_TESTS OR MYPROJECT_BUILD_BENCHMARKS)
    FetchContent_MakeAvailable(googletest)
endif()

if(MYPROJECT_BUILD_BENCHMARKS)
    FetchContent_MakeAvailable(googlebenchmark)
endif()

# ── Targets ─────────────────────────────────────────────────────────────────
add_subdirectory(src)
add_subdirectory(app)

if(MYPROJECT_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(MYPROJECT_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()
