#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpServer>
#include <QTcpSocket>
#include <QList>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

struct ClientData {
    int connectedClients;
    char message[64];
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void newConnection();
    void clientDisconnected();

private:
    Ui::MainWindow *ui;
    QTcpServer *server;
    QList<QTcpSocket*> clients;
    void sendDataToAll();
};
#endif
