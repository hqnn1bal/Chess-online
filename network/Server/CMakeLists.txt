cmake_minimum_required(VERSION 3.10)
project(Ñhess-Server)

set(CMAKE_CXX_STANDARD 17)

find_package(Boost 1.70 REQUIRED COMPONENTS system)

add_executable(Chess-Server main.cpp Server.cpp Session.cpp)

target_link_libraries(Chess-Server PUBLIC chess-online)
target_link_libraries(Chess-Server PUBLIC Boost::system)

set_target_properties(Chess-Server PROPERTIES
    VS_DEBUGGER_COMMAND_ARGUMENTS "--port 5555"
)