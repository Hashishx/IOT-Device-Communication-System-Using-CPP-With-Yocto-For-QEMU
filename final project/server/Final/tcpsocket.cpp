#include "tcpsocket.h"
#include <ws2tcpip.h>
#include <iostream>

TCPSocket::TCPSocket(int port)
    : port(port), listenSock(INVALID_SOCKET), clientSock(INVALID_SOCKET)
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
}

TCPSocket::~TCPSocket()
{
    shutdown();
    WSACleanup();
}

void TCPSocket::waitForConnect()
{
    connected = false;

    // forget an old client (if there was one)
    if (clientSock != INVALID_SOCKET) {
        closesocket(clientSock);
        clientSock = INVALID_SOCKET;
    }

    // create, bind and listen only the first time
    if (listenSock == INVALID_SOCKET) {
        listenSock = socket(AF_INET, SOCK_STREAM, 0);
        if (listenSock == INVALID_SOCKET) {
            std::cerr << "Socket creation failed!" << std::endl;
            return;
        }

        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(port);

        if (bind(listenSock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR ||
            listen(listenSock, 1) == SOCKET_ERROR) {
            std::cerr << "Bind/Listen failed! Error: " << WSAGetLastError() << std::endl;
            closesocket(listenSock);
            listenSock = INVALID_SOCKET;
            return;
        }
    }

    // wait here until a client connects
    clientSock = accept(listenSock, nullptr, nullptr);
    if (clientSock != INVALID_SOCKET) {
        connected = true;
    }
}

void TCPSocket::connect()
{
    // only the client side connects, the server just waits
    std::cout << "connect() is not used on the server side" << std::endl;
}

void TCPSocket::send(const std::string& message)
{
    std::string data = message + "\n";   // '\n' marks the end of a message
    int n = ::send(clientSock, data.c_str(), (int)data.size(), 0);
    if (n == SOCKET_ERROR) {
        connected = false;
    }
}

void TCPSocket::receive()
{
    // read one character at a time until we reach '\n'
    lastMessage = "";
    char c;
    while (true) {
        int n = recv(clientSock, &c, 1, 0);
        if (n <= 0) {            // 0 = client closed, <0 = error
            connected = false;
            return;
        }
        if (c == '\n') break;
        if (c != '\r') lastMessage += c;
    }
}

void TCPSocket::shutdown()
{
    if (clientSock != INVALID_SOCKET) {
        ::shutdown(clientSock, SD_BOTH);
        closesocket(clientSock);
        clientSock = INVALID_SOCKET;
    }
    if (listenSock != INVALID_SOCKET) {
        closesocket(listenSock);
        listenSock = INVALID_SOCKET;
    }
    connected = false;
}