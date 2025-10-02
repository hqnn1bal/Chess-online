cmake_minimum_required(VERSION 3.10)
project(Chess-Client)

set(CMAKE_CXX_STANDARD 17)

find_package(Boost 1.70 REQUIRED COMPONENTS system)

add_executable(Chess-Client main.cpp)
target_link_libraries(Chess-Client PUBLIC Boost::system)