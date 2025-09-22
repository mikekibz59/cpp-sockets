cmake_minimum_required(VERSION 4.0)
project(sockets)

set(CMAKE_CXX_STANDARD 20)

add_executable(server
        main.cpp
        Server.h
        Core.h
        )

add_executable(client
        client.cpp
        Core.h
)

add_custom_target(sockets ALL DEPENDS server client)