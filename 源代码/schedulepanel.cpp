#include "schedulepanel.h"
#include <QGroupBox>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QDebug>
#include <algorithm>
#include <cstdlib>

static const char* COMBO_STYLE = R"(
QComboBox{font-size:11px;padding:3px 6px;border:1px solid #bbb;border-radius:3px;background:white;color:#333;min-height:26px;}
QComboBox:hover{border-color:#1890ff;}
QComboBox QAbstractItemView{background:white;color:#333;selection-background-color:#1890ff;selection-color:white;border:1px solid #ccc;outline:none;font-size:12px;}
QComboBox QAbstractItemView::item{min-height:22px;padding:3px 8px;}
)";

SchedulePanel::SchedulePanel(Mainmap* mp, QWidget *parent)
    : QWidget(parent), mapptr(mp)
{
    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(4, 6, 4, 6);
    mainLayout->setSpacing(5);

    // 简洁标题行
    QHBoxLayout* hdr = new QHBoxLayout();
    QLabel* tl = new QLabel("行程规划", this);
    tl->setStyleSheet("font-size:14px;font-weight:bold;color:#333;");
    hdr->addWidget(tl);
    hdr->addStretch();
    QLabel* hint = new QLabel("按时间顺序规划路线", this);
    hint->setStyleSheet("color:#999;font-size:10px;");
    hdr->addWidget(hint);
    mainLayout->addLayout(hdr);

    // 滚动列表
    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet("QScrollArea{border:1px solid #ddd;background:rgba(255,255,255,0.9);}");
    scrollContent = new QWidget();
    scrollLayout = new QVBoxLayout(scrollContent);
    scrollLayout->setContentsMargins(3,3,3,3);
    scrollLayout->setSpacing(4);
    scrollLayout->addStretch();
    scrollArea->setWidget(scrollContent);
    mainLayout->addWidget(scrollArea, 1);

    // 按钮行
    QHBoxLayout* btns = new QHBoxLayout();
    btns->setSpacing(6);

    addBtn = new QPushButton("+ 添加行程", this);
    addBtn->setStyleSheet("QPushButton{background:#52c41a;color:white;border:none;border-radius:4px;padding:5px 14px;font-size:11px;font-weight:bold;}QPushButton:hover{background:#73d13d;}");
    connect(addBtn, &QPushButton::clicked, this, &SchedulePanel::onAddEntry);

    computeBtn = new QPushButton("计算路线", this);
    computeBtn->setStyleSheet("QPushButton{background:#1890ff;color:white;border:none;border-radius:4px;padding:5px 14px;font-size:11px;font-weight:bold;}QPushButton:hover{background:#40a9ff;}");
    connect(computeBtn, &QPushButton::clicked, this, &SchedulePanel::onComputeRoute);

    clearBtn = new QPushButton("清空", this);
    clearBtn->setStyleSheet("QPushButton{background:#ff4d4f;color:white;border:none;border-radius:4px;padding:5px 10px;font-size:11px;}QPushButton:hover{background:#ff7875;}");
    connect(clearBtn, &QPushButton::clicked, this, &SchedulePanel::onClearSchedule);

    btns->addWidget(addBtn);
    btns->addWidget(computeBtn);
    btns->addWidget(clearBtn);
    btns->addStretch();
    mainLayout->addLayout(btns);

    // 结果
    resultLabel = new QLabel("", this);
    resultLabel->setWordWrap(true);
    resultLabel->setStyleSheet("QLabel{background:rgba(255,255,255,0.9);border:1px solid #e8e8e8;border-radius:4px;padding:6px;font-size:11px;}");
    mainLayout->addWidget(resultLabel);

    onAddEntry();
}

SchedulePanel::~SchedulePanel() {}

QWidget* SchedulePanel::createScheduleRow(int index)
{
    QWidget* row = new QWidget();
    row->setStyleSheet("QWidget{background:rgba(245,248,255,0.8);border-radius:4px;}");
    QVBoxLayout* outer = new QVBoxLayout(row);
    outer->setContentsMargins(4, 3, 4, 3);
    outer->setSpacing(3);

    // 第一行: 序号 + 时间 + 地点
    QHBoxLayout* L1 = new QHBoxLayout();
    L1->setSpacing(4);

    QLabel* num = new QLabel(QString::number(index+1), row);
    num->setStyleSheet("font-weight:bold;color:#1890ff;font-size:12px;");
    num->setFixedWidth(16);
    num->setAlignment(Qt::AlignCenter);
    L1->addWidget(num);

    QTimeEdit* timeEdit = new QTimeEdit(QTime(8,0), row);
    timeEdit->setDisplayFormat("HH:mm");
    timeEdit->setCalendarPopup(true);
    timeEdit->setMinimumHeight(28);
    timeEdit->setFixedWidth(52);
    timeEdit->setStyleSheet("QTimeEdit{font-size:12px;padding:2px 4px;border:1px solid #bbb;border-radius:3px;background:white;}"
        "QTimeEdit::up-button{width:16px;height:12px;}"
        "QTimeEdit::down-button{width:16px;height:12px;}");
    L1->addWidget(timeEdit);

    QComboBox* siteCombo = new QComboBox(row);
    for(int i=0;i<sitenum;i++) siteCombo->addItem(sitename[i], i);
    siteCombo->setMaxVisibleItems(10);
    siteCombo->setStyleSheet(COMBO_STYLE);
    L1->addWidget(siteCombo, 1);

    QPushButton* delBtn = new QPushButton("×", row);
    delBtn->setFixedSize(22, 22);
    delBtn->setStyleSheet("QPushButton{background:transparent;color:#ff4d4f;border:1px solid #ff7875;border-radius:11px;font-size:14px;font-weight:bold;}"
        "QPushButton:hover{background:#ff4d4f;color:white;}");
    delBtn->setToolTip("删除此行");
    L1->addWidget(delBtn);

    outer->addLayout(L1);

    // 第二行: 停留时长
    QHBoxLayout* L2 = new QHBoxLayout();
    L2->setSpacing(4);

    QSpinBox* durationSpin = new QSpinBox(row);
    durationSpin->setRange(5, 480);
    durationSpin->setValue(60);
    durationSpin->setPrefix("停留 ");
    durationSpin->setSuffix(" 分钟");
    durationSpin->setMinimumHeight(26);
    durationSpin->setStyleSheet("QSpinBox{font-size:11px;padding:2px 4px;border:1px solid #ddd;border-radius:3px;background:white;color:#555;}"
        "QSpinBox::up-button{width:14px;}QSpinBox::down-button{width:14px;}");
    L2->addWidget(durationSpin);
    L2->addStretch();
    outer->addLayout(L2);

    connect(delBtn, &QPushButton::clicked, [this, delBtn]() {
        int idx=-1;
        for(int i=0;i<rows.size();i++){if(rows[i].deleteBtn==delBtn){idx=i;break;}}
        if(idx>=0) onRemoveEntry(idx);
    });

    ScheduleRowWidgets rw;
    rw.timeEdit=timeEdit; rw.siteCombo=siteCombo;
    rw.durationSpin=durationSpin; rw.deleteBtn=delBtn;
    rows.append(rw);
    return row;
}

void SchedulePanel::onAddEntry(){
    int idx=rows.size();
    QWidget* r=createScheduleRow(idx);
    int pos=scrollLayout->count()-1; if(pos<0)pos=0;
    scrollLayout->insertWidget(pos,r);
    updateRowNumbers();
}

void SchedulePanel::onRemoveEntry(int ri){
    if(ri<0||ri>=rows.size())return;
    QWidget* tr=nullptr;
    for(int i=0;i<scrollLayout->count();i++){
        QLayoutItem* it=scrollLayout->itemAt(i);
        if(it&&it->widget()){
            QList<QPushButton*> bs=it->widget()->findChildren<QPushButton*>();
            if(!bs.isEmpty()&&bs.first()==rows[ri].deleteBtn){tr=it->widget();break;}
        }
    }
    if(tr){scrollLayout->removeWidget(tr);tr->deleteLater();}
    rows.removeAt(ri);
    updateRowNumbers();
}

void SchedulePanel::updateRowNumbers(){
    int rc=0;
    for(int i=0;i<scrollLayout->count();i++){
        QLayoutItem* it=scrollLayout->itemAt(i);
        if(it&&it->widget()){
            QWidget* w=it->widget();
            QList<QLabel*> ls=w->findChildren<QLabel*>();
            for(QLabel* l:ls){
                bool ok; l->text().toInt(&ok);
                if(ok){l->setText(QString::number(rc+1));break;}
            }
            rc++;
        }
    }
}

void SchedulePanel::onClearSchedule(){
    while(!rows.isEmpty()) onRemoveEntry(0);
    mapptr->clearSchedulePaths();
    resultLabel->setText("");
}

void SchedulePanel::onComputeRoute(){
    if(rows.size()<2){QMessageBox::warning(this,"提示","请至少添加2个行程地点。");return;}
    struct Entry{QTime time;int siteId;int duration;};
    QVector<Entry> entries;
    for(int i=0;i<rows.size();i++){
        entries.append({rows[i].timeEdit->time(), rows[i].siteCombo->currentData().toInt(), rows[i].durationSpin->value()});
    }
    std::sort(entries.begin(),entries.end(),[](const Entry&a,const Entry&b){return a.time<b.time;});

    QVector<Mainmap::ScheduleSegment> segments;
    QString html="<b>路线规划结果</b><br>";
    int td=0,tw=0; bool wrn=false;

    for(int i=0;i<entries.size()-1;i++){
        const Entry&f=entries[i]; const Entry&t=entries[i+1];
        QVector<int> path=mapptr->queryPath(f.siteId,t.siteId);
        int dist=mapptr->queryDist(f.siteId,t.siteId);
        if(path.isEmpty()||dist<=0){
            html+=QString("<span style='color:red'>⚠ %1→%2 无法到达</span><br>").arg(sitename[f.siteId]).arg(sitename[t.siteId]);
            wrn=true; continue;
        }
        int walk=dist/WALK_SPEED_MPM; if(dist%WALK_SPEED_MPM>0)walk++;
        td+=dist; tw+=walk;
        int avail=f.time.addSecs(f.duration*60).secsTo(t.time)/60; if(avail<0)avail=0;
        Mainmap::ScheduleSegment seg; seg.fromSite=f.siteId; seg.toSite=t.siteId; seg.pathVerts=path; seg.distance=dist;
        segments.append(seg);
        QString clr=(walk<=avail)?"#52c41a":"#ff4d4f";
        html+=QString("<span style='color:%1'>%2→%3: %4米 %5分钟</span><br>").arg(clr).arg(sitename[f.siteId]).arg(sitename[t.siteId]).arg(dist).arg(walk);
        if(walk>avail){wrn=true;int bk=dist/BIKE_SPEED_MPM;if(dist%BIKE_SPEED_MPM>0)bk++;
            html+=QString("<span style='color:red'>⚠ 需%1分钟, 间隔仅%2分钟! 建议骑行(~%3分钟)</span><br>").arg(walk).arg(avail).arg(bk);
        }else if(walk>avail*0.75){
            html+=QString("<span style='color:#fa8c16'>⚡ 时间较紧(%1min/%2min)</span><br>").arg(walk).arg(avail);
        }
    }
    html+=QString("<br><b>总: %1米 步行%2分钟 %3段</b> ").arg(td).arg(tw).arg(segments.size());
    html+=wrn?"<span style='color:red'>⚠ 有时间冲突</span>":"<span style='color:#52c41a'>✓ 时间充裕</span>";
    resultLabel->setText(html);
    mapptr->setSchedulePaths(segments);
}
