#include "ChatProtocol.h"

#include <QDataStream>

ChatProtocol::ChatProtocol() {}

QByteArray ChatProtocol::textMessage(QString message)
{
    return getData(Text,message);
}

QByteArray ChatProtocol::isTypingMessage()
{
    return getData(IsTyping,"");
}

QByteArray ChatProtocol::setNameMessage(QString name)
{
    return getData(SetName,name);
}

QByteArray ChatProtocol::setStatusMessage(Status status)
{
   QByteArray ba;
   QDataStream out(&ba,QIODevice::WriteOnly);
   out.setVersion(QDataStream::Qt_5_0);
   out<<NewStatus<<status;
   return  ba;
}

void ChatProtocol::loadData(QByteArray data)
{
    QDataStream in(&data,QIODevice::ReadOnly);
    in.setVersion(QDataStream::Qt_5_0);
    in >>_type;
    switch (_type) {
    case Text:
        in >>_message;
        break;
    case SetName:
        in >> _name;
        break;
    case NewStatus:
        in >> _status;
        break;
    default:
        break;
    }
}

QByteArray ChatProtocol::getData(ChatProtocol::MessageType type, QString data)
{
    QByteArray ba;
    QDataStream out(&ba,QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_5_0);
    out<<type<<data;
    return ba;

}

ChatProtocol::Status ChatProtocol::getStatus() const
{
    return _status;
}

QString ChatProtocol::getMessage() const
{
    return _message;
}

QString ChatProtocol::getName() const
{
    return _name;
}


ChatProtocol::MessageType ChatProtocol::getType() const
{
    return _type;
}


