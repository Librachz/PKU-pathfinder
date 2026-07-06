#include "ui_mainmap.h"
#include "mainmap.h"
#include <QVBoxLayout>
#include <QMouseEvent>
#include <QDebug>
#define INF 100000

Mainmap::Mainmap(QWidget *parent):QLabel(parent),ui(new Ui::Mainmap){
    ui->setupUi(this);
    resize(parent->width()*0.8,parent->height());
    setMouseTracking(true);
    scalemap=new Scalemap(this,this);
    scalemap->move(width()*0.02,height()*0.92);
    pix=new QPixmap; pix->load(":/map.jpg");
    lineDrawn.resize(sitenum,QVector<bool>(sitenum,false));
    for(int i=0;i<sitenum;i++){
        mybutton*btn=new mybutton(i,this); btns.push_back(btn);
        connect(btn,&mybutton::leftClicked,this,&Mainmap::onButtonLeftClicked);
        connect(btn,&mybutton::rightClicked,this,&Mainmap::onButtonRightClicked);
        btn->setStyleSheet("QPushButton{color:transparent;background:transparent;border:0;}"
            "QPushButton:hover{color:white;background:rgba(100,192,203,0.5);border:1px solid #ccc;border-radius:4px;}");
    }
    // 动画定时器
    animTimer=new QTimer(this);
    animTimer->setInterval(200);
    connect(animTimer,&QTimer::timeout,this,&Mainmap::animStep);
    buildGraph();
}

Mainmap::~Mainmap(){delete ui;}

bool Mainmap::eventFilter(QObject*w,QEvent*e){return QLabel::eventFilter(w,e);}

void Mainmap::onButtonLeftClicked(int id){
    if(sel1==-1){sel1=id;}
    else if(sel2==-1&&id!=sel1){sel2=id;
        curPath=getPath(sel1,sel2);
        curDist=(curPath.size()>=2)?shortest[siteToVertex(sel1)][siteToVertex(sel2)]:0;
        lineDrawn[sel1][sel2]=lineDrawn[sel2][sel1]=true;
        schedMode=meetMode=false;
        // 启动动画
        animIdx=0;
        if(!curPath.isEmpty()) animTimer->start();
        update();}
    else{sel1=sel2=-1; curPath.clear(); curDist=0;
        lineDrawn.clear(); lineDrawn.resize(sitenum,QVector<bool>(sitenum,false));
        schedMode=meetMode=false; animTimer->stop(); animIdx=0; update();}
}
void Mainmap::onButtonRightClicked(int id){
    Dialogueinfo d(sitename[id],infotext[id],infopicture[id],nullptr); d.exec();}

// 动画步进
void Mainmap::animStep(){
    if(curPath.isEmpty()||animIdx>=curPath.size()){animTimer->stop();return;}
    animIdx+=1; // 每次前进1个顶点
    if(animIdx>curPath.size()) animIdx=curPath.size();
    update();
}

void Mainmap::floyd(){
    if(graphBuilt) return;
    int n=VertexNum;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++){shortest[i][j]=(i==j)?0:INF; pathh[i][j]=j;}
    for(int e=0;e<edgeCount;e++){
        int u=edgeTable[e].from, v=edgeTable[e].to, w=edgeTable[e].dist;
        shortest[u][v]=shortest[v][u]=w;
    }
    for(int k=1;k<=n;k++)for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)
        if(shortest[i][k]<INF&&shortest[k][j]<INF&&shortest[i][j]>shortest[i][k]+shortest[k][j])
        {shortest[i][j]=shortest[i][k]+shortest[k][j];pathh[i][j]=pathh[i][k];}
    graphBuilt=true;
}

QVector<int> Mainmap::getPath(int a,int b){
    floyd(); int s=siteToVertex(a),e=siteToVertex(b);
    if(shortest[s][e]>=INF) return {};
    QVector<int> p; p.append(s);
    while(s!=e){s=pathh[s][e];p.append(s);if(p.size()>VertexNum+5)break;}
    return p;
}

QVector<int> Mainmap::queryPath(int a,int b){return getPath(a,b);}
int Mainmap::queryDist(int a,int b){floyd();int s=siteToVertex(a),e=siteToVertex(b);return shortest[s][e]>=INF?-1:shortest[s][e];}

void Mainmap::setSchedulePaths(const QVector<ScheduleSegment>&s){schedSegs=s;schedMode=true;meetMode=false;animTimer->stop();update();}
void Mainmap::clearSchedulePaths(){schedSegs.clear();schedMode=false;update();}
void Mainmap::setMeetingPaths(int,int,int m,const QVector<int>&a,const QVector<int>&b){meetA=a;meetB=b;meetSite=m;meetMode=true;schedMode=false;animTimer->stop();update();}
void Mainmap::clearMeetingPaths(){meetA.clear();meetB.clear();meetSite=-1;meetMode=false;update();}
void Mainmap::clearAllPaths(){meetMode=schedMode=false;meetA.clear();meetB.clear();meetSite=-1;schedSegs.clear();sel1=sel2=-1;curPath.clear();curDist=0;animTimer->stop();animIdx=0;lineDrawn.clear();lineDrawn.resize(sitenum,QVector<bool>(sitenum,false));update();}

void Mainmap::setTheme(int t){m_theme=t;update();}

// 主题效果
void Mainmap::applyTheme(QPainter&p){
    QColor overlay;
    switch(m_theme){
    case ThemeSatellite: overlay=QColor(30,60,20,40); break;
    case ThemeDark:      overlay=QColor(10,10,40,140); break;
    case ThemeRetro:     overlay=QColor(130,90,40,100); break;
    default: return;
    }
    p.fillRect(0,0,width(),height(),overlay);
}

void Mainmap::drawPathVerts(QPainter&p,const QVector<int>&verts,const QColor&c,int w,double sw,double sh,double ox,double oy){
    if(verts.size()<2)return;
    p.setPen(QPen(c,w,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
    for(int i=1;i<verts.size();i++){
        int v1=verts[i-1],v2=verts[i];
        p.drawLine(QPointF(vertexX[v1-1]*sw+ox,vertexY[v1-1]*sh+oy),
                   QPointF(vertexX[v2-1]*sw+ox,vertexY[v2-1]*sh+oy));
    }
}

void Mainmap::drawPathVertsPartial(QPainter&p,const QVector<int>&verts,const QColor&c,int w,double sw,double sh,double ox,double oy,int maxIdx){
    if(verts.size()<2||maxIdx<2)return;
    int end=qMin(maxIdx,verts.size());
    // 动画渐变效果: 尾部渐细
    for(int i=1;i<end;i++){
        int v1=verts[i-1],v2=verts[i];
        double alpha=(i>=end-3)?0.3+0.7*(end-i)/3.0:1.0;
        QColor col=c; col.setAlphaF(alpha);
        p.setPen(QPen(col,w,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
        p.drawLine(QPointF(vertexX[v1-1]*sw+ox,vertexY[v1-1]*sh+oy),
                   QPointF(vertexX[v2-1]*sw+ox,vertexY[v2-1]*sh+oy));
    }
    // 脉动圆点在前端
    if(end>0&&end<=verts.size()){
        int v=verts[end-1];
        double px=vertexX[v-1]*sw+ox, py=vertexY[v-1]*sh+oy;
        int pulse=(animIdx/2)%6; double r=4+pulse*1.5;
        p.setPen(QPen(c.darker(120),2)); p.setBrush(c);
        p.drawEllipse(QPointF(px,py),r,r);
    }
}

void Mainmap::paintEvent(QPaintEvent*){
    QPainter p(this); p.setRenderHint(QPainter::SmoothPixmapTransform);
    int sw=width()*scaleFactor,sh=height()*scaleFactor;
    // 绘制地图
    p.drawPixmap(offset.x(),offset.y(),sw,sh,*pix);
    // 应用主题
    applyTheme(p);
    scalemap->updataselect(sel1,sel2,curDist);
    scalemap->updateExtentLabel(scaleFactor*100);
    for(int i=0;i<sitenum;i++){
        double x=Xleft[i]*sw+offset.x(),y=Yleft[i]*sh+offset.y();
        btns[i]->setGeometry(x,y,sw*ww[i],sh*hh[i]);}
    double ox=offset.x(),oy=offset.y(),swd=sw,shd=sh;

    if(meetMode&&!meetA.isEmpty()&&!meetB.isEmpty()){
        drawPathVerts(p,meetA,QColor(30,144,255),4,swd,shd,ox,oy);
        drawPathVerts(p,meetB,QColor(34,139,34),4,swd,shd,ox,oy);
        if(meetSite>=0){double mx=siteCX(meetSite)*swd+ox,my=siteCY(meetSite)*shd+oy;
            p.setPen(QPen(QColor(255,215,0),5));p.setBrush(QColor(255,215,0,80));p.drawEllipse(QPointF(mx,my),18,18);}
    }else if(schedMode&&!schedSegs.isEmpty()){
        static const QColor sc[]={QColor(220,20,60),QColor(30,144,255),QColor(34,139,34),QColor(255,140,0),QColor(148,0,211),QColor(0,206,209),QColor(255,105,180),QColor(218,165,32)};
        for(int i=0;i<schedSegs.size();i++){drawPathVerts(p,schedSegs[i].pathVerts,sc[i%8],3,swd,shd,ox,oy);}
    }else if(sel1!=-1&&sel2!=-1&&!curPath.isEmpty()){
        // 动画绘制
        if(animTimer->isActive()&&animIdx<curPath.size()){
            drawPathVertsPartial(p,curPath,Qt::red,3,swd,shd,ox,oy,animIdx);
        }else{
            drawPathVerts(p,curPath,Qt::red,3,swd,shd,ox,oy);
        }
        if(curDist>0){int mid=curPath.size()/2,vm=curPath[mid];
            double mx=vertexX[vm-1]*swd+ox,my=vertexY[vm-1]*shd+oy-15;
            p.setPen(Qt::black);QFont f;f.setBold(true);f.setPointSize(10);p.setFont(f);
            int wm=curDist/WALK_SPEED_MPM;QString l=QString("%1m(%2min)").arg(curDist).arg(wm);
            p.fillRect(QRectF(mx-70,my-14,140,18),QColor(255,255,200,200));
            p.drawText(QRectF(mx-70,my-14,140,18),Qt::AlignCenter,l);}
    }
}

void Mainmap::mousePressEvent(QMouseEvent*e){if(e->button()==Qt::LeftButton){isDragging=true;lastPos=e->pos();}}
void Mainmap::mouseMoveEvent(QMouseEvent*e){if(isDragging){QPoint d=e->pos()-lastPos;offset+=d;lastPos=e->pos();
    if(width()-offset.x()>width()*scaleFactor)offset.setX(width()-width()*scaleFactor);
    if(offset.x()>0)offset.setX(0);if(height()-offset.y()>height()*scaleFactor)offset.setY(height()-height()*scaleFactor);
    if(offset.y()>0)offset.setY(0);update();}}
void Mainmap::mouseReleaseEvent(QMouseEvent*e){if(e->button()==Qt::LeftButton)isDragging=false;}
void Mainmap::wheelEvent(QWheelEvent*e){const double s=0.1;
    if(e->angleDelta().y()>0)scaleFactor+=s;else{if(width()-offset.x()<width()*(scaleFactor-s)&&height()-offset.y()<height()*(scaleFactor-s)){scaleFactor-=s;if(scaleFactor<1.0)scaleFactor=1.0;}}update();e->accept();}
