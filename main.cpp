//
// Created by mikekibz on 9/22/25.
//
#include "Server.h"

int main() {

    try {
        IPV4Server server{};
        server.start(8080); // binds, listens, accepts clients
    }catch (const std::exception& e) {
        std::cerr << "Server error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}