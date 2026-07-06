#include "mybutton.h"
#include <QDebug>
#include<QEvent>
#include<QMouseEvent>
mybutton::mybutton(int i, QWidget *parent)
    : QPushButton(parent), buttonid(i)
{
    // 安装事件过滤器
    this->installEventFilter(this);
}

bool mybutton::eventFilter(QObject *watched, QEvent *event) {
    if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            emit leftClicked(buttonid); // 发射左键单击信号
            return true;
        }
        else if(mouseEvent->button() == Qt::RightButton){
            emit rightClicked(buttonid);
            return true;
        }
    }
    return QPushButton::eventFilter(watched, event);
}
