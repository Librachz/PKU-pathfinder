#ifndef STARTPAGE_H
#define STARTPAGE_H

#include <QWidget>
#include<QPixmap>
#include<QPainter>
#include<QEvent>
#include<QLabel>
#include<QPushButton>
#include<sitedata.h>
namespace Ui {
class Startpage;
}

class Startpage : public QLabel
{
    Q_OBJECT

public:
    explicit Startpage(QWidget *parent,MainWindow*pptr);
    ~Startpage();
    void paintEvent(QPaintEvent*) override;

private:
    Ui::Startpage *ui;
    QPixmap*pix;
    QPushButton*startbtn;
    MainWindow*parentptr;
};

#endif // STARTPAGE_H
