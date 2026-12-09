#ifndef SOCKET_H
#define SOCKET_H

#include <string>

class Socket
{
protected:
    std::string lastMessage;   // filled by receive()
    bool connected = false;

public:
    virtual ~Socket() {}

    virtual void waitForConnect() = 0;
    virtual void connect() = 0;
    virtual void send(const std::string& message) = 0;
    virtual void receive() = 0;
    virtual void shutdown() = 0;

    std::string getMessage() const { return lastMessage; }
    bool isConnected() const { return connected; }
};

#endif // SOCKET_H
