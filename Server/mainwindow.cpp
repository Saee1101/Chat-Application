#include "ClientChatWidget.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setupServer();

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::newClietConnected(QTcpSocket *client)
{
    auto id=client->property("id").toInt();
    ui->lstClients->addItem(QString("New Client added: %1").arg(id));
    auto chatWidget=new ClientChatWidget(client,ui->tbClientChat);
    ui->tbClientChat->addTab(chatWidget,QString("client(%1)").arg(id));
    connect(chatWidget,&ClientChatWidget::isTyping,[this](QString name){
        this->statusBar()->showMessage(name,750);
    });
    connect(chatWidget,&ClientChatWidget::clientNameChaned,this,&MainWindow::setClientName);
    connect(chatWidget,&ClientChatWidget::statusChanged,this,&MainWindow::setClientStatus);

}

void MainWindow::clietDisconnected(QTcpSocket *client)
{
    auto id=client->property("id").toInt();
    ui->lstClients->addItem(QString(" Client Disconnected: %1").arg(id));
}

void MainWindow::setClientName(QString name)
{
    auto widget=qobject_cast<QWidget *> (sender());
    auto index=ui->tbClientChat->indexOf(widget);
    ui->tbClientChat->setTabText(index,name);
}

void MainWindow::setClientStatus(ChatProtocol::Status status)
{
    auto widget=qobject_cast<QWidget *> (sender());
    auto index=ui->tbClientChat->indexOf(widget);
    QString iconName=":/icon/";
    switch (status) {
    case ChatProtocol::Available :
        iconName.append("available.png");
        break;
    case ChatProtocol::Away :
        iconName.append("away.png");
        break;
    case ChatProtocol::Busy :
        iconName.append("busy.png");
        break;
    default:
        iconName="";
        break;
    }
    auto icon=QIcon(iconName);
    ui->tbClientChat->setTabIcon(index,icon);
}

void MainWindow::setupServer()
{
    _server=new ServerManager();
    connect(_server,&ServerManager::newClientConnected,this,&MainWindow::newClietConnected);
    connect(_server,&ServerManager::clientDisconnected,this,&MainWindow::clietDisconnected);


}
