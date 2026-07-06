#include "sitesearch.h"
#include "ui_sitesearch.h"
#include<QDebug>

Sitesearch::Sitesearch(QWidget *parent, Mainmap* mptr)
    : QLabel(parent)
    , ui(new Ui::Sitesearch)
{
    mapptr = mptr;
    ui->setupUi(this);
    resize(parent->width()*0.2, parent->height());

    // ---- 创建 QTabWidget ----
    tabWidget = new QTabWidget(this);
    tabWidget->setGeometry(this->width()*0.04, this->height()*0.08,
                           this->width()*0.92, this->height()*0.90);

    // 设置Tab样式
    tabWidget->setStyleSheet(R"(
        QTabWidget::pane {
            border: 1px solid #ccc;
            background: rgba(255, 255, 255, 0.85);
            border-radius: 4px;
        }
        QTabBar::tab {
            padding: 6px 12px;
            font-size: 13px;
            min-width: 60px;
        }
        QTabBar::tab:selected {
            background: #1890ff;
            color: white;
            font-weight: bold;
        }
        QTabBar::tab:!selected {
            background: #f0f0f0;
            color: #333;
        }
    )");

    // ====== Tab 0: 搜索 ======
    searchTab = new QWidget();
    QVBoxLayout* searchLayout = new QVBoxLayout(searchTab);
    searchLayout->setContentsMargins(6, 8, 6, 8);
    searchLayout->setSpacing(6);

    // 搜索输入框
    searchedit = new QLineEdit(searchTab);
    searchedit->setPlaceholderText("请输入你想查询的地名");
    searchedit->setMinimumHeight(28);
    searchedit->setStyleSheet("border: 1px solid #ccc; border-radius: 3px; padding: 4px;");
    searchLayout->addWidget(searchedit);

    // 搜索按钮
    searchbutton = new QPushButton("搜索", searchTab);
    searchbutton->setMinimumHeight(30);
    searchbutton->setStyleSheet(R"(
        QPushButton {
            background: #1890ff;
            color: white;
            border: none;
            border-radius: 4px;
            padding: 6px;
            font-size: 13px;
        }
        QPushButton:hover {
            background: #40a9ff;
        }
        QPushButton:pressed {
            background: #096dd9;
        }
    )");
    searchLayout->addWidget(searchbutton);

    // 搜索结果列表区域
    std::vector<QString> vinitial;
    searchresult = new Searchresult(vinitial, mapptr, searchTab);
    searchresult->setMinimumHeight(100);
    searchLayout->addWidget(searchresult, 1);

    // 连接搜索信号
    connect(searchedit, &QLineEdit::returnPressed, [=](){
        QString text = searchedit->text();
        searchandshow(text);
    });
    connect(searchbutton, &QPushButton::clicked, [=](){
        QString text = searchedit->text();
        searchandshow(text);
    });

    tabWidget->addTab(searchTab, "搜索");

    // ====== Tab 1: 行程规划 ======
    schedulePanel = new SchedulePanel(mapptr, this);
    tabWidget->addTab(schedulePanel, "行程");

    // ====== Tab 2: 汇合点 ======
    meetingPanel = new MeetingPanel(mapptr, this);
    tabWidget->addTab(meetingPanel, "汇合");
}

void Sitesearch::resizeEvent(QResizeEvent *event){
    QWidget::resizeEvent(event);
    if (tabWidget) {
        tabWidget->setGeometry(this->width()*0.04, this->height()*0.08,
                               this->width()*0.92, this->height()*0.90);
    }
}

void Sitesearch::paintEvent(QPaintEvent*){
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    QPixmap pix;
    pix.load(":/searchicon.png");
    painter.drawPixmap(0, 0, this->width(), this->height(), pix);
}

void Sitesearch::searchandshow(QString qtext){
    std::vector<QString> vupdata;
    qDebug()<<qtext;
    std::string temp = qtext.toStdString();
    for(auto it = mapdata.begin(); it != mapdata.end(); it++){
        if(it->first.toStdString().find(temp) != std::string::npos){
            vupdata.push_back(it->first);
        }
    }
    searchresult->updateButtons(vupdata);
}

Sitesearch::~Sitesearch()
{
    delete ui;
}
