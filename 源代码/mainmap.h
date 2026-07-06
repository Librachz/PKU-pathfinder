#ifndef MAINMAP_H
#define MAINMAP_H
#include <QLabel>
#include<QPainter>
#include<QMouseEvent>
#include<QWheelEvent>
#include<QTimer>
#include<sitedata.h>
#include<scalemap.h>
#include<mybutton.h>
#include<dialogueinfo.h>
#include "mystruct.h"

namespace Ui { class Mainmap; }

class Mainmap : public QLabel
{
    Q_OBJECT
public:
    struct ScheduleSegment {
        int fromSite, toSite;
        QVector<int> pathVerts;
        int distance;
    };

    enum MapTheme { ThemeNormal=0, ThemeSatellite, ThemeDark, ThemeRetro, ThemeCount };

    explicit Mainmap(QWidget *parent = nullptr);
    void paintEvent(QPaintEvent*) override;
    ~Mainmap();

    QVector<int> queryPath(int sA, int sB);
    int queryDist(int sA, int sB);
    void setSchedulePaths(const QVector<ScheduleSegment>& segs);
    void clearSchedulePaths();
    void setMeetingPaths(int sA, int sB, int mS,
                         const QVector<int>& pA, const QVector<int>& pB);
    void clearMeetingPaths();
    void clearAllPaths();
    void setTheme(int t);
    int  theme() const { return m_theme; }

public slots:
    void onButtonLeftClicked(int id);
    void onButtonRightClicked(int id);

private slots:
    void animStep();

protected:
    bool eventFilter(QObject*, QEvent*) override;
    void wheelEvent(QWheelEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;

private:
    Ui::Mainmap *ui; QPixmap* pix;
    double scaleFactor=1.0; bool isDragging=false;
    QPoint lastPos{0,0}, offset{0,0};
    std::vector<mybutton*> btns; Scalemap* scalemap;
    int sel1=-1, sel2=-1;
    QVector<QVector<bool>> lineDrawn;
    QVector<int> curPath; int curDist=0;
    bool schedMode=false; QVector<ScheduleSegment> schedSegs;
    bool meetMode=false; QVector<int> meetA,meetB; int meetSite=-1;

    // 动画
    QTimer* animTimer=nullptr;
    int animIdx=0;

    // 主题
    int m_theme=ThemeNormal;

    void drawPathVerts(QPainter&,const QVector<int>&,const QColor&,int w,
                       double sw,double sh,double ox,double oy);
    void drawPathVertsPartial(QPainter&,const QVector<int>&,const QColor&,int w,
                       double sw,double sh,double ox,double oy,int maxIdx);
    void applyTheme(QPainter&);
    void floyd();
    QVector<int> getPath(int a,int b);
    int shortest[MaxVertexNum][MaxVertexNum];
    int pathh[MaxVertexNum][MaxVertexNum];
    bool graphBuilt=false;
};

#endif
