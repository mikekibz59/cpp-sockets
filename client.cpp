#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <string>
#include <vector>

int main() {

    const int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    if (connect(sock, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) == -1) {
        perror("connect");
        return 1;
    }

    const std::string message = "Hello server!! ";
    send(sock, message.c_str(), message.size(), 0);

    std::vector<char> buffer(1024);

    ssize_t bytesRead = recv(sock, buffer.data(), buffer.size(), 0);
    if (bytesRead >0) {
        const std::string response(buffer.begin(), buffer.begin() + bytesRead);
        std::cout << "Server response: " << response << std::endl;
    }

    close(sock);
    return 0;
}