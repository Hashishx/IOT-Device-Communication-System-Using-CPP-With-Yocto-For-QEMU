#include <iostream>
#include <string>
#include <cstdlib>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

// =====================================================================
//  1) Abstract class: Socket
// =====================================================================
class Socket
{
protected:
    std::string lastMessage;    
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

// =====================================================================
//  2) TCPSocket
// =====================================================================
class TCPSocket : public Socket
{
private:
    std::string serverIp;
    int port;
    int sockFd;               

public:
    TCPSocket(const std::string& ip, int port);
    ~TCPSocket();

    void waitForConnect() override;
    void connect() override;
    void send(const std::string& message) override;
    void receive() override;
    void shutdown() override;
};

TCPSocket::TCPSocket(const std::string& ip, int port)
    : serverIp(ip), port(port), sockFd(-1)
{
}

TCPSocket::~TCPSocket()
{
    shutdown();
}

void TCPSocket::waitForConnect()
{
    std::cout << "waitForConnect() is only used on the server side" << std::endl;
}

void TCPSocket::connect()
{
    connected = false;

    sockFd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockFd < 0) {
        std::cerr << "Socket creation failed!" << std::endl;
        return;
    }

    sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, serverIp.c_str(), &serv_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address!" << std::endl;
        close(sockFd);
        sockFd = -1;
        return;
    }

    // "::" means: the system function, not my own member with the same name
    if (::connect(sockFd, (sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cerr << "Connection failed!" << std::endl;
        close(sockFd);
        sockFd = -1;
        return;
    }

    connected = true;
}

void TCPSocket::send(const std::string& message)
{
    std::string data = message + "\n";      
    int n = ::send(sockFd, data.c_str(), data.size(), MSG_NOSIGNAL);
    if (n < 0) {
        connected = false;
    }
}

void TCPSocket::receive()
{
    
    lastMessage = "";
    char c;
    while (true) {
        int n = recv(sockFd, &c, 1, 0);
        if (n <= 0) {                
            connected = false;
            return;
        }
        if (c == '\n') break;
        if (c != '\r') lastMessage += c;
    }
}

void TCPSocket::shutdown()
{
    if (sockFd != -1) {
        ::shutdown(sockFd, SHUT_RDWR);
        close(sockFd);
        sockFd = -1;
    }
    connected = false;
}

// =====================================================================
//  3) Abstract class: Channel
// =====================================================================
class Channel
{
protected:
    Socket* channelSocket;

public:
    Channel(Socket* socket) : channelSocket(socket) {}
    virtual ~Channel() {}

    virtual void start() = 0;
    virtual void stop() = 0;
    virtual void send(const std::string& message) = 0;
    virtual void receive() = 0;
};

// =====================================================================
//  4) ClientChannel
// =====================================================================
class ClientChannel : public Channel
{
private:
    bool running;
    int threshold;
    int lastTemperature;

    void handleSetThreshold();
    void handleGetTemp();
    void updateLed();

public:
    ClientChannel(Socket* socket);
    ~ClientChannel();

    void start() override;
    void stop() override;
    void send(const std::string& message) override;
    void receive() override;
};

ClientChannel::ClientChannel(Socket* socket)
    : Channel(socket), running(false), threshold(0), lastTemperature(0)
{
}

ClientChannel::~ClientChannel()
{
    stop();
    delete channelSocket;
}

void ClientChannel::start()
{
    std::cout << "Attempting to connect to server..." << std::endl;
    channelSocket->connect();

    if (!channelSocket->isConnected()) {
        std::cout << "Could not connect to the server." << std::endl;
        return;
    }
    std::cout << "Connected. Awaiting threshold setting..." << std::endl;

    running = true;
    while (running && channelSocket->isConnected()) {
        receive();                                   
        if (!channelSocket->isConnected()) break;

        std::string command = channelSocket->getMessage();

        if (command == "set threshold") {
            handleSetThreshold();
        } else if (command == "get temp") {
            handleGetTemp();
        } else {
            std::cout << "Unknown command: " << command << std::endl;
        }
    }

    std::cout << "Disconnected from server." << std::endl;
}

void ClientChannel::stop()
{
    running = false;
    channelSocket->shutdown();
}

void ClientChannel::send(const std::string& message)
{
    channelSocket->send(message);
}

void ClientChannel::receive()
{
    channelSocket->receive();
}

void ClientChannel::handleSetThreshold()
{
    std::cout << "Received command: set threshold" << std::endl;

    receive();                                    
    if (!channelSocket->isConnected()) return;

    threshold = std::atoi(channelSocket->getMessage().c_str());
    std::cout << "Received new threshold: " << threshold << "C" << std::endl;
    updateLed();
}

void ClientChannel::handleGetTemp()
{
    std::cout << "Received command: get temp" << std::endl;
    std::cout << "Enter temperature: ";

    int temp;
    while (!(std::cin >> temp)) {
        if (std::cin.eof()) {                     
            running = false;
            return;
        }
        std::cin.clear();                          
        std::cin.ignore(1000, '\n');                 
        std::cout << "Please enter a number: ";
    }

    lastTemperature = temp;
    std::cout << "Sending temperature: " << temp << "C" << std::endl;
    send(std::to_string(temp));
    updateLed();
}

void ClientChannel::updateLed()
{
    if (lastTemperature >= threshold) {
        std::cout << "LED Status: ON" << std::endl;
    } else {
        std::cout << "LED Status: OFF" << std::endl;
    }
}

// =====================================================================
//  5) main
// =====================================================================
int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <server-ip>" << std::endl;
        return 1;
    }

    ClientChannel client(new TCPSocket(argv[1], 8080));
    client.start();

    return 0;
}
