#ifndef SITEDATA_H
#define SITEDATA_H
#include<QString>
#include<string>
#include<QLabel>
#include<QPixmap>
#include<map>
#include<vector>
#include<cmath>
#include<cstdio>

class Site{public:
    double xleft,yleft,w,h; int id; QLabel*showlabel;
    Site(double x1,double y1,double ww,double hh,int i,QLabel*t):showlabel(t)
    {xleft=x1;yleft=y1;w=ww;h=hh;id=i;}
};
class Mainmap; class MainWindow;

inline double Xleft[100]={0.26,0.14,0.28,0.32,0.22,0.52,0.5,0.5,0.78,0.39,0.47,0.53,0.48,0.557,0.64,0.84,0.85};
inline double Yleft[100]={0.3,0.4,0.43,0.53,0.55,0.14,0.25,0.35,0.25,0.55,0.54,0.53,0.66,0.652,0.78,0.57,0.66};
inline double ww[100]={0.08,0.08,0.08,0.04,0.08,0.08,0.06,0.1,0.1,0.04,0.04,0.05,0.05,0.03,0.05,0.08,0.08};
inline double hh[100]={0.07,0.07,0.08,0.08,0.08,0.08,0.04,0.08,0.08,0.1,0.07,0.07,0.07,0.05,0.07,0.07,0.06};
inline QString sitename[100]={"蔚秀园","承泽园","畅春园","畅春新园","畅春新园公园",
    "朗润园","镜春园","未名湖","燕东园","勺园","静园","图书馆","燕南园","百周年纪念讲堂",
    "五四体育场","中关园","中关新园"};
inline int sitenum=17;
inline std::string infotext[100]={};
inline QPixmap*infopicture[100]={nullptr};
inline std::map<QString,Site*>mapdata;
inline double siteCX(int i){return Xleft[i]+ww[i]/2.0;}
inline double siteCY(int i){return Yleft[i]+hh[i]/2.0;}

// ====== 路标点 ======
struct RoadPt { double x,y; };
inline RoadPt roadPts[] = {
// === 0-72: 73个原始路标点(中部+南部, 已验证沿白路排列) ===
{0.5927,0.5636},{0.5927,0.6067},{0.5263,0.6067},{0.5263,0.6191},{0.4357,0.6191},
{0.5972,0.6810},{0.6036,0.8251},{0.6281,0.8251},
{0.5034,0.6510},{0.5034,0.4833},{0.5188,0.4930},{0.5316,0.4803},{0.5361,0.4461},
{0.5037,0.6529},{0.5037,0.5782},
{0.6278,0.8251},{0.5687,0.8262},{0.5651,0.7433},{0.4694,0.7485},{0.4340,0.7024},{0.4340,0.6067},
{0.5793,0.2547},{0.5793,0.2007},
{0.5941,0.5628},{0.5941,0.6318},{0.5165,0.6465},
{0.5344,0.6461},{0.5882,0.7073},
{0.5827,0.2228},{0.5827,0.3395},{0.5988,0.3500},{0.6044,0.4469},{0.6354,0.5091},{0.6451,0.7703},
{0.5165,0.6461},{0.5969,0.6322},{0.6033,0.8247},{0.6284,0.8247},
{0.4323,0.6097},{0.4323,0.5339},{0.5428,0.5242},{0.5523,0.4953},{0.6153,0.4953},{0.6184,0.4791},{0.6025,0.4341},
{0.5813,0.2611},{0.5857,0.3410},
{0.5032,0.5759},{0.5032,0.4810},{0.4753,0.4397},{0.5006,0.4292},
{0.6027,0.4360},{0.6331,0.5043},{0.6370,0.5590},{0.5921,0.5632},{0.5986,0.7028},
{0.6446,0.7771},
{0.4338,0.6041},{0.4360,0.6484},{0.5515,0.6462},{0.5531,0.7077},{0.5883,0.7054},
{0.4312,0.5343},{0.5813,0.5197},{0.5788,0.4934},{0.6251,0.4931},{0.6036,0.4368},{0.6047,0.3794},{0.5808,0.3178},{0.5777,0.2169},
{0.5818,0.2844},
{0.4346,0.6218},{0.4912,0.6210},

// === 73-162: 新增路标点 ===
// -- NW主干(73-90): 勺园→畅春新园→畅春园→承泽园→承泽园西 --
{0.42,0.605},{0.40,0.602},{0.38,0.597},{0.36,0.590},{0.35,0.583},
{0.345,0.576},{0.342,0.568},{0.338,0.560},{0.332,0.552},{0.325,0.544},
{0.318,0.536},{0.310,0.528},{0.300,0.518},{0.290,0.508},{0.275,0.498},
{0.260,0.490},{0.245,0.482},{0.230,0.475},{0.215,0.468},{0.200,0.460},
{0.185,0.453},{0.170,0.448},

// -- 蔚秀园支路(91-101): 畅春园岔口→蔚秀园 --
{0.300,0.516},{0.300,0.505},{0.300,0.492},{0.300,0.478},
{0.300,0.464},{0.300,0.450},{0.300,0.436},{0.300,0.422},
{0.300,0.408},{0.300,0.394},{0.300,0.380},{0.300,0.366},
{0.300,0.352},{0.300,0.340},

// -- 畅春新园公园支路(102-110): 畅春新园→畅春新园公园 --
{0.340,0.566},{0.330,0.570},{0.318,0.573},{0.306,0.576},
{0.294,0.579},{0.282,0.582},{0.270,0.585},{0.258,0.588},
{0.248,0.590},

// -- 东区路网(精确像素坐标换算) --
// 中关村北大街 N→S (x≈0.742), 15个点
{0.742,0.200},{0.742,0.225},{0.742,0.260},{0.742,0.300},{0.742,0.340},
{0.742,0.380},{0.742,0.420},{0.742,0.460},{0.742,0.488},{0.742,0.520},
{0.742,0.555},{0.742,0.600},{0.742,0.640},{0.742,0.675},{0.742,0.720},
{0.742,0.770},{0.742,0.820},{0.742,0.863},
// 成府路 W→E (y≈0.548), 8个点
{0.697,0.548},{0.710,0.548},{0.725,0.548},{0.742,0.548},
{0.770,0.548},{0.800,0.548},{0.837,0.548},{0.880,0.548},{0.920,0.548},{0.948,0.548},
// 科学路 W→E (y≈0.555), 5个点
{0.544,0.555},{0.575,0.555},{0.610,0.555},{0.642,0.555},{0.680,0.555},{0.715,0.555},
// 东门(单一控制点) + 连接
{0.739,0.555},
// 东南门(单一控制点) + 连接
{0.739,0.675},
// 东侧门(单一控制点) + 连接
{0.739,0.488},
// 燕东园→中关村北大街连接
{0.830,0.300},{0.790,0.300},
// 中关园→中关村北大街连接
{0.880,0.600},{0.810,0.600},
// 中关新园→中关村北大街连接
{0.890,0.680},{0.810,0.675},
// 五四→成府路连接
{0.660,0.660},{0.680,0.600},{0.690,0.570},
};

inline const int RPCOUNT = sizeof(roadPts)/sizeof(roadPts[0]);
inline const int VertexNum = 17 + RPCOUNT;
inline int siteToVertex(int s){return s+1;}
inline int rpToVertex(int i){return 18+i;}

inline double vertexX[300], vertexY[300];
inline const char* vertexName[300];
static char _vn[300][32];
struct VI{VI(){
    for(int i=0;i<sitenum;i++){vertexX[i]=siteCX(i);vertexY[i]=siteCY(i);
        strcpy(_vn[i],sitename[i].toStdString().c_str());vertexName[i]=_vn[i];}
    for(int i=0;i<RPCOUNT;i++){vertexX[17+i]=roadPts[i].x;vertexY[17+i]=roadPts[i].y;
        snprintf(_vn[17+i],32,"W%d",i);vertexName[17+i]=_vn[17+i];}
}};
static VI _vi;

struct Edge { int from,to,dist; };
inline int D(double x1,double y1,double x2,double y2){
    return (int)(sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2))*3000);}

// 道路链: 连续路标点序列
struct Chain { const int* p; int n; };
// 原19条链(中部) - 保持不变
static const int C0[]={0,1,2,3,4},C1[]={5,6,7},C2[]={8,9,10,11,12},C3[]={13,14};
static const int C4[]={15,16,17,18,19,20},C5[]={21,22},C6[]={23,24,25},C7[]={26,27};
static const int C8[]={28,29,30,31,32,33},C9[]={34,35,36,37};
static const int C10[]={38,39,40,41,42,43,44},C11[]={45,46},C12[]={47,48,49,50};
static const int C13[]={51,52,53,54,55},C14[]={52,56},C15[]={57,58,59,60,61};
static const int C16[]={57,62,63,64,65,66,67,68,69},C17[]={68,70},C18[]={71,72};

// NW链 (73-117) - 已修正物理索引
static const int Cnw[]={20,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94}; // NW主干 (共22点)
static const int Cwx[]={84,95,96,97,98,99,100,101,102,103,104,105,106,107,108}; // 蔚秀园支路 (从84连接到95-108)
static const int Cgy[]={80,109,110,111,112,113,114,115,116,117}; // 畅春新园公园 (从80连接到109-117)
static const int CnwBr1[]={20,73},CnwBr2[]={94,95}; // 桥梁

// 东区链: 中关村北大街+成府路+东门+科学路(精确坐标)
static const int Czgc[]={118,119,120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,135}; // 中关村北大街(18)
static const int Ccf[]={136,137,138,139,140,141,142,143,144,145};  // 成府路(10)
static const int Ckx[]={146,147,148,149,150,151};                   // 科学路(6)
static const int Cydy[]={121,155,156,122};                          // 燕东园→中关村北大街
static const int Czgy[]={129,157,158,130};                          // 中关园→中关村北大街
static const int Czgx[]={132,159,160,133};                          // 中关新园→中关村北大街
static const int Cwscf[]={33,161,162,163,136};                      // 五四→成府路西端
static const int EBr1[]={128,152},EBr2[]={133,153},EBr3[]={126,154}; // 东门/东南门/东侧门
static const int Edmkx[]={152,151};                                 // 东门↔科学路
// 关键横向桥接(避免绕行未名湖)
static const int X1[]={146,40};   // 科学路西端↔C10链(连接勺园/静园/图书馆)
static const int X2[]={51,31};    // C13↔C8 (未名湖东↔五四北, 距离极近)
static const int X3[]={127,31};   // 中关村北大街(中段)↔C8 (东→中部直连)
static const int X4[]={128,52};   // 中关村北大街(东门)↔C13 (东→图书馆直连)

// 跨区桥梁
static const int Br1[]={14,47},Br2[]={25,34},Br3[]={7,37},Br4[]={4,20},Br5[]={20,38};
static const int Br6[]={20,57},Br7[]={4,71},Br8[]={54,0},Br9[]={56,33};

inline Chain chains[] = {
    {C0,5},{C1,3},{C2,5},{C3,2},{C4,6},{C5,2},{C6,3},{C7,2},{C8,6},{C9,4},
    {C10,7},{C11,2},{C12,4},{C13,5},{C14,2},{C15,5},{C16,9},{C17,2},{C18,2},
    {Cnw,23},{Cwx,15},{Cgy,10},{CnwBr1,2},{CnwBr2,2},
    {Czgc,18},{Ccf,10},{Ckx,6},{Cydy,4},{Czgy,4},{Czgx,4},{Cwscf,5},{EBr1,2},{EBr2,2},{EBr3,2},{Edmkx,2},{X1,2},{X2,2},{X3,2},{X4,2},
    {Br1,2},{Br2,2},{Br3,2},{Br4,2},{Br5,2},{Br6,2},{Br7,2},{Br8,2},{Br9,2},
    };
inline const int NCHAIN = sizeof(chains)/sizeof(chains[0]);

// 站点入口 - 已根据物理偏移修正对应的路口索引
struct SiteLink { int site; int rps[6]; int n; };
inline SiteLink siteLinks[17]={
    {0,{107,106,104,101,-1,-1},4},     // 蔚秀园 (原97~103修正为101~107)
    {1,{92,91,89,88,86,-1},5},        // 承泽园 (属NW主干，无新增偏移)
    {2,{84,85,86,95,82,-1},5},        // 畅春园
    {3,{78,79,80,113,112,77},6},      // 畅春新园 (原105,106修正为112,113)
    {4,{116,117,115,114,113,-1},5},   // 畅春新园公园 (原106~110修正为113~117)
    {5,{22,21,28,69,29,68},6},        // 朗润园
    {6,{22,45,70,46,21,-1},5},        // 镜春园
    {7,{12,46,50,44,51,146},6},       // 未名湖 (接科学路西端)
    {8,{155,156,121,122,126,154},6},  // 燕东园 (中关村北大街/东侧门)
    {9,{20,38,57,71,73,4},6},         // 勺园
    {10,{14,47,72,48,39,49},6},       // 静园
    {11,{0,23,54,53,41,25},6},        // 图书馆
    {12,{8,13,25,26,34,24},6},        // 燕南园
    {13,{5,27,61,55,60,59},6},        // 百周年纪念讲堂
    {14,{7,33,37,56,161,136},6},      // 五四体育场 (接成府路连接)
    {15,{157,158,129,130,141,142},6}, // 中关园 (中关村北大街/成府路)
    {16,{159,160,132,133,144,-1},5},  // 中关新园 (中关村北大街/成府路)
};

inline Edge* edgeTable=nullptr;
inline int edgeCount=0;
inline void buildGraph(){
    edgeTable=new Edge[1000]; int e=0;
    for(int c=0;c<NCHAIN;c++){
        for(int i=0;i<chains[c].n-1;i++){
            int a=chains[c].p[i], b=chains[c].p[i+1];
            edgeTable[e++]={rpToVertex(a),rpToVertex(b),
                D(roadPts[a].x,roadPts[a].y,roadPts[b].x,roadPts[b].y)};
        }
    }
    // 自动连接距离<0.005的跨链路标点
    for(int i=0;i<RPCOUNT;i++){
        for(int j=i+1;j<RPCOUNT;j++){
            double dx=roadPts[i].x-roadPts[j].x, dy=roadPts[i].y-roadPts[j].y;
            if(sqrt(dx*dx+dy*dy)<0.005){
                bool same=false;
                for(int c=0;c<NCHAIN&&!same;c++)
                    for(int k=0;k<chains[c].n-1&&!same;k++)
                        if((chains[c].p[k]==i&&chains[c].p[k+1]==j)||
                           (chains[c].p[k]==j&&chains[c].p[k+1]==i)) same=true;
                if(!same) edgeTable[e++]={rpToVertex(i),rpToVertex(j),
                    D(roadPts[i].x,roadPts[i].y,roadPts[j].x,roadPts[j].y)};
            }
        }
    }
    for(int s=0;s<sitenum;s++){
        int sv=siteToVertex(s); double sx=siteCX(s),sy=siteCY(s);
        for(int k=0;k<siteLinks[s].n;k++){
            int ri=siteLinks[s].rps[k]; if(ri<0)continue;
            edgeTable[e++]={sv,rpToVertex(ri),D(sx,sy,roadPts[ri].x,roadPts[ri].y)};
        }
    }
    edgeCount=e;
}

#define WALK_SPEED_MPM 80
#define BIKE_SPEED_MPM 250

enum class SiteCategory{Landscape,Academic,Residential,Sports,Cultural,Dining,Park};
inline SiteCategory siteCategory[17]={SiteCategory::Residential,SiteCategory::Residential,
    SiteCategory::Landscape,SiteCategory::Residential,SiteCategory::Park,
    SiteCategory::Residential,SiteCategory::Landscape,SiteCategory::Landscape,
    SiteCategory::Residential,SiteCategory::Dining,SiteCategory::Landscape,
    SiteCategory::Academic,SiteCategory::Residential,SiteCategory::Cultural,
    SiteCategory::Sports,SiteCategory::Residential,SiteCategory::Residential};
inline QString categoryDisplayName(SiteCategory c){switch(c){
    case SiteCategory::Landscape:return"园林景观";case SiteCategory::Academic:return"图书馆/自习";
    case SiteCategory::Residential:return"住宅区";case SiteCategory::Sports:return"体育场所";
    case SiteCategory::Cultural:return"文化场馆";case SiteCategory::Dining:return"食堂/餐饮";
    case SiteCategory::Park:return"公园";default:return"未知";}}
#endif
