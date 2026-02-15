#include "client.h"

Client::Client(long long handle, QObject *parent): QObject (parent), socket_descriptor(handle)
{
    my_state=not_connected;
}

Client::~Client()
{
    delete socket;
}

void Client::write_to_pole(QString s, int x, int y)
{
    qDebug()<<"send_to_pole "<<s<<x<<y;

        QByteArray arrBlock;
        QDataStream out(&arrBlock, QIODevice::WriteOnly);
        out.setVersion(QDataStream::Qt_5_6);
        out<<s<<x<<y;
        socket->write(arrBlock);
}

void Client::run()
{
    if(my_state==not_connected){
    n_clienta++;
    qDebug()<<"Clien Run!!!";
    socket=new QTcpSocket();
    socket->setSocketDescriptor(socket_descriptor);
    connect(socket,SIGNAL(readyRead()),this,SLOT(slot_ReadyRead()),Qt::DirectConnection);
    connect(socket,SIGNAL(disconnected()),this,SLOT(slot_Disconnected()),Qt::DirectConnection);

    if(n_clienta>2){
        socket->write("Error!!! No place");
        socket->disconnectFromHost();
    }
    my_state=connected;

    emit signal_to_server("Client № "+QString::number(socket_descriptor)+ " connected!!!",0,0,0);
    }

}

void Client::slot_ReadyRead()
{
    QByteArray readData = socket->readAll();
    signal_ByteArray_to_server(readData);
    int x,y;
    QString s;
    QDataStream in(socket);
    in.setVersion(QDataStream::Qt_5_6);
    in>>s>>x>>y;
    qDebug()<<"pole_send "<<s<<x<<y;

    if(s=="ready"){
        my_state=wait;
        emit signal_to_server("ready",0,0,0);
        return;
    }
    if(s=="hod"){
        my_state=play;
        emit signal_to_server("hod_vraga",x,y,socket_descriptor);
        return;
    }
    if(s=="mimo"||s=="ranil"||s=="ubil"||s=="fail"){
        emit signal_to_server(s,x,y,socket_descriptor);
        return;
    }
    if(s=="reset"){
        my_state==connected;
        emit signal_to_server(s,x,y,socket_descriptor);
        return;
    }
}

void Client::slot_Disconnected()
{
    n_clienta--;
    emit signal_to_server("Client № "+QString::number(socket_descriptor)+ " disconnected!!!",0,0,0);
    socket->close();
    emit signal_finished();
}

void Client::slot_by_server(QString s,int x,int y,int ID)
{
    qDebug()<<"Server send "<<s<<" "<<x<<y<<" "<<ID;
    if(s=="ready"&&ID==socket_descriptor){
        write_to_pole(s,0,0);
        emit signal_to_server("Client № "+QString::number(socket_descriptor)+" play_game",0,0,0);
    }
    if(s=="hod_vraga"&&ID==socket_descriptor){
        write_to_pole(s,x,y);
    }
    if((s=="mimo"||s=="ranil"||s=="ubil"||s=="fail")&&ID==socket_descriptor){
        write_to_pole(s,x,y);
    }
}

int Client::n_clienta;
