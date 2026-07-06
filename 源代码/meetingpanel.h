#ifndef MEETINGPANEL_H
#define MEETINGPANEL_H

#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QGroupBox>
#include <QVector>
#include <sitedata.h>
#include <mainmap.h>

// 汇合点推荐结果
struct MeetingCandidate {
    int   siteId;          // 候选汇合点ID
    int   distA;           // A到汇合点的距离(米)
    int   distB;           // B到汇合点的距离(米)
    int   walkTimeA;       // A步行时间(分钟)
    int   walkTimeB;       // B步行时间(分钟)
    double fairnessScore;  // 公平性评分(越低越好)
    QVector<int> pathA;  // A→汇合点的路径顶点序列
    QVector<int> pathB;  // B→汇合点的路径顶点序列
};

class MeetingPanel : public QWidget
{
    Q_OBJECT

public:
    explicit MeetingPanel(Mainmap* mapptr, QWidget *parent = nullptr);
    ~MeetingPanel();

private slots:
    void onFindMeeting();       // 执行汇合点搜索
    void onShowOnMap(int candidateIndex);  // 在地图上显示某条推荐

private:
    Mainmap* mapptr;

    // UI组件
    QLabel*      titleLabel;
    QComboBox*   personACombo;   // A的起点
    QComboBox*   personBCombo;   // B的起点
    QComboBox*   categoryCombo;  // 场所类型筛选
    QPushButton* findBtn;
    QScrollArea* resultArea;
    QWidget*     resultContent;
    QVBoxLayout* resultLayout;

    // 搜索结果缓存
    QVector<MeetingCandidate> candidates;
};

#endif // MEETINGPANEL_H
