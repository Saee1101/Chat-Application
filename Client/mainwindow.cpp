#include "ChatItemWidget.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionConnects_triggered()
{
    _client=new ClientManager();
    connect(_client,&ClientManager::connected,[this](){
        ui->centralwidget->setEnabled(true);
    });
    connect(_client,&ClientManager::disconnected,[this](){
        ui->centralwidget->setEnabled(false);
    });
    //    connect(_client,&ClientManager::dataReceived,this,&MainWindow::dataReceived);
    //    _client->connectToServer();
    connect(_client,&ClientManager::textMessageReceived,this,&MainWindow::dataReceived);
    connect(_client,&ClientManager::isTyping,this,&MainWindow::onTyping);
    connect(ui->lnmessage,&QLineEdit::textChanged,_client,&ClientManager::sendInTypin);

    _client->connectToServer();

}


void MainWindow::on_btnSend_clicked()
{
    auto message=ui->lnmessage->text().trimmed();
    _client->sendMessage(message);
    // ui->lstMessages->addItem(message);
    ui->lnmessage->setText("");
    ui->lnmessage->setFocus();

    auto chatwidget=new ChatItemWidget();
    chatwidget->setMessage(message,true);
    auto listWidgetItem=new QListWidgetItem();
    listWidgetItem->setSizeHint(QSize(0,65));
    ui->lstMessages->addItem(listWidgetItem);
    ui->lstMessages->setItemWidget(listWidgetItem,chatwidget);
}

void MainWindow::dataReceived(QString data)
{
    // ui->lstMessages->addItem(data);
    auto chatwidget=new ChatItemWidget();
    chatwidget->setMessage(data);
    auto listWidgetItem=new QListWidgetItem();
    listWidgetItem->setSizeHint(QSize(0,65));
    ui->lstMessages->addItem(listWidgetItem);
    listWidgetItem->setBackground(QColor(167,255,237));
    ui->lstMessages->setItemWidget(listWidgetItem,chatwidget);
}




void MainWindow::on_lnClinetName_editingFinished()
{
    _client->sendName(ui->lnClinetName->text().trimmed());
}

void MainWindow::on_cmbStatus_currentIndexChanged(int index)
{
    auto status=(ChatProtocol::Status)index;
    _client->sendStatus(status);
}

void MainWindow::onTyping()
{
    statusBar()->showMessage("Server is typing",75);
}

//void MainWindow::on_lnmessage_textChanged(const QString &arg1)
//{

//}
