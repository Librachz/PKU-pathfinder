#include "meetingpanel.h"
#include <QMessageBox>
#include <QFrame>
#include <QDebug>
#include <algorithm>
#include <cstdlib>
#include <algorithm>

MeetingPanel::MeetingPanel(Mainmap* mp, QWidget *parent)
    : QWidget(parent), mapptr(mp)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(4, 6, 4, 6);
    mainLayout->setSpacing(6);

    // 标题
    titleLabel = new QLabel("汇合点推荐", this);
    titleLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #333; padding: 4px;");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // 说明
    QLabel* hintLabel = new QLabel("两人在不同地点，寻找对双方步行距离\n都比较均衡的最佳汇合点。", this);
    hintLabel->setWordWrap(true);
    hintLabel->setStyleSheet("color: #666; font-size: 11px; padding: 2px 6px;");
    mainLayout->addWidget(hintLabel);

    // ---- 输入区 ----
    QGroupBox* inputGroup = new QGroupBox("选择条件", this);
    inputGroup->setStyleSheet("QGroupBox { font-weight: bold; padding-top: 12px; }");
    QVBoxLayout* inputLayout = new QVBoxLayout(inputGroup);
    inputLayout->setSpacing(6);

    // A的起点
    QHBoxLayout* rowA = new QHBoxLayout();
    QLabel* labelA = new QLabel("👤 A的起点:", this);
    QString comboStyle = R"(
        QComboBox {
            padding: 4px 6px; font-size: 12px;
            border: 1px solid #bbb; border-radius: 3px;
            background: white; color: #333;
        }
        QComboBox:hover { border-color: #722ed1; }
        QComboBox QAbstractItemView {
            background: white; color: #333;
            selection-background-color: #722ed1;
            selection-color: white;
            border: 1px solid #ccc; outline: none;
        }
        QComboBox QAbstractItemView::item { min-height: 22px; padding: 3px 8px; }
    )";
    labelA->setStyleSheet("font-weight: normal; min-width: 75px;");
    personACombo = new QComboBox(this);
    for (int i = 0; i < sitenum; i++) personACombo->addItem(sitename[i], i);
    personACombo->setCurrentIndex(7);
    personACombo->setMaxVisibleItems(10);
    personACombo->setStyleSheet(comboStyle);
    rowA->addWidget(labelA);
    rowA->addWidget(personACombo, 1);
    inputLayout->addLayout(rowA);

    // B的起点
    QHBoxLayout* rowB = new QHBoxLayout();
    QLabel* labelB = new QLabel("👤 B的起点:", this);
    labelB->setStyleSheet("font-weight: normal; min-width: 75px;");
    personBCombo = new QComboBox(this);
    for (int i = 0; i < sitenum; i++) personBCombo->addItem(sitename[i], i);
    personBCombo->setCurrentIndex(9);
    personBCombo->setMaxVisibleItems(10);
    personBCombo->setStyleSheet(comboStyle);
    rowB->addWidget(labelB);
    rowB->addWidget(personBCombo, 1);
    inputLayout->addLayout(rowB);

    // 场所类型筛选
    QHBoxLayout* rowC = new QHBoxLayout();
    QLabel* labelC = new QLabel("场所类型:", this);
    labelC->setStyleSheet("font-weight: normal; min-width: 75px;");
    categoryCombo = new QComboBox(this);
    categoryCombo->setMaxVisibleItems(8);
    categoryCombo->setStyleSheet(comboStyle);
    categoryCombo->addItem("全部类型", -1);
    categoryCombo->addItem("🍽️ 食堂/餐饮", (int)SiteCategory::Dining);
    categoryCombo->addItem("📚 图书馆/自习", (int)SiteCategory::Academic);
    categoryCombo->addItem("🌳 园林景观", (int)SiteCategory::Landscape);
    categoryCombo->addItem("🏛️ 文化场馆", (int)SiteCategory::Cultural);
    categoryCombo->addItem("⚽ 体育场所", (int)SiteCategory::Sports);
    categoryCombo->addItem("🏠 住宅区", (int)SiteCategory::Residential);
    categoryCombo->addItem("🏞️ 公园", (int)SiteCategory::Park);
    rowC->addWidget(labelC);
    rowC->addWidget(categoryCombo, 1);
    inputLayout->addLayout(rowC);

    mainLayout->addWidget(inputGroup);

    // 查找按钮
    findBtn = new QPushButton("🔍 查找最佳汇合点", this);
    findBtn->setStyleSheet(R"(
        QPushButton {
            background: #722ed1; color: white; border: none;
            border-radius: 6px; padding: 10px; font-size: 14px; font-weight: bold;
        }
        QPushButton:hover { background: #9254de; }
        QPushButton:pressed { background: #531dab; }
    )");
    connect(findBtn, &QPushButton::clicked, this, &MeetingPanel::onFindMeeting);
    mainLayout->addWidget(findBtn);

    // 清除路线按钮
    QPushButton* clearBtn = new QPushButton("🗑️ 清除所有路线", this);
    clearBtn->setStyleSheet(R"(
        QPushButton {
            background: #ff4d4f; color: white; border: none;
            border-radius: 6px; padding: 8px; font-size: 13px; font-weight: bold;
        }
        QPushButton:hover { background: #ff7875; }
        QPushButton:pressed { background: #d9363e; }
    )");
    connect(clearBtn, &QPushButton::clicked, [this]() {
        mapptr->clearMeetingPaths();
        mapptr->clearSchedulePaths();
        mapptr->clearAllPaths();
    });
    mainLayout->addWidget(clearBtn);

    // 结果区域
    QLabel* resultTitle = new QLabel("推荐结果：", this);
    resultTitle->setStyleSheet("font-weight: bold; color: #555; margin-top: 4px;");
    mainLayout->addWidget(resultTitle);

    resultArea = new QScrollArea(this);
    resultArea->setWidgetResizable(true);
    resultArea->setStyleSheet("QScrollArea { border: 1px solid #ddd; background: rgba(255,255,255,0.7); }");
    resultContent = new QWidget();
    resultLayout = new QVBoxLayout(resultContent);
    resultLayout->setContentsMargins(4, 4, 4, 4);
    resultLayout->setSpacing(4);
    resultLayout->addStretch();
    resultArea->setWidget(resultContent);
    mainLayout->addWidget(resultArea, 1);
}

MeetingPanel::~MeetingPanel() {}

void MeetingPanel::onFindMeeting()
{
    int siteA = personACombo->currentData().toInt();
    int siteB = personBCombo->currentData().toInt();
    int catFilter = categoryCombo->currentData().toInt();  // -1 = 全部

    if (siteA == siteB) {
        QMessageBox::information(this, "提示", "两人起点相同，直接在该地点汇合即可！");
        return;
    }

    // 1. 收集候选汇合点（排除A和B自身，按类型筛选）
    QVector<int> candidateIds;
    for (int i = 0; i < sitenum; i++) {
        if (i == siteA || i == siteB) continue;
        if (catFilter >= 0 && (int)siteCategory[i] != catFilter) continue;
        candidateIds.append(i);
    }

    if (candidateIds.isEmpty()) {
        QMessageBox::information(this, "提示", "没有符合条件的汇合点（请尝试更改筛选条件）。");
        return;
    }

    // 2. 对每个候选点计算公平性评分
    candidates.clear();
    for (int cid : candidateIds) {
        int distA = mapptr->queryDist(siteA, cid);
        int distB = mapptr->queryDist(siteB, cid);

        if (distA <= 0 || distB <= 0) continue;

        int walkA = distA / WALK_SPEED_MPM;
        if (distA % WALK_SPEED_MPM > 0) walkA++;
        int walkB = distB / WALK_SPEED_MPM;
        if (distB % WALK_SPEED_MPM > 0) walkB++;

        int imbalance = abs(distA - distB);
        int combined  = distA + distB;
        double score = combined * 0.7 + imbalance * 0.3;

        MeetingCandidate mc;
        mc.siteId = cid;
        mc.distA  = distA;
        mc.distB  = distB;
        mc.walkTimeA = walkA;
        mc.walkTimeB = walkB;
        mc.fairnessScore = score;
        mc.pathA = mapptr->queryPath(siteA, cid);
        mc.pathB = mapptr->queryPath(siteB, cid);
        candidates.append(mc);
    }

    // 3. 按公平性评分排序
    std::sort(candidates.begin(), candidates.end(),
              [](const MeetingCandidate& a, const MeetingCandidate& b) {
                  return a.fairnessScore < b.fairnessScore;
              });

    // 4. 取前3个
    int topN = qMin(3, candidates.size());

    // 5. 清除旧结果UI
    QLayoutItem* child;
    while ((child = resultLayout->takeAt(0)) != nullptr) {
        if (child->widget()) {
            child->widget()->deleteLater();
        }
        delete child;
    }

    // 6. 构建结果卡片
    for (int i = 0; i < topN; i++) {
        const MeetingCandidate& mc = candidates[i];

        // 排名标识
        QString medal;
        if (i == 0) medal = "🥇";
        else if (i == 1) medal = "🥈";
        else medal = "🥉";

        QFrame* card = new QFrame(resultContent);
        card->setStyleSheet(R"(
            QFrame {
                background: white;
                border: 1px solid #e8e8e8;
                border-radius: 6px;
                padding: 6px;
            }
            QFrame:hover { border-color: #1890ff; background: #f0f8ff; }
        )");
        QVBoxLayout* cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(8, 6, 8, 6);
        cardLayout->setSpacing(3);

        // 排名+地点名
        QLabel* nameLabel = new QLabel(
            QString("%1 <b>%2</b>").arg(medal).arg(sitename[mc.siteId]), card);
        nameLabel->setStyleSheet("font-size: 14px; border: none;");
        cardLayout->addWidget(nameLabel);

        // 距离和步行时间
        QLabel* distLabel = new QLabel(
            QString("👤 A需步行: %1米 (约%2分钟)  |  👤 B需步行: %3米 (约%4分钟)")
                .arg(mc.distA).arg(mc.walkTimeA)
                .arg(mc.distB).arg(mc.walkTimeB), card);
        distLabel->setStyleSheet("color: #555; font-size: 11px; border: none;");
        cardLayout->addWidget(distLabel);

        // 总距离
        QLabel* totalLabel = new QLabel(
            QString("总步行距离: %1米  |  差值: %2米")
                .arg(mc.distA + mc.distB)
                .arg(abs(mc.distA - mc.distB)), card);
        totalLabel->setStyleSheet("color: #888; font-size: 11px; border: none;");
        cardLayout->addWidget(totalLabel);

        // "在地图上显示"按钮
        QPushButton* showBtn = new QPushButton("📍 在地图上显示", card);
        showBtn->setStyleSheet(R"(
            QPushButton {
                background: #1890ff; color: white; border: none;
                border-radius: 3px; padding: 4px 8px; font-size: 11px;
            }
            QPushButton:hover { background: #40a9ff; }
        )");
        int candidateIdx = i;
        connect(showBtn, &QPushButton::clicked, [this, candidateIdx]() {
            onShowOnMap(candidateIdx);
        });
        cardLayout->addWidget(showBtn);

        resultLayout->addWidget(card);
    }

    resultLayout->addStretch();

    qDebug() << "Meeting search done:" << topN << "results from" << candidates.size() << "candidates";
}

void MeetingPanel::onShowOnMap(int candidateIndex)
{
    if (candidateIndex < 0 || candidateIndex >= candidates.size()) return;

    const MeetingCandidate& mc = candidates[candidateIndex];
    int siteA = personACombo->currentData().toInt();
    int siteB = personBCombo->currentData().toInt();

    mapptr->setMeetingPaths(siteA, siteB, mc.siteId, mc.pathA, mc.pathB);

    qDebug() << "Showing meeting paths:" << sitename[siteA] << "→" << sitename[mc.siteId]
             << "←" << sitename[siteB];
}
