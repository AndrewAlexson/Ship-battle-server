#ifndef SERVER_SHIP_BATTLE_H
#define SERVER_SHIP_BATTLE_H

#include <QWidget>
#include <QValidator>
#include <QDebug>
#include <multy_server.h>
#include <QTextEdit>
#include <QFont>
#include <QFile>

namespace Ui {
class Server_Ship_Battle;
}

class Server_Ship_Battle : public QWidget
{
    Q_OBJECT

public:
    explicit Server_Ship_Battle(QWidget *parent = nullptr);
    ~Server_Ship_Battle();


private slots:
    void on_pushButton_clicked();

private:
    Ui::Server_Ship_Battle *ui;
    Multy_Server* server;
    static void read_server(QString s);
    static QTextEdit* text_okna;

};

#endif // SERVER_SHIP_BATTLE_H
