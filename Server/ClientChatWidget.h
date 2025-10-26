#ifndef CLIENTCHATWIDGET_H
#define CLIENTCHATWIDGET_H

#include <QTcpSocket>
#include <QWidget>
#include "clientmanager.h"

namespace Ui {
class ClientChatWidget;
}

class ClientChatWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ClientChatWidget(QTcpSocket  *client,QWidget *parent = nullptr);
    ~ClientChatWidget();
private slots:
//    void dataReceived();
    void clientDisconnected();
    void on_btnSend_clicked();
    void textMessageReceived(QString message);
    void onTyping();
    const QString name()const;


signals :
    void clientNameChaned(QString name);
    void isTyping(QString message);
    void statusChanged(ChatProtocol::Status);


private:
    Ui::ClientChatWidget *ui;
//    QTcpSocket *_client;
    ClientManager *_client;



};

#endif // CLIENTCHATWIDGET_H
