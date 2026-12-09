#ifndef TCPSOCKET_H
#define TCPSOCKET_H

#include <winsock2.h>
#include "socket.h"

class TCPSocket : public Socket
{
private:
    int port;
    SOCKET listenSock;   // the "door" that waits for clients
    SOCKET clientSock;   // the connection with one client

public:
    TCPSocket(int port);
    ~TCPSocket();

    void waitForConnect() override;
    void connect() override;
    void send(const std::string& message) override;
    void receive() override;
    void shutdown() override;
};

#endif // TCPSOCKET_H
