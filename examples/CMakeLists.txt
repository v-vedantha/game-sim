cmake_minimum_required(VERSION 3.14)
project(my_project)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(
  BestMoveExample
  best_move_example.cpp
)

target_link_libraries(
  BestMoveExample
  PUBLIC PokerLib
)

target_include_directories(
  BestMoveExample
  PUBLIC ../include/game
)