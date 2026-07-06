#ifndef SCALEMAP_H
#define SCALEMAP_H

#include <QWidget>
#include<QHBoxlayout>
#include<QSlider>
#include<QLabel>
#include<QComboBox>
#include<QString>
class Mainmap;
class Scalemap : public QLabel
{
    Q_OBJECT
public:
    explicit Scalemap(Mainmap* m, QWidget *parent = nullptr);
    void updateExtentLabel(int value);
    void updataselect(int a, int b, int distanceMeters = 0);
private:
    QLabel* extent;
    QLabel*select;
    QComboBox* themeCombo;
    Mainmap* mmap;
};

#endif
