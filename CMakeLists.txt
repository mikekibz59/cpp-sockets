cmake_minimum_required(VERSION 4.0)
project(sockets)

set(CMAKE_CXX_STANDARD 20)

add_executable(sockets main.cpp
        Client.h
        Server.h
        Core.h)
