#ifndef SEARCHRESULT_H
#define SEARCHRESULT_H

#include <QWidget>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QPushButton>
#include <vector>
#include <QString>
#include<QRegularExpression>
#include<QLabel>
#include<mybutton.h>
#include<mainmap.h>

namespace Ui {
class Searchresult;
}

class Searchresult : public QWidget
{
    Q_OBJECT

public:
    explicit Searchresult(const std::vector<QString>& buttonTexts,Mainmap*mptr, QWidget *parent = nullptr);
    ~Searchresult();
    void updateButtons(const std::vector<QString>& buttonTexts);

private:
    Ui::Searchresult *ui;
    QScrollArea* scrollArea;
    QWidget* contentWidget;
    QVBoxLayout* contentLayout;
    std::vector<mybutton*> buttons;
    double parentheight;
    Mainmap*mapptr;
};

#endif // SEARCHRESULT_H
