#ifndef DIALOGUEINFO_H
#define DIALOGUEINFO_H

#include <QDialog>
#include<string>
#include<QPixmap>
#include <QPainter>
#include<QString>
using namespace std;

QT_BEGIN_NAMESPACE
namespace Ui {
class Dialogueinfo;
}
QT_END_NAMESPACE

class Dialogueinfo : public QDialog
{
    Q_OBJECT

public:
    Dialogueinfo(QString sitename,string siteinfo,QPixmap*picture,QWidget *parent = nullptr);
    ~Dialogueinfo();

private:
    Ui::Dialogueinfo *ui;

};
#endif // DIALOGUEINFO_H
