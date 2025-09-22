//
// Created by mikekibz on 9/22/25.
//

#ifndef SOCKETS_SERVER_H
#define SOCKETS_SERVER_H

#include "Core.h"
#include <unordered_map>
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <vector>

class IPV4Server {
    int acceptFd;
    std::unordered_map<int, ClientAddressInfo*> bufferFDMap; // client FD mapped into info

    bool bind(const uint16_t port)  {
        /*
         * Given a fd tell the kernel to associate with a given IP and Port.
         * reserves the port.
        */
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = INADDR_ANY;
        addr.sin_port = htons(port);

        acceptFd = socket(AF_INET, SOCK_STREAM, 0);
        if (acceptFd == -1) {
            perror("socket");
            return false;
        }

        if (::bind(acceptFd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == -1) {
            perror("bind");
            return false;
        }
        return true;
    }

    bool listen(const int backlog = 5) const {
        /*
         * Start listening for data on the binded port
         */
        if (::listen(acceptFd, backlog) == -1) {
            perror("listen");
            return false;
        }
        return true;
    }

    int accept() {
        sockaddr_storage clientAddr{};
        socklen_t addrLen = sizeof(clientAddr);
        const auto clientFD = ::accept(acceptFd, reinterpret_cast<sockaddr*>(&clientAddr), &addrLen);
        if (clientFD == -1) {
            perror("accept");
            return -1;
        }
        auto* info = new ClientAddressInfo();
        info->populateFromSockaddr(clientAddr);
        bufferFDMap[clientFD] = info;
        std::cout << "Accepted client " << info->ip << ":" << info->port << std::endl;
        return clientFD;
    }

    std::vector<char> receive(const int clientFD, size_t maxSize = 1024) {
        std::vector<char> buffer(maxSize);
        ssize_t bytesRead = ::recv(clientFD, buffer.data(), buffer.size(), 0);
        if (bytesRead <= 0) {
            if (bytesRead == 0) std::cout << "Client disconnected\n";
            else perror("recv");
            buffer.clear();
        }else {
            buffer.resize(bytesRead);
        }
        return buffer;
    }

    bool send(int clientFD, std::vector<char>& data) {
        ssize_t bytesSent = ::send(clientFD, data.data(), data.size(), 0);
        if (bytesSent == -1) {
            perror("send");
            return false;
        }
        return bytesSent == (ssize_t)data.size();
    }

    void closeClient(const int clientFD) {
        ::close(clientFD);
        bufferFDMap.erase(clientFD);
    }

    void closeServer() {
        for (auto& pair : bufferFDMap) {
            close(pair.first);
        }
        bufferFDMap.clear();

        if (acceptFd != -1) {
            ::close(acceptFd);
            acceptFd = -1;
        }

        std::cout << "Server closed." << std::endl;
    }

public:

    void start(uint16_t port) {
        if (!this->bind(port)) throw std::runtime_error("Bind failed");
        if (!this->listen()) throw std::runtime_error("Listen failed");

        std::cout << "Server started on port" << port << std::endl;
        while (true) {
            int clientFD = this->accept();
            if (clientFD == -1) continue;
            while (true) {
                auto data = this->receive(clientFD);
                if (data.empty()) break;

                std::string message(data.begin(), data.end());
                std::cout << "Received from client: " << message << std::endl;

                std::string response = "Server received: " + message;
                std::vector responseData(response.begin(), response.end());
                if (!send(clientFD, responseData)) break;
            }

            this->closeClient(clientFD);
        }

    }
    explicit IPV4Server(): acceptFd(-1){};

    ~IPV4Server() {
        this->closeServer();
    }
};
#endif //SOCKETS_SERVER_H