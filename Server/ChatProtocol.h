#ifndef CHATPROTOCOL_H
#define CHATPROTOCOL_H

#include <QByteArray>
#include <QString>


class ChatProtocol
{
public:
    enum MessageType{
      Text,
        File,
        IsTyping,
        SetName,
        NewStatus
    };
    enum Status
    {
        None,
        Available,
        Away,
        Busy
    };

    ChatProtocol();
     QByteArray textMessage(QString message);
     QByteArray isTypingMessage();
     QByteArray setNameMessage(QString name);
     QByteArray setStatusMessage(Status status);

     void loadData(QByteArray data);

     MessageType getType() const;

     QString getName() const;

     QString getMessage() const;

     Status getStatus() const;

private:
     QByteArray getData(MessageType type,QString data);
   MessageType _type;
   QString _name;
   QString _message;
   Status _status;

};

#endif // CHATPROTOCOL_H
