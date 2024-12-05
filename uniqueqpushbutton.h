#ifndef UNIQUEQPUSHBUTTON_H
#define UNIQUEQPUSHBUTTON_H

#include <QObject>
#include <QWidget>
#include<QPushButton>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>

class uniqueQPushButton:public QPushButton
{
    Q_OBJECT
public:
    uniqueQPushButton( QPixmap buttonImage,QGraphicsScene & scene,double ax,double ay,double aw,double ah);
    void setZValue(int z);
    void setPos(double ax,double ay,double aw,double ah);
    void deletePicture();
private:
    QGraphicsPixmapItem *image;
};

#endif // UNIQUEQPUSHBUTTON_H
