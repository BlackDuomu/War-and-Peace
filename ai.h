#ifndef AI_H
#define AI_H
#include <QVector>
#include "game.h"
#include "province.h"
#include "troop.h"




class AI
{
public:
    AI(QVector<Province *> provinces,QVector<Troop *> troop,QVector<int> computer,QVector<int> player,Game *game);
    void findDangerProvince();
    void findBoundary(int num,int *index);
    void moveToDanger();
    void fire() ;
    void rehabilitate();
    void mobilize();
    void attack();
    void defense();
    bool analyse();
    void play(QVector<Province *> p,QVector<Troop *> t,QVector<int> c,QVector<int> g ,QMap<Troop *, Province *> location);
private:
    Game *game;
    QVector<Province *> provinces;
    QVector<Troop *> troops;
    QVector<int>  computer;
    QVector<int> player;
    QMap<Province *,int> dangerMap;
    QMap<Troop *, Province *> location;
//    int attackNum;
//    int moneyNum;
//    int populationNum;
};


#endif // AI_H
