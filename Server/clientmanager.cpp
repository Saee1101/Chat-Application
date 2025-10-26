#include "clientmanager.h"

ClientManager::ClientManager(QHostAddress ip, ushort port, QObject *parent)
    : QObject{parent},
    _ip(ip),
    _port(port)
{
 _socket=new QTcpSocket(this);
    setupClient();
}

ClientManager::ClientManager(QTcpSocket *client, QObject *parent)
    : QObject{parent},
    _socket(client)
{
    setupClient();
}

void ClientManager::connectToServer()
{
    _socket->connectToHost(_ip,_port);
}

void ClientManager::sendMessage(QString message)
{
    _socket->write(_protocol.textMessage(message));
}

void ClientManager::sendName(QString name)
{
    _socket->write(_protocol.setNameMessage(name));
}

void ClientManager::sendStatus(ChatProtocol::Status status)
{
    _socket->write(_protocol.setStatusMessage(status));
}

QString ClientManager::name() const
{
    auto id=_socket->property("id").toUInt();
    auto name=_protocol.getName().length() > 0 ? _protocol.getName() : QString("Client (%1)").arg(id);
    return name;

}

void ClientManager::sendInTypin()
{
    _socket->write(_protocol.isTypingMessage());
}

void ClientManager::readyRead()
{
    auto data=_socket->readAll();
    _protocol.loadData(data);
//    emit dataReceived(data);
    switch (_protocol.getType()) {
    case ChatProtocol::Text:
        emit textMessageReceived(_protocol.getMessage());

        break;
    case ChatProtocol::SetName :
        emit nameChanged(_protocol.getName());

        break;
    case ChatProtocol::IsTyping:
        emit isTyping();
        break;
    case ChatProtocol::NewStatus:
        emit statusChanged(_protocol.getStatus());
        break;
    default:
        break;
    }
}

void ClientManager::setupClient()
{


    connect(_socket,&QTcpSocket::connected,this,&ClientManager::connected);
    connect(_socket,&QTcpSocket::disconnected,this,&ClientManager::disconnected);
    connect(_socket,&QTcpSocket::readyRead,this,&ClientManager::readyRead);

}
