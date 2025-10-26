#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDataStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    server = new QTcpServer(this);
    connect(server, &QTcpServer::newConnection, this, &MainWindow::newConnection);

    if(server->listen(QHostAddress::Any, 12345)) {
        ui->statusbar->showMessage("Server started on port 12345");
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::newConnection()
{
    QTcpSocket *client = server->nextPendingConnection();
    clients.append(client);

    connect(client, &QTcpSocket::disconnected, this, &MainWindow::clientDisconnected);

    ui->statusbar->showMessage(QString("Clients connected: %1").arg(clients.size()));

    sendDataToAll();
}

void MainWindow::clientDisconnected()
{
    QTcpSocket *client = qobject_cast<QTcpSocket*>(sender());
    clients.removeOne(client);
    client->deleteLater();

    ui->statusbar->showMessage(QString("Clients connected: %1").arg(clients.size()));

    sendDataToAll();
}

void MainWindow::sendDataToAll()
{
    ClientData data;
    data.connectedClients = clients.size();
    strcpy(data.message, "Hello from server");

    QByteArray block;
    QDataStream out(&block, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_5_15);
    out.writeRawData((char*)&data, sizeof(ClientData));

    for(QTcpSocket *client : clients) {
        client->write(block);
    }
}
