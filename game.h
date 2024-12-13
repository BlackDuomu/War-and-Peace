#ifndef GAME_H
#define GAME_H

#include<QObject>
#include<QGraphicsView>
#include<QGraphicsScene>
#include <QMimeData>
#include <QDrag>
#include <QMouseEvent>
#include <QWheelEvent>
#include <Qvector>
#include <QTimer>
#include <QGraphicsTextItem>
#include <QDate>
#include "province.h"
#include "troop.h"
#include "uniqueqpushbutton.h"
#include "musicplayer.h"
#include <QMatrix4x4>
#include "include/noise.h"
#include "ai.h"


class Game:public QGraphicsView
{
    Q_OBJECT
    public slots:
//    void timeTrick();
void touch(Province *p);
    void touch(Troop *t);
    void dateChange();
    void stopDate();
    void fastDate();
    void slowDate();
    void induction(Province *p);
    void troopMove(Province * p);
    void wheatherAttack(Troop *t);
public:

    Game(int width,int height,  musicPlayer * player) ;
    void aiInduce(Province *p);
    void aiMove(Troop * t,Province * p);
    void aiAttack(Troop * t1,Troop * t2);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event) ;
    void wheelEvent(QWheelEvent *event);
    void keyPressEvent(QKeyEvent *event);
    void setPosition();
    void checkPosition(QRectF rect);
    void checkTerrain();
    void checkMountainAndSea();
    void setDetails();
    QRandomGenerator generator;
    QMap<Troop *, Province *> location;
    QMap<Troop *, QVector<Province *>> path;
    QMap<Province *, QVector<short>> recruitTime;
    QMap<Troop *, QVector<short>> moveTime;
    QVector<QVector<int>> generateNoiseMatrix(int width, int height, int seed, int min, int max) ;
    void checkOccupation();
private:
    void clearDetailBar();
    musicPlayer * player;
    QString intToString(unsigned int n);
    QTimer * dateTimer;
    QDate gameDate;
    QGraphicsTextItem * dateText;
    Province * selectedProvince;
    Troop * selectedTroop;
    QGraphicsScene * scene;
    int width;
    int height;

    uniqueQPushButton * stopButton;
    QPointF m_initialMousePos;
    qreal m_scaleFactor ;
    qreal m_minScaleFactor;
    qreal m_maxScaleFactor;
    QGraphicsRectItem * up_boundary;
    QGraphicsRectItem * down_boundary;
    QVector<Province *> provinces;
    QVector<Troop *> troops;
    void setStatusBar();
    void changeStatusBar();
    void setShowDetails();
    void changeDetailBar();
    void move(Troop *);
    QVector<Province *> findWay(Province * begin,Province * end);
    QGraphicsRectItem * statusBar;
    QGraphicsRectItem *detailsBar;
    QGraphicsPixmapItem *attackIcon;
    QGraphicsPixmapItem *moneyIcon;
    QGraphicsPixmapItem *soldierIcon;
     int attackNum;
     int moneyNum;
     int taxNum;
     int populationNum;
     int growthNum;
    QGraphicsTextItem * attackText;
    QGraphicsTextItem * moneyText;
    QGraphicsTextItem * soldierText;
    QGraphicsTextItem * provincePopulationText;
    QGraphicsTextItem * provinceMoneyText;
    QGraphicsTextItem * provinceTaxText;
    QGraphicsTextItem * troopNumericalStrengthText;
    QGraphicsTextItem * troopAttackText;
    uniqueQPushButton * inductButton;
    QGraphicsTextItem * inductionText;
//    QProgressBar * inductionProgress;
    short selectedItem;// 0 is troop 1 is province
    QGraphicsRectItem * greenRect;
    QGraphicsRectItem * redRect;
    //int counter;
};

#endif // GAME_H
