cmake_minimum_required(VERSION 3.14)
project(my_project)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/b514bdc898e2951020cbdca1304b75f5950d1f59.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_subdirectory(src/game)
add_subdirectory(test/game)

# Temporarily disable components with external dependencies
# add_subdirectory(src/uri)
# add_subdirectory(test/uri)
# add_subdirectory(src/server)
# add_subdirectory(test/server)
# add_subdirectory(src/cli)
# add_subdirectory(test/cli)

add_subdirectory(examples)

