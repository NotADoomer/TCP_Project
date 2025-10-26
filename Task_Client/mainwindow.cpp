#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDataStream>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    label = new QLabel("Connecting...", this);
    label->setStyleSheet("font-size: 16px; padding: 20px;");
    setCentralWidget(label);

    socket = new QTcpSocket(this);
    connect(socket, &QTcpSocket::connected, this, &MainWindow::connected);
    connect(socket, &QTcpSocket::readyRead, this, &MainWindow::readData);

    socket->connectToHost("127.0.0.1", 12345);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::connected()
{
    label->setText("Connected to server");
}

void MainWindow::readData()
{
    if(socket->bytesAvailable() >= (int)sizeof(ClientData)) {
        ClientData data;
        socket->read((char*)&data, sizeof(ClientData));

        QString text = QString("Connected Clients: %1\nMessage: %2")
                           .arg(data.connectedClients)
                           .arg(data.message);
        label->setText(text);
    }
}
