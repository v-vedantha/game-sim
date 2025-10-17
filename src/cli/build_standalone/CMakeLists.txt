cmake_minimum_required(VERSION 3.14)
project(poker_cli)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost 1.83)
include_directories(${Boost_INCLUDE_DIR})

# Create the CLI executable
add_executable(poker_cli 
    cli_main.cpp
    Command.cpp
    Context.cpp
    Connection.cpp
    Shell.cpp
    UIDisplay.cpp
)

target_include_directories(poker_cli
    PRIVATE ./include/cli
    PRIVATE ./include
    PRIVATE ${Boost_INCLUDE_DIRS}
)

if(Boost_FOUND)
    target_link_libraries(poker_cli PRIVATE ${Boost_LIBRARIES})
endif()