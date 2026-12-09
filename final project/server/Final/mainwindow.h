#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "serverchannel.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_btnFacebook_clicked();

    void on_btnInstagram_clicked();

    void on_btnLinkedIn_clicked();

    void on_btnApplyThreshold_clicked();

    void onClientConnected();

    void onClientDisconnected();

    void onTemperatureReceived(int temperature);

    void onLogMessage(QString text);

private:
    void setLed(bool on);
    void updateLed();
    ServerChannel* server;
    int lastTemperature = 0;
    int currentThreshold = 0;

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
