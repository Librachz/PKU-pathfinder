#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QPushButton>
#include<QIcon>
#include<QLabel>
#include<QPixmap>
#include<mainmap.h>
#include<sitesearch.h>
#include<startpage.h>
#include<QMediaPlayer>
#include<QAudioOutput>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    Mainmap* mainmap;
    Sitesearch*sitesearch;
    Startpage*startpage;
    MainWindow(QWidget *parent = nullptr);
    void resizeEvent(QResizeEvent *event) override;
    void entermap();
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QMediaPlayer*qplayer;
    QAudioOutput*qoutput;

};
#endif // MAINWINDOW_H
