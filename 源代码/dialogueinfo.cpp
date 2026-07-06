#include "dialogueinfo.h"
#include "ui_dialogueinfo.h"
#include <QPainter>
#include <QPixmap>
#include <QLabel>

//sitename为传进来的地点名字，siteinfo是传进来的地点介绍，picture为传进来的地点图片
Dialogueinfo:: Dialogueinfo(QString sitename,string siteinfo,QPixmap*picture,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialogueinfo)
{
    ui->setupUi(this);
    ui->label->setText(QString("<h2>%1</h2>").arg(sitename));
    ui->text->setText(QString::fromStdString(siteinfo));
    setWindowIcon(QIcon(":/pku.png"));
    ui->text->setFont(QFont("STFangsong", 16));
    QFontMetrics fm(ui->text->font());
    int twoChineseWidth = fm.horizontalAdvance("中文");
    ui->text->setTabStopDistance(twoChineseWidth);
    ui->text->setStyleSheet("QTextBrowser { line-height: 2.0; }");
    if (picture && !picture->isNull()) {
        QSize size = ui->pic->size();
        QPixmap sized(size);
        sized.fill(Qt::transparent);
        QRect sourceRect;
        QPixmap scaled = picture->scaled(ui->pic->size(),
                                            Qt::KeepAspectRatio,
                                            Qt::SmoothTransformation);
        if (scaled.width() * size.height() > scaled.height() * size.width()) {
            int width = scaled.height() * size.width() / size.height();
            sourceRect = QRect((scaled.width() - width) / 2, 0, width, scaled.height());
        } else {
            int height = scaled.width() * size.height() / size.width();
            sourceRect = QRect(0, (scaled.height() - height) / 2, scaled.width(), height);
        }

        QPainter painter(&sized);
        painter.drawPixmap(sized.rect(), scaled, sourceRect);
        painter.end();

        ui->pic->setPixmap(sized);
        ui->pic->setAlignment(Qt::AlignCenter);
    }
    else {
        ui->pic->setStyleSheet("background-color:transparent;border:none;");
    }
}

Dialogueinfo::~Dialogueinfo()
{
    delete ui;
}
