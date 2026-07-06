#include "startpage.h"
#include "ui_startpage.h"
#include<mainwindow.h>

Startpage::Startpage(QWidget *parent,MainWindow*pptr)
    : QLabel(parent)
    , ui(new Ui::Startpage)
{
    parentptr=pptr;
    ui->setupUi(this);
    pix=new QPixmap;
    pix->load(":/start.png");
    startbtn=new QPushButton("开始你的旅程",this);
    connect(startbtn,&QPushButton::clicked,[=](){
        pptr->entermap();
    });
}
void Startpage::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawPixmap(0,0,this->width(),this->height(), *pix);
    startbtn->resize(this->width()*0.11,this->height()*0.1);
    startbtn->move(this->width()*0.85,this->height()*0.1);
    startbtn->setStyleSheet("QPushButton {"
    "    background-color: rgb(220, 230, 255);"
    "    border-radius: 15px;"
    "    padding: 4px 16px;"
    "    font-size: 16px;"
    "}"
    "QPushButton:hover {"
    "    background-color: rgb(200, 215, 250);"
    "}"
    "QPushButton:pressed {"
    "    background-color: rgb(180, 200, 245);"
    "}" );
}
Startpage::~Startpage()
{
    delete ui;
}
