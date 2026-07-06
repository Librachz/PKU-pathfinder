#ifndef SCHEDULEPANEL_H
#define SCHEDULEPANEL_H

#include <QWidget>
#include <QTimeEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QLabel>
#include <QVector>
#include <QTime>
#include <sitedata.h>
#include <mainmap.h>

// 单个日程条目
struct ScheduleEntry {
    QTime  arrivalTime;     // 到达时间
    int    siteId;          // 地点ID (0-16)
    int    durationMin;     // 停留时长(分钟)
};

class SchedulePanel : public QWidget
{
    Q_OBJECT

public:
    explicit SchedulePanel(Mainmap* mapptr, QWidget *parent = nullptr);
    ~SchedulePanel();

private slots:
    void onAddEntry();          // 添加一行日程
    void onRemoveEntry(int row); // 删除一行日程
    void onComputeRoute();       // 计算全部路线
    void onClearSchedule();     // 清除全部日程

private:
    // 单行日程控件组
    struct ScheduleRowWidgets {
        QTimeEdit*  timeEdit;
        QComboBox*  siteCombo;
        QSpinBox*   durationSpin;
        QPushButton* deleteBtn;
    };

    Mainmap* mapptr;

    // UI组件
    QVBoxLayout* mainLayout;
    QLabel*      titleLabel;
    QScrollArea* scrollArea;
    QWidget*     scrollContent;
    QVBoxLayout* scrollLayout;
    QPushButton* addBtn;
    QPushButton* computeBtn;
    QPushButton* clearBtn;
    QLabel*      resultLabel;    // 结果和预警显示区域

    // 日程数据
    QVector<ScheduleRowWidgets> rows;

    // 构建单行控件
    QWidget* createScheduleRow(int index);
    void updateRowNumbers();
};

#endif // SCHEDULEPANEL_H
