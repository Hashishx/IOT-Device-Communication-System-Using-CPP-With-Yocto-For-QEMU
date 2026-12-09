#include "serverchannel.h"

ServerChannel::ServerChannel(Socket* socket, QObject* parent)
    : QThread(parent), Channel(socket), running(false), threshold(0)
{
}

ServerChannel::~ServerChannel()
{
    stop();
    delete channelSocket;
}

void ServerChannel::start()
{
    running = true;
    QThread::start();          // this makes run() execute in a new thread
}

void ServerChannel::stop()
{
    running = false;
    channelSocket->shutdown(); // wakes up accept()/recv() if they are waiting
    wait();                    // wait until run() has finished
}

void ServerChannel::send(const std::string& message)
{
    channelSocket->send(message);
}

void ServerChannel::receive()
{
    channelSocket->receive();
}

void ServerChannel::setThreshold(int value)
{
    threshold = value;
}

void ServerChannel::run()
{
    while (running) {
        emit logMessage("Waiting for a client...");
        channelSocket->waitForConnect();

        if (!channelSocket->isConnected()) {
            if (running) emit logMessage("Could not accept a client (is port 8080 busy?)");
            break;
        }
        emit clientConnected();

        int lastSentThreshold = -1;    // -1 = nothing sent yet

        while (running && channelSocket->isConnected()) {
            int wanted = threshold;

            if (wanted != lastSentThreshold) {
                // threshold changed -> tell the client
                send("set threshold");
                send(std::to_string(wanted));
                lastSentThreshold = wanted;
                emit logMessage(QString("Sent threshold: %1").arg(wanted));
            } else {
                // nothing changed -> ask for the temperature
                send("get temp");
                receive();
                if (channelSocket->isConnected()) {
                    QString text = QString::fromStdString(channelSocket->getMessage());
                    bool ok = false;
                    int temp = text.toInt(&ok);
                    if (ok) emit temperatureReceived(temp);
                    else    emit logMessage("Bad temperature from client: " + text);
                }
            }
            msleep(1000);              // wait 1 second
        }
        emit clientDisconnected();
    }
}