#include "ClientChatWidget.h"
#include "ui_ClientChatWidget.h"

ClientChatWidget::ClientChatWidget(QTcpSocket *client,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ClientChatWidget)
    //    _client(client)
{
    ui->setupUi(this);
    _client=new ClientManager(client,this);
    //    connect(_client, &QTcpSocket::readyRead,this,&ClientChatWidget::dataReceived);
    //    connect(_client, &QTcpSocket::disconnected,this,&ClientChatWidget::clientDisconnected);
    connect(_client, &ClientManager::disconnected,this,&ClientChatWidget::clientDisconnected);
    connect(_client, &ClientManager::textMessageReceived,this,&ClientChatWidget::textMessageReceived);
    connect(_client, &ClientManager::isTyping,this,&ClientChatWidget::onTyping);
    connect(_client, &ClientManager::nameChanged,this,&ClientChatWidget::clientNameChaned);
    connect(_client, &ClientManager::statusChanged,this,&ClientChatWidget::statusChanged);
    connect(ui->lnMessage,&QLineEdit::textChanged,_client,&ClientManager::sendInTypin);

}




ClientChatWidget::~ClientChatWidget()
{
    delete ui;
}

//void ClientChatWidget::dataReceived()
//{
//    auto data=_client->readAll();
//    ui->lstMessages->addItem(data);
//}

void ClientChatWidget::clientDisconnected()
{
    ui->wdgSengMessage->setEnabled(false);
}

void ClientChatWidget::on_btnSend_clicked()
{
    //    _client->write(ui->lnMessage->text().trimmed().toUtf8());
    //    ui->lnMessage->setText("");
    auto message=ui->lnMessage->text().trimmed();
    _client->sendMessage(message);
    ui->lstMessages->addItem(message);
    ui->lnMessage->setText("");
}

void ClientChatWidget::textMessageReceived(QString message)
{
    ui->lstMessages->addItem(message);
}

void ClientChatWidget::onTyping()
{
    emit isTyping(QString("%1 is typing...").arg(name()) );
}

const QString ClientChatWidget::name() const
{
    return  _client->name();
}

