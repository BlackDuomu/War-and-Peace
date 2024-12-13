#include "ai.h"


const int costMoney=50000;
const int costPopulation=10000;
AI::AI(QVector<Province *> provinces,QVector<Troop *> troop,QVector<int> computer,QVector<int> player,Game *game)
:provinces(provinces),troops(troop),computer(computer),game(game){
    for(Province * province:provinces){
        dangerMap[province]=0;
    }
}

void AI::findDangerProvince() {
    for(Province * province:provinces){
                if(province->name=="AI"){
                    dangerMap[province]=1;
                }
                else {
                    dangerMap[province] = 5;
                    if(province->leftUp()!= nullptr) {
                       if( province->leftUp()->name=="AI") {
                           dangerMap[province]++;
                       }
                    }
                    if(province->leftDown()!= nullptr) {
                        if( province->leftDown()->name=="AI") {
                            dangerMap[province]++;
                        }
                    }
                    if(province->Down()!= nullptr) {
                        if( province->Down()->name=="AI") {
                            dangerMap[province]++;
                        }
                    }
                    if(province->Up()!= nullptr) {
                        if( province->Up()->name=="AI") {
                                dangerMap[province]++;

                        }
                    }
                    if(province->rightDown()!= nullptr) {
                        if( province->rightDown()->name=="AI") {
                            dangerMap[province]++;
                        }
                    }
                    if(province->rightUp()!= nullptr) {
                        if( province->rightUp()->name=="AI") {
                            dangerMap[province]++;
                        }
                    }
    }
    }
    for(Troop *troop:troops){
        if(troop->name=="user"){
            Province *province=location[troop];
            dangerMap[province]++;
            if(province->leftUp()!= nullptr) dangerMap[province->leftUp()]++;
            if(province->leftDown()!= nullptr) dangerMap[province->leftDown()]++;
            if(province->Down()!= nullptr) dangerMap[province->Down()]++;
            if(province->Up()!= nullptr) dangerMap[province->Up()]++;
            if(province->rightDown()!= nullptr) dangerMap[province->rightDown()]++;
            if(province->rightUp()!= nullptr) dangerMap[province->rightUp()]++;

        }
    }

}

//void AI::findBoundary(int num,int *index) {{
//        for(int i=0;i<num;i++){
//            for(int j=0;j<num;j++){
//                if(strcmp(map[j].belong,"AI")){
//                    index[i]=index[i]+abs(map[j].x-map[i].x)+abs(map[j].y-map[i].y);
//                }
//                else{
//                    index[i]=index[i]-abs(map[j].x-map[i].x)-abs(map[j].y-map[i].y);
//                }
//            }
//
//        }
//    }
//}

void AI::moveToDanger() {
        findDangerProvince();
    QVector<QPair<Province*, int>> sortedList;
    for (auto it = dangerMap.constBegin(); it != dangerMap.constEnd(); ++it) {
        sortedList.append(qMakePair(it.key(), it.value()));
    }

// Now sort by the values
    std::sort(sortedList.begin(), sortedList.end(), [](const QPair<QWidget*, int>& a, const QPair<QWidget*, int>& b) {
        return a.second < b.second; // Adjust the sorting logic as needed (ascending or descending)
    });
int times=0;
    for(Troop * troop:troops){
           if(troop->name=="AI"){
               game->aiMove(troop,sortedList[times].first);
               times++;
           }
       }

}

void AI::fire() {
   for(Troop * troop:troops){
       if(troop->name=="AI"){
           for(Troop * troop1:troops){
               if(troop1->name=="user"){
                   if(abs(troop->x()-troop1->x())+abs(troop->y()-troop1->y())<2*location[troop]->height()){
                       game->aiAttack(troop1,troop);
                   }
               }
           }

       }
   }
}

void AI::rehabilitate() {

}

void AI::mobilize() {
    int lastMoney=computer[1],lastPopulation=computer[2];
    for(Province *province:provinces){
        if(province->name=="AI"){
            if(lastMoney>=costMoney&&lastPopulation>=costPopulation&&province->leftUp()!= nullptr&&province->leftUp()->name=="user"){
                game->aiInduce(province->leftUp());
                lastMoney=lastMoney-costMoney;
                lastPopulation=lastPopulation-costPopulation;
            }
            if(lastMoney>=costMoney&&lastPopulation>=costPopulation&&province->leftDown()!= nullptr&&province->leftDown()->name=="user") {
                game->aiInduce(province->leftDown());
                lastMoney=lastMoney-costMoney;
                lastPopulation=lastPopulation-costPopulation;
            }
            if(lastMoney>=costMoney&&lastPopulation>=costPopulation&&province->Down()!= nullptr&&province->Down()->name=="user") {
                game->aiInduce(province->Down());
                lastMoney=lastMoney-costMoney;
                lastPopulation=lastPopulation-costPopulation;
            }
            if(lastMoney>=costMoney&&lastPopulation>=costPopulation&&province->Up()!= nullptr&&province->Up()->name=="user") {
                game->aiInduce(province->Up());
                lastMoney=lastMoney-costMoney;
                lastPopulation=lastPopulation-costPopulation;
            }
            if(lastMoney>=costMoney&&lastPopulation>=costPopulation&&province->rightDown()!= nullptr&&province->rightDown()->name=="user") {
                game->aiInduce(province->rightDown());
                lastMoney=lastMoney-costMoney;
                lastPopulation=lastPopulation-costPopulation;
            }
            if(lastMoney>=costMoney&&lastPopulation>=costPopulation&&province->rightUp()!= nullptr&&province->rightUp()->name=="user"){
                game->aiInduce(province->rightUp());
                lastMoney=lastMoney-costMoney;
                lastPopulation=lastPopulation-costPopulation;
            }
        }
    }
}

void AI::attack() {
    {
        if(computer[1]>=costMoney&& computer[2]>=costPopulation){
            mobilize();
        }

        moveToDanger();
        fire();

    }
}

void AI::defense() {
    {
        if(computer[1]>=costMoney&& computer[2]>=costPopulation){
            mobilize();
        }
        else{
            rehabilitate();
        }
    }
}

bool AI::analyse() {
    int AICity=0,playerCity=0;
    for(Province * province:provinces){
        if(province->name=="AI"){
            AICity++;
        }
        else if(province->name=="user"){
            playerCity++;
        }
        }
    if(playerCity<50){
        return true;
    }
    if( (player[1]-computer[1])*10+player[2]-computer[2]+(player[0]-computer[0])*100>=0||AICity<10){
        return false;
    }//while player is strong
    return  true;
}

void AI::play(QVector<Province *> p,QVector<Troop *> t,QVector<int> c,QVector<int> g,QMap<Troop *, Province *> l) {
    {
        provinces=std::move(p);
        troops=std::move(t);
        computer=std::move(c);
        player=std::move(g);
        location=std::move(l);
        if(analyse()){
            attack();
        }
        else{
            defense();
        }

    }
}
