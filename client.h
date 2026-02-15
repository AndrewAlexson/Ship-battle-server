#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QThread>
#include <QTcpSocket>
#include <QDebug>
#include <QByteArray>
#include <QDataStream>

class Client : public QObject
{
    Q_OBJECT
public:
    explicit Client(long long int handle,QObject *parent = nullptr);
    ~Client();
private:
    long long int socket_descriptor;
    QTcpSocket* socket;
    static int n_clienta;
    enum state{not_connected,connected,play,win,fail,wait};
    state my_state;
    void write_to_pole(QString,int,int);

public slots:
    void run();
    void slot_ReadyRead();
    void slot_Disconnected();
    void slot_by_server(QString,int,int,int);
signals:
    void signal_to_server(QString,int,int,int);
    void signal_finished();
    void signal_ByteArray_to_server(QByteArray);
};

#endif // CLIENT_H
