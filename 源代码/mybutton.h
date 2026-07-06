#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <QWidget>
#include<QPushButton>
#include<sitedata.h>

class mybutton : public QPushButton
{
    Q_OBJECT
public:
    explicit mybutton(int i,QWidget *parent = nullptr);
    int buttonid;//地点序号
signals:
    void leftClicked(int id);  // 左键单击信号
    void rightClicked(int id);             // 右键单击信号

private:

    Mainmap *parentptr;//mainmap的指针

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

signals:
};

#endif // MYBUTTON_H
