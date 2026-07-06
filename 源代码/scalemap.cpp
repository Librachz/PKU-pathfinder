#include "scalemap.h"
#include "mainmap.h"
#include<sitedata.h>

Scalemap::Scalemap(Mainmap* m, QWidget *parent)
    : QLabel{parent}, mmap(m)
{
    extent = new QLabel("100%",this);
    select = new QLabel("请选择两个地点",this);

    // 主题切换下拉框
    themeCombo = new QComboBox(this);
    themeCombo->addItem("普通");
    themeCombo->addItem("卫星");
    themeCombo->addItem("暗色");
    themeCombo->addItem("复古");
    themeCombo->setCurrentIndex(0);
    themeCombo->setStyleSheet(
        "QComboBox{font-size:10px;padding:1px 4px;border:1px solid #aaa;border-radius:2px;background:rgba(255,255,255,0.8);color:#333;}"
        "QComboBox:hover{border-color:#1890ff;}"
        "QComboBox QAbstractItemView{background:white;color:#333;font-size:11px;}"
        "QComboBox QAbstractItemView::item{min-height:18px;padding:2px 6px;}");
    connect(themeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), [this](int idx){
        mmap->setTheme(idx);
        mmap->update();
    });

    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->addWidget(extent, 1);
    layout->addWidget(select, 5);
    layout->addWidget(themeCombo, 2);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);
    resize(parent->width() * 0.35, parent->height() * 0.06);
}

void Scalemap::updateExtentLabel(int sliderValue) {
    extent->setText(QString("%1%").arg(sliderValue));
}

void Scalemap::updataselect(int a, int b, int distanceMeters){
    QString s1=(a!=-1)?sitename[a]:"   ";
    QString s2=(b!=-1)?sitename[b]:"   ";
    QString s="已选择: "+s1+" 和 "+s2;
    if(distanceMeters>0){int wm=distanceMeters/WALK_SPEED_MPM;s+=QString("  |  %1米(步行%2分钟)").arg(distanceMeters).arg(wm);}
    select->setText(s);
}
