//
// Created by mikekibz on 9/22/25.
//

#ifndef SOCKETS_CORE_H
#define SOCKETS_CORE_H

#include <string>
#include <netinet/in.h> //sockaddr_in, sockaddr_in6
#include <arpa/inet.h> // inet_ntop

struct ClientAddressInfo {
    std::string ip; // Client IP address  as string
    uint16_t port; // Client port
    sockaddr_storage addr; //Raw address structure
    socklen_t addrLen; // Length of the address structure

    explicit ClientAddressInfo(): port(0), addr({}), addrLen(0){};

    void populateFromSockaddr(sockaddr_storage& clientAddress) {
        addr = clientAddress;
        addrLen = sizeof(clientAddress);

        char ipBuffer[INET6_ADDRSTRLEN] = {0};
        if (clientAddress.ss_family == AF_INET) {
            const auto ipv4Address = reinterpret_cast<sockaddr_in*>(&clientAddress);
            inet_ntop(AF_INET, &ipv4Address->sin_addr, ipBuffer, sizeof(ipBuffer));
            port = ntohs(ipv4Address->sin_port);
        }else if (clientAddress.ss_family == AF_INET6) {
            const auto ipv6Address = reinterpret_cast<sockaddr_in6*>(&clientAddress);
            inet_ntop(AF_INET6, &ipv6Address->sin6_addr, ipBuffer, sizeof(ipBuffer));
            port = ntohs(ipv6Address->sin6_port);
        }
        ip = ipBuffer;
    }
};
#endif //SOCKETS_CORE_H