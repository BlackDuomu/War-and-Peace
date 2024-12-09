#ifndef TROOP_H
#define TROOP_H

#include <QObject>
#include <QWidget>
#include <QGraphicsPixmapItem>
#include <QPushButton>
#include <QGraphicsScene>
#include "generalitempushbutton.h"
class Troop:public QWidget
{
Q_OBJECT
public:
    Troop(int ax,int ay,int aw,int ah,QGraphicsScene & scene,QPixmap image,int horizontalQuantity);
    generalItemPushButton * button;
    QGraphicsPixmapItem * getPicture();
    unsigned int numericalStrength() const;
    unsigned int attack() const;
    void changePosition(int position);
    void setPosition(int x,int y);
    int x() const;
    int y() const;
    int leftX() const;
    int rightX() const;
    int width();
    int height();
private:
    int troop_x;
    int troop_y;
    int troop_leftX;
    int troop_rightX;
    int troop_width;
    int troop_height;
    unsigned int troop_numericalStrength;
    unsigned int troop_attack;
    QGraphicsPixmapItem * picture;
    QGraphicsPixmapItem * leftPicture ;
    QGraphicsPixmapItem * rightPicture ;
    int horizontalQuantity;
    void showTroop();

public slots:
    void touch();
};

#endif // TROOP_H
