#ifndef TROOP_H
#define TROOP_H

#include <QObject>
#include <QWidget>
#include <QGraphicsPixmapItem>
#include <QPushButton>
#include <QGraphicsScene>

class Troop:public QWidget
{
Q_OBJECT
public:
    Troop(int ax,int ay,int aw,int ah,QGraphicsScene & scene,QPixmap image);
    QPushButton * button;
    QGraphicsPixmapItem * getPicture();
private:
    int x;
    int y;
    int width;
    int height;
    QGraphicsPixmapItem * picture;

public slots:
    void touch();
};

#endif // TROOP_H
