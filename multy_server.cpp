#include "multy_server.h"

Multy_Server::Multy_Server(int port, QObject *parent) :QTcpServer(parent),n_porta(port)
{
    n_clientov=0;
    flag_ready=0;

}

void Multy_Server::set_signal_to_okno(void (*func)(QString))
{
    signal_to_okno=func;
    if(!listen(QHostAddress::Any,n_porta)) signal_to_okno("Error!!! Server is not started");
    else signal_to_okno("Server is started on port № "+QString::number(n_porta));
}

void Multy_Server::incomingConnection(qintptr handle)
{
    Client* client=new Client(handle);
    QThread* thread=new QThread(this);
    connect(client,SIGNAL(signal_finished()),thread,SLOT(terminate()));
    connect(client,SIGNAL(signal_to_server(QString,int,int,int)),this,SLOT(slot_signal_from_client(QString,int,int,int)));
    connect(client,SIGNAL(signal_ByteArray_to_server(QByteArray)),this,SLOT(slot_ByteArray_from_client(QByteArray)));
    connect(thread,SIGNAL(started()),client,SLOT(run()));
    connect(this,SIGNAL(signal_to_client(QString,int,int,int)),client,SLOT(slot_by_server(QString,int,int,int)));
    client->moveToThread(thread);
    arr_clientov.push_back(client);
    thread_clientov.push_back(thread);
    thread->start();

    n_clientov++;
    if(n_clientov<3){
        ID_Clientov[n_clientov-1]=handle;
    }
}

void Multy_Server::slot_signal_from_client(QString s,int x,int y,int ID)
{
    if (s=="ready"){
        flag_ready++;
        if(flag_ready>1) emit signal_to_client(s,0,0,ID_Clientov[0]);
    }
    if(s=="hod_vraga"){
        if (ID==ID_Clientov[0]){
            emit signal_to_client(s,x,y,ID_Clientov[1]);
        }
        if (ID==ID_Clientov[1]){
            emit signal_to_client(s,x,y,ID_Clientov[0]);
        }
    }
    if(s=="mimo"||s=="ranil"||s=="ubil"||s=="fail"){
        if (ID==ID_Clientov[0]){
            emit signal_to_client(s,x,y,ID_Clientov[1]);
        }
        if (ID==ID_Clientov[1]){
            emit signal_to_client(s,x,y,ID_Clientov[0]);
        }
    }
    if(s=="reset"){
        if(flag_ready!=0) flag_ready=0;
    }

    signal_to_okno(s);
}

void Multy_Server::slot_ByteArray_from_client(QByteArray readData)
{
    QString s = QString(readData.toHex());
    signal_to_okno(s);
}
