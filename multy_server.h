#ifndef MULTY_SERVER_H
#define MULTY_SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QDebug>
#include <QTimer>
#include <QVector>
#include "client.h"


class Multy_Server : public QTcpServer
{
    Q_OBJECT
public:
    explicit Multy_Server(int port,QObject *parent = nullptr);
    void set_signal_to_okno(void (*func) (QString s));

private:
    int n_clientov;
    int n_porta;
    int flag_ready;
    void (*signal_to_okno)(QString s);
    QVector<Client*> arr_clientov;
    QVector<QThread*> thread_clientov;
    int ID_Clientov[2];

    // QTcpServer interface
protected:
    virtual void incomingConnection(qintptr handle);
public slots:
    void slot_signal_from_client(QString,int,int,int);
    void slot_ByteArray_from_client(QByteArray readData);
signals:
    void signal_to_client(QString,int,int,int);
};

#endif // MULTY_SERVER_H
