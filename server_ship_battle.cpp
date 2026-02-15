#include "server_ship_battle.h"
#include "ui_server_ship_battle.h"


Server_Ship_Battle::Server_Ship_Battle(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Server_Ship_Battle)
{
    text_okna= new QTextEdit();
    QFont font=text_okna->font();
    font.setPixelSize(20);
    text_okna->setFont(font);
    ui->setupUi(this);
    setFixedSize(this->size());
    text_okna->setReadOnly(true);
    ui->gridLayout->addWidget(text_okna);
    ui->lineEdit->setText("777");
    ui->lineEdit->setValidator(new QIntValidator(0,7000,this));
    server=nullptr;

}

Server_Ship_Battle::~Server_Ship_Battle()
{
    delete ui;
}

void Server_Ship_Battle::on_pushButton_clicked()
{
    if(server==nullptr){
    server=new  Multy_Server(ui->lineEdit->text().toInt(),this);
    server->set_signal_to_okno(read_server);
    }
}

void Server_Ship_Battle::read_server(QString s)
{
    text_okna->append(s);
}

QTextEdit* Server_Ship_Battle::text_okna;
