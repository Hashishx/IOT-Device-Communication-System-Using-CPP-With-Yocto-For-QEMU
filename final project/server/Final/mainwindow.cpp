#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QDesktopServices>
#include <QUrl>
#include "tcpsocket.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->progressBar->setValue(0);
    setLed(false);

    currentThreshold = ui->spinThreshold->value();
    ui->lblCurrentThreshold->setText(
        QString("Current threshold: %1 °C").arg(currentThreshold));

    server = new ServerChannel(new TCPSocket(8080), this);
    server->setThreshold(currentThreshold);

    connect(server, &ServerChannel::clientConnected,    this, &MainWindow::onClientConnected);
    connect(server, &ServerChannel::clientDisconnected, this, &MainWindow::onClientDisconnected);
    connect(server, &ServerChannel::temperatureReceived, this, &MainWindow::onTemperatureReceived);
    connect(server, &ServerChannel::logMessage,         this, &MainWindow::onLogMessage);

    server->start();

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setLed(bool on)
{
    if (on) {
        ui->ledLabel->setStyleSheet("background-color: red; border-radius: 15px;");
        ui->ledTextLabel->setText("LED Status: ON");
    } else {
        ui->ledLabel->setStyleSheet("background-color: gray; border-radius: 15px;");
        ui->ledTextLabel->setText("LED Status: OFF");
    }
}

void MainWindow::on_btnFacebook_clicked()
{
    QDesktopServices::openUrl(QUrl("https://www.facebook.com/edgesfortraining"));
}


void MainWindow::on_btnInstagram_clicked()
{
    QDesktopServices::openUrl(QUrl("https://www.instagram.com/edgesfortraining"));
}

void MainWindow::on_btnLinkedIn_clicked()
{
    QDesktopServices::openUrl(QUrl("https://www.linkedin.com/company/edgesfortraining"));
}

void MainWindow::on_btnApplyThreshold_clicked()
{
    currentThreshold = ui->spinThreshold->value();
    ui->lblCurrentThreshold->setText(
        QString("Current threshold: %1 °C").arg(currentThreshold));
    server->setThreshold(currentThreshold);
    updateLed();
}

void MainWindow::onClientConnected()
{
    ui->statusLabel->setText("Client connected");
}

void MainWindow::onClientDisconnected()
{
    ui->statusLabel->setText("Client disconnected");
}

void MainWindow::onTemperatureReceived(int temperature)
{
    lastTemperature = temperature;
    ui->progressBar->setValue(qBound(0, temperature, 100));  // the LCD follows by itself
    updateLed();
}

void MainWindow::onLogMessage(QString text)
{
    ui->statusLabel->setText(text);
}

void MainWindow::updateLed()
{
    setLed(lastTemperature >= currentThreshold);   // ON when temp reaches the threshold
}

