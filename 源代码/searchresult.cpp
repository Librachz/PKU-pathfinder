#include "searchresult.h"

Searchresult::Searchresult(const std::vector<QString>& buttonTexts,Mainmap*mptr, QWidget *parent)
    : QWidget(parent)
{
    mapptr=mptr;
    parentheight=parent->height();
    resize(parent->width()*0.5,parentheight*0.5);
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    contentWidget = new QWidget(scrollArea);
    contentLayout = new QVBoxLayout(contentWidget);
    contentLayout->setSpacing(5);
    contentLayout->setContentsMargins(10, 10, 10, 10);
    for (size_t i = 0; i < buttonTexts.size(); i++) {
        int id=0;
        for(int j=0;j<sitenum;j++){
            if(sitename[j]==buttonTexts[i]){
                id=j;
                break;
            }
        }
        mybutton* button = new mybutton(id,mapptr);
        connect(button, &mybutton::leftClicked, mapptr, &Mainmap::onButtonLeftClicked);
        connect(button, &mybutton::rightClicked, mapptr, &Mainmap::onButtonRightClicked);
        button->installEventFilter(mapptr);  // 安装事件过滤器
        button->setParent(contentWidget);
        button->setText(buttonTexts[i]);
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        button->setMinimumHeight(50);
        contentLayout->addWidget(button);
        buttons.push_back(button);
    }
    contentLayout->addStretch(1);
    scrollArea->setWidget(contentWidget);
    mainLayout->addWidget(scrollArea);
}
void Searchresult::updateButtons(const std::vector<QString>& buttonTexts)
{
    // 清除现有的按钮
    for (QPushButton* button : buttons) {
        contentLayout->removeWidget(button);
        delete button;
    }
    buttons.clear();
    // 创建新的按钮
    if(buttonTexts.size()==0){
        resize(width(),parentheight*0.1);
        mybutton* button = new mybutton(-1,nullptr);
        button->setParent(contentWidget);
        button->setText(QString::fromStdString("未找到相关地点"));
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        button->setMinimumHeight(50);
        contentLayout->addWidget(button);
        buttons.push_back(button);
        return;
    }
    if(buttonTexts.size()>=5){
        resize(width(),parentheight*0.5);
    }
    else{
        double sizenow=buttonTexts.size()*1.0/10;
        resize(width(),parentheight*sizenow);
    }
    for (size_t i = 0; i < buttonTexts.size(); i++) {
        int id=0;
        for(int j=0;j<sitenum;j++){
            if(sitename[j]==buttonTexts[i]){
                id=j;
                break;
            }
        }
        mybutton* button = new mybutton(id,mapptr);
        connect(button, &mybutton::leftClicked, mapptr, &Mainmap::onButtonLeftClicked);
        connect(button, &mybutton::rightClicked, mapptr, &Mainmap::onButtonRightClicked);
        button->installEventFilter(mapptr);  // 安装事件过滤器
        button->setParent(contentWidget);
        button->setText(buttonTexts[i]);
        button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        button->setMinimumHeight(50);
        contentLayout->addWidget(button);
        buttons.push_back(button);
    }
}
Searchresult::~Searchresult()
{
}
