cmake_minimum_required(VERSION 3.14)
project(my_project)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(Boost 1.87) 
include_directories( ${Boost_INCLUDE_DIR} )



add_library(Cli Command.cpp
                Context.cpp
                Connection.cpp
                Shell.cpp)


target_include_directories(
    Cli
    PUBLIC ../../include/cli
)

add_executable(CliMain Main.cpp)

target_include_directories(
    CliMain
    PUBLIC ../../include/cli
)

target_link_libraries(CliMain PUBLIC Cli)
