cmake_minimum_required(VERSION 3.20)

project(dag_executor
  VERSION 0.1.0
  DESCRIPTION "Real-time DAG executor with lock-free channels"
  LANGUAGES CXX)

# ---- Global settings ----
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for clang-tidy / editors.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Default to Debug if no build type given (single-config generators).
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# ---- Options ----
option(DAG_BUILD_TESTS "Build unit tests" ON)
option(DAG_WARNINGS_AS_ERRORS "Treat warnings as errors" ON)

# ---- Warning flags (interface target, attach per-target) ----
add_library(dag_warnings INTERFACE)
if(MSVC)
  target_compile_options(dag_warnings INTERFACE /W4)
  if(DAG_WARNINGS_AS_ERRORS)
    target_compile_options(dag_warnings INTERFACE /WX)
  endif()
else()
  target_compile_options(dag_warnings INTERFACE
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)
  if(DAG_WARNINGS_AS_ERRORS)
    target_compile_options(dag_warnings INTERFACE -Werror)
  endif()
endif()

# ---- Library ----
add_subdirectory(src)

# ---- Tests ----
if(DAG_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
