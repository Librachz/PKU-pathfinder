#include "mainwindow.h"
#include "ui_mainwindow.h"
#include<QFile>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    resize(1221,666);
    setWindowTitle("PKU览径通");
    setWindowIcon(QIcon(":/icon.jpg"));

    startpage=new Startpage(this,this);
    startpage->resize(this->width(),this->height());

    if (!QFile(":/ForRiver.mp3").exists()) {
        qDebug() << "Resource file not found!";
    }
    qplayer=new QMediaPlayer(this);
    qoutput=new QAudioOutput(this);
    qplayer->setAudioOutput(qoutput);
    qplayer->setSource(QUrl(":/ForRiver.mp3"));
    qplayer->setLoops(QMediaPlayer::Infinite);
    qplayer->play();
}

void MainWindow::resizeEvent(QResizeEvent *event){
    QWidget::resizeEvent(event);
    if(startpage!=nullptr){
        startpage->resize(this->width(),this->height());
        startpage->update();
    }
    else{
        mainmap->resize(this->width()*0.8,this->height());
        sitesearch->resize(this->width()*0.2,this->height());
        sitesearch->move(this->width()*0.8,0);
    }
}
void MainWindow::entermap(){
    delete startpage;
    startpage=nullptr;
    mainmap=new Mainmap(this);
    mainmap->show();
    sitesearch=new Sitesearch(this,mainmap);
    sitesearch->move(this->width()*0.8,0);
    sitesearch->show();
}
MainWindow::~MainWindow()
{
    delete ui;
}
