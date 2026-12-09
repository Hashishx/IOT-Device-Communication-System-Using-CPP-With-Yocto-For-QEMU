#ifndef SERVERCHANNEL_H
#define SERVERCHANNEL_H

#include <QThread>
#include <QString>
#include <atomic>
#include "channel.h"

class ServerChannel : public QThread, public Channel   // QThread must be listed first
{
    Q_OBJECT

public:
    ServerChannel(Socket* socket, QObject* parent = nullptr);
    ~ServerChannel();

    void start() override;     // starts the thread
    void stop() override;
    void send(const std::string& message) override;
    void receive() override;

    void setThreshold(int value);   // called from the GUI

signals:
    void clientConnected();
    void clientDisconnected();
    void temperatureReceived(int temperature);
    void logMessage(QString text);

protected:
    void run() override;       // the thread's loop

private:
    std::atomic<bool> running;
    std::atomic<int> threshold;
};

#endif