#ifndef TROOP_H
#define TROOP_H

#include <QObject>
#include <QWidget>
#include <QGraphicsPixmapItem>
#include <QPushButton>
#include <QGraphicsScene>
#include "generalitempushbutton.h"
#include <QGraphicsProxyWidget>
class Troop:public QWidget
{
Q_OBJECT
public:
    QVector<Troop *> attack(Troop *t1,Troop *t2);
    QString name;
    Troop(int ax,int ay,int aw,int ah,QGraphicsScene & scene,QPixmap image,int horizontalQuantity,QString name);
    ~Troop();
    generalItemPushButton * button;
    QGraphicsPixmapItem * getPicture();
    int numericalStrength() const;
    int attack() const;
    void changePosition(int position);
    void setPosition(int x,int y);
    int x() const;
    int y() const;
    int leftX() const;
    int rightX() const;
    int width();
    int height();
    bool isOccupy;
private:
    QGraphicsScene scene;
    QVector<QGraphicsProxyWidget *> proxyWidget;
    int troop_x;
    int troop_y;
    int troop_leftX;
    int troop_rightX;
    int troop_width;
    int troop_height;
    int troop_numericalStrength;
    int troop_attack;
    QGraphicsPixmapItem * picture;
    QGraphicsPixmapItem * leftPicture ;
    QGraphicsPixmapItem * rightPicture ;
    int horizontalQuantity;
    void showTroop();

public slots:
    void touch();
};

#endif // TROOP_H
