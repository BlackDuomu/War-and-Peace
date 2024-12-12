#ifndef PROVINCE_H
#define PROVINCE_H

#include <string>
#include <QObject>
#include <QWidget>
#include <QGraphicsPixmapItem>
#include <QPushButton>
#include <QGraphicsScene>
#include <QGraphicsColorizeEffect>
#include <QThread>
#include <QGraphicsScene>
#include <QRandomGenerator>
#include <QTime>
#include <map>
#include <QGraphicsPolygonItem>
#include <QPolygonF>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include "generalitempushbutton.h"




class Province:public QWidget
        {
  Q_OBJECT



private:

    //basic data

    int terrain; //1 foe plains 2 for hills 3 for mountains
    bool ifShow;
    int horizontalQuantity;
    //location



    //gaming data
    int province_x;
    int province_y;

    int province_leftX;
    int province_rightX;

    int province_width;
    int province_height;
    Province * province_leftUp;
    Province * province_Up;
    Province * province_rightUp;
    Province * province_rightDown;
    Province * province_leftDown;
    Province * province_Down;

    unsigned int province_growthRate;
    unsigned int growthLimit;
    unsigned int province_population;
    unsigned int province_money;
    unsigned int province_tax;
//    static int numberOfProvince;

    //appearance

    QGraphicsPixmapItem * picture;
    QGraphicsPixmapItem * leftPicture;
    QGraphicsPixmapItem * rightPicture;
    //functional data

//    QPushButton * leftButton;
//    QPushButton * rightButton;
    public:
            void changeMaster(QString name);
            void setPopulation(unsigned int population);
    void setMoney(unsigned int money);
            void changeProvince();
            QString name;
            //void creatBoard(const QBrush& color);
            void setDetail( QRandomGenerator & generator);
            bool findMajorityValue(const QVector<int>& values, int& majorityValue,int majorityCount);
            void terrainNormalization();
            void mountainAndSeaNormalization();
    QGraphicsPixmapItem * getPicture();
    unsigned int  population() const;
    unsigned int money() const;
    unsigned int tax() const;
    unsigned int growthRate();
    generalItemPushButton * button;
    int i;
    int j;

    int x() const;
    int y() const;

    int leftX() const;
    int rightX() const;

    int width() const;
    int height() const;
    Province * leftUp();
    Province * Up();
    Province * rightUp();
    Province * rightDown();
    Province * leftDown();
    Province * Down();
    int sceneWidth;
    int sceneHeight;

//    static QPixmap plains;
//    static QPixmap sea;
//    static QPixmap mountains;
    Province(int ax,int ay,int aw,QPixmap image,QGraphicsScene & scene,int t,int sw,int sh,int i,int j,int horizontalQuantity, QString name);
    Province();
    void hideProvince();
    void showProvince();
    void setLocation(Province * leftUpp,Province * Upp,Province * rightUpp,Province * rightDownn,Province * leftDownn,Province * Downn);
    int ifOut(QRectF rect);
    void changePosition(int position);
    void countDetails();
public slots:

    void showAroundProvince();
    void hideAroundProvince();
    void touch(/*Game &g*/);


};

#endif // PROVINCE_H
