#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "clientmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionConnects_triggered();

    void on_btnSend_clicked();

    void dataReceived(QString data);

    void on_lnClinetName_editingFinished();

    void on_cmbStatus_currentIndexChanged(int index);

//    void on_lnmessage_textChanged(const QString &arg1);
    void onTyping();

private:
    Ui::MainWindow *ui;
    ClientManager *_client;
};
#endif // MAINWINDOW_H
