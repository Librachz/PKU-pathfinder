#ifndef SITESEARCH_H
#define SITESEARCH_H

#include <QLabel>
#include<QEvent>
#include<QMouseEvent>
#include<QLineEdit>
#include<QPushButton>
#include<QPainter>
#include<QString>
#include<QTabWidget>
#include<QWidget>
#include<QVBoxLayout>
#include<sitedata.h>
#include<searchresult.h>
#include<mainmap.h>
#include<schedulepanel.h>
#include<meetingpanel.h>

namespace Ui {
class Sitesearch;
}

class Sitesearch : public QLabel
{
    Q_OBJECT

public:
    explicit Sitesearch(QWidget *parent = nullptr, Mainmap* mptr = nullptr);
    void paintEvent(QPaintEvent*) override;
    void resizeEvent(QResizeEvent *event) override;
    void searchandshow(QString);
    ~Sitesearch();

private:
    Ui::Sitesearch *ui;

    // 搜索Tab的组件
    QLineEdit* searchedit;
    QPushButton* searchbutton;
    Searchresult* searchresult;

    // Tab控件和面板
    QTabWidget* tabWidget;
    QWidget*    searchTab;       // Tab 0: 搜索
    SchedulePanel* schedulePanel; // Tab 1: 行程规划
    MeetingPanel*  meetingPanel;  // Tab 2: 汇合点

    Mainmap* mapptr;
};

#endif // SITESEARCH_H
