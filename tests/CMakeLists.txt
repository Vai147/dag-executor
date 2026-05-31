include(FetchContent)

# Pin GoogleTest to a release tag for reproducible builds.
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.2)

# Don't override the parent project's compiler/linker settings on Windows.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

add_executable(dag_tests
  smoke_test.cpp)

target_link_libraries(dag_tests
  PRIVATE dag::dag GTest::gtest_main dag_warnings)

# Auto-register each TEST() with CTest.
gtest_discover_tests(dag_tests)
