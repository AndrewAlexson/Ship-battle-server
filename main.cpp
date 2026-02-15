#include "server_ship_battle.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QFile file("://Style.css");
    file.open(QFile::ReadOnly);
    QString strCSS = file.readAll();
    a.setStyleSheet(strCSS);

    Server_Ship_Battle w;
    w.show();

    return a.exec();
}
