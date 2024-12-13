#include "game.h"

const int costMoney=50000;
const int costPopulation=10000;
inline int positionToNumber(int x,int y,int rowNum){
return y*rowNum+x;
}
const int rowNum=20;
const int columnNum=44;
const int judgeNum=positionToNumber(rowNum/2,columnNum/2,rowNum);
Game::Game(int width,int height,musicPlayer * player):width(width),height(height),player(player) {
    //initialize

   generator= QRandomGenerator(QTime::currentTime().msec());
   selectedItem=-1;
    selectedProvince = nullptr;
    selectedTroop = nullptr;
    provincePopulationText= nullptr;
    provinceMoneyText= nullptr;
     provinceTaxText= nullptr;
    inductButton= nullptr;
    inductionText= nullptr;
    troopNumericalStrengthText=nullptr;
    troopAttackText=nullptr;
    gameDate= QDate::currentDate();

    //counter = 0;
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scaleFactor = 0.8;//0.5ppppppppp
    m_minScaleFactor = 0.4;
    m_maxScaleFactor = 1.0;
    QTransform * transform = new QTransform;
    transform->scale(m_scaleFactor, m_scaleFactor);
    this->setTransform(* transform);
    delete transform;

    scene = new QGraphicsScene;
    setScene(scene);
    scene->setSceneRect(0,0,width,height);

    //set province

    // 120:100
    srand(time(nullptr));
   // Province * p = new Province( 0,0,120,QPixmap("E:/C&C++/Qt/NationalWar/res/province/1.png"),* scene,3,width,height,0,0,rowNum);
    for(int i=0;i<columnNum;i++){
        for(int j=0;j<rowNum;j++) {
            // Seed the generator
            QString gamer;
            if(j<rowNum/2) gamer="user";
            else gamer="AI";
            int tem = rand() % 6 + 1;
            QString name = QString::number(tem);
            QString terrain = "E:/C&C++/Qt/NationalWar/res/province/" + name + ".png";
//            std::string terrain;
//            if(j<10)   terrain="E:/C&C++/Qt/NationalWar/res/province/"+std::to_string(1)+".png";
//            else     terrain="E:/C&C++/Qt/NationalWar/res/province/"+std::to_string(2)+".png";
            if (i == 0 || i == 1 || i == 2 || i == columnNum - 3 || i == columnNum - 2 || i == columnNum - 1 ||
                j == 1)
                terrain = "E:/C&C++/Qt/NationalWar/res/province/" + QString::number(3) + ".png";
            provinces.append(new Province((j - 5) * 120 * 3 / 2 + (i % 2) * 120 * 3 / 4, (i - 11) * 100 / 2, 120,
                                          QPixmap(terrain),
                                          *scene, tem, width, height, i, j, rowNum,gamer));
            connect(provinces[positionToNumber(j, i, rowNum)]->button, &generalItemPushButton::clicked, [=]() {
                touch(provinces[positionToNumber(j, i, rowNum)]);
            });
            connect(provinces[positionToNumber(j, i, rowNum)]->button, &generalItemPushButton::rightClicked, [=]() {
                troopMove(provinces[positionToNumber(j, i, rowNum)]);
            });
            recruitTime[provinces.last()].append(1);
            recruitTime[provinces.last()].append(1);
        }
    }
    setPosition();

//set boundary
  //up
    up_boundary = new QGraphicsRectItem(provinces[0]->leftX()-provinces[0]->width()/2.0, provinces[0]->y()-provinces[0]->height(), provinces[rowNum-1]->rightX()-provinces[0]->leftX()+provinces[0]->width(), provinces[0]->height());
    up_boundary->setBrush(QColorConstants::Svg::brown);
    up_boundary->setZValue(12);
    scene->addItem(up_boundary);
    up_boundary->show();

  //down
    down_boundary = new QGraphicsRectItem(provinces[0]->leftX()-provinces[0]->width()/2.0, provinces[positionToNumber(0,columnNum-1,rowNum)]->y(), provinces[rowNum-1]->rightX()-provinces[0]->leftX()+provinces[0]->width(), provinces[0]->height());
    down_boundary->setBrush(QColorConstants::Svg::brown); // Set the fill color
    down_boundary->setZValue(12);
//    rectItem->setPen(QPen(Qt::black, 2)); // Set the outline color and width
    scene->addItem(down_boundary);
    down_boundary->show();

    //set time change

    dateTimer = new QTimer();
    dateTimer->start(1000);
    connect(dateTimer, SIGNAL(timeout()),this, SLOT(dateChange()));
    stopDate();

// normalize terrain
    for(int i=0;i<5;i++){
        checkTerrain();

    }
    for(int i=0;i<20;i++){
        checkMountainAndSea();
    }

    //set province details

    setDetails();



//set statusbar

    attackNum=0;
    moneyNum=0;
    taxNum=0;
    populationNum=0;
    growthNum=0;
    setStatusBar();
    setShowDetails();
    //test position

//const int time=10;
//    QTimer * timer = new QTimer;
//    timer->start(time);
//    connect(timer, SIGNAL(timeout()),this,SLOT(timeTrick()));









 //Troop * t = new Troop(provinces[judgeNum]->x(),provinces[judgeNum]->y(),provinces[judgeNum]->width(),provinces[judgeNum]->height(),* scene,QPixmap("E:/C&C++/Qt/NationalWar/res/troop/tank.png"));
//QPushButton *b=new QPushButton;
//scene->addWidget(b);
//    QPushButton * t = new QPushButton();
//    scene->addWidget(t);
//    t->setGeometry(1000,1000,100,100);
//       t-> setStyleSheet("background-color: red;");
//    t->setText("FUCK YOU");
//    t->show();


    for(Province * province : provinces){
       province-> changeProvince();
    }

}

void Game::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        m_initialMousePos = event->pos();
    }

}

void Game::mouseMoveEvent(QMouseEvent *event) {

        if (event->buttons() == Qt::LeftButton) {

            QPointF delta =  m_initialMousePos-event->pos() ;
            QRectF rect = sceneRect();
            rect.translate(delta/m_scaleFactor);
            setSceneRect(rect);
            m_initialMousePos = event->pos();
//            QTransform * transform = new QTransform;
//            transform->scale(1.0, 1.0);
            QRect viewportRect = viewport()->rect();
            QRectF visibleSceneRect = mapToScene(viewportRect).boundingRect();
//            qDebug()<<provinces[judgeNum]->x<<" "<<provinces[judgeNum]->y<<" "<<visibleSceneRect;

            checkPosition(visibleSceneRect);
            changeStatusBar();
            changeDetailBar();
        }



}

void Game::wheelEvent(QWheelEvent *event) {
    const int n = 105;
    double delta = event->angleDelta().y();

    if (delta > 0) {
        // Zoom in
        m_scaleFactor = m_scaleFactor * delta/n;
        if (m_scaleFactor > m_maxScaleFactor) {
            m_scaleFactor = m_maxScaleFactor;
        }
    } else {
        // Zoom out
        m_scaleFactor= - m_scaleFactor / delta*n;
        if (m_scaleFactor < m_minScaleFactor) {
            m_scaleFactor = m_minScaleFactor;
        }
    }
    //set origin

//    QPointF centerPoint = mapToScene(QCursor::pos());
//    qDebug()<<QCursor::pos();
//    QRectF rect = sceneRect();
//    rect.translate(centerPoint);
//    setSceneRect(rect);
//    QTransform * transformCenter = new QTransform;
//    transformCenter->translate(-centerPoint.x(), -centerPoint.y());
//    this->setTransform(* transformCenter);

//    change size

    QTransform * transform = new QTransform;
    transform->scale(m_scaleFactor, m_scaleFactor);
    this->setTransform(* transform);
    delete transform;

    //set back

//    rect.translate(-centerPoint);
//    setSceneRect(rect);
//    transformCenter->translate(centerPoint.x(), centerPoint.y());
//    this->setTransform(* transformCenter);
    changeStatusBar();
    changeDetailBar();
    }

void Game::keyPressEvent(QKeyEvent *event) {
    switch( event->key()) {
        case Qt::Key_Space:
            stopDate();
            break;
        case Qt::Key_Up   :
            fastDate();
            break;
        case Qt::Key_Down:
            slowDate();
            break;
        case Qt::Key_C:
            clearDetailBar();
            break;


    }
}


void Game::setPosition() {
    for(int y=0;y<columnNum;y++){
        for(int x=0;x<rowNum;x++) {


            Province * leftUp = nullptr;
            Province * Up = nullptr;
            Province* rightUp = nullptr;
            Province* rightDown= nullptr;
            Province* leftDown= nullptr ;
            Province* Down= nullptr;

            if((x - !(y % 2)<0)||(x - !(y % 2)>19)||(y - 1<0)||(y - 1>43)){
                if(y==0){

                }
                else{
                    leftUp = provinces[positionToNumber(19,y-1, rowNum)];
                }
            }
            else{
                leftUp = provinces[positionToNumber(x - !(y % 2), y - 1, rowNum)];
            }
            if(x<0||x>19||y - 2<0||y - 2>43){

            }
            else{
                Up = provinces[positionToNumber(x, y - 2, rowNum)];
            }
            if(x + 1 - !(y % 2)<0||x + 1 - !(y % 2)>19||y - 1<0||y - 1>43){
                if(y==0){

                }
                else{
                    rightUp = provinces[positionToNumber(0, y - 1, rowNum)];
                }
            }
            else{
                rightUp = provinces[positionToNumber(x + 1 - !(y % 2), y - 1, rowNum)];
            }
            if(x + 1 - !(y % 2)<0||x + 1 - !(y % 2)>19||y + 1<0||y + 1>43){
                if(y==43){}
                else{ rightUp = provinces[positionToNumber(0, y + 1, rowNum)]; }
            }
            else{
                rightDown = provinces[positionToNumber(x + 1 - !(y % 2), y + 1, rowNum)];
            }

            if(x<0||x>19||y + 2<0||y + 2>43){

            }
            else{
                Down = provinces[positionToNumber(x, y + 2, rowNum)];
            }
            if(x - !(y % 2)<0||x - !(y % 2)>19||y + 1<0||y + 1>43){
                if(y==43){}
                else{
                    leftDown = provinces[positionToNumber(19,y+1, rowNum)];}

            }
            else{
                leftDown = provinces[positionToNumber(x - !(y % 2), y + 1, rowNum)];
            }












            provinces[positionToNumber(x,y,rowNum)]->setLocation(leftUp,Up,rightUp,rightDown,leftDown,Down);
//            provinces[positionToNumber(x,y,rowNum)]->ifOut();

        }
    }
}

void Game::checkPosition( QRectF rect) {


if(!rect.contains(provinces[judgeNum]->x(),provinces[judgeNum]->y())){

    int position;
//    qDebug()<<"left:"<<rect.left();
//    qDebug()<<"right:"<<rect.right();
    if(rect.left()>provinces[judgeNum]->x()){
        position=0;//left

//         qDebug()<<"left "<<provinces[judgeNum]->x<<" "<<rect.left();

    }

    if(rect.right()<provinces[judgeNum]->x()){
//        qDebug()<<"right"<<provinces[judgeNum]->x<<" "<<rect.right();
        position=1;//right
    }
    for (auto & province : provinces) {
        province->changePosition(position);

    }
    for (auto & troop : troops) {
       troop->changePosition(position) ;
    }

    up_boundary->setRect(provinces[0]->leftX()-provinces[0]->width()/2.0, provinces[0]->y()-provinces[0]->height(), provinces[rowNum-1]->rightX()-provinces[0]->leftX()+provinces[0]->width(), provinces[0]->height());
    down_boundary->setRect(provinces[0]->leftX()-provinces[0]->width()/2.0, provinces[positionToNumber(0,columnNum-1,rowNum)]->y(), provinces[rowNum-1]->rightX()-provinces[0]->leftX()+provinces[0]->width(), provinces[0]->height());
//    qDebug()<<"after left "<<provinces[judgeNum]->x<<" "<<rect.left();
//    qDebug()<<"after right"<<provinces[judgeNum]->x<<" "<<rect.right();
//    provinces[450]->hideAroundProvince();
}
}

//void Game::timeTrick() {
//
//    if(counter/2>=provinces.size()) return;
////    qDebug()<<counter<<"\n"<<counter%2<<"\n"<<counter/2<<"no";
//if(!(counter%2)){
//    provinces[counter/2]->hideAroundProvince();
//    qDebug()<<"hide "<<counter/2;
//}
//else{
//    provinces[counter/2]->showAroundProvince();
//    qDebug()<<"show "<<counter/2;
//}
//counter++;
//}

void Game::setStatusBar() {
    for(Province * province : provinces){
        if(province->name=="user") {
        populationNum=populationNum+province->population();
        growthNum=growthNum+province->growthRate();
        moneyNum=moneyNum+province->money();
        taxNum=taxNum+province->tax();
        }
    }
    for(Troop * troop : troops){
        if(troop->name=="user"){ attackNum=attackNum+troop->attack();}


    }
    QRect viewportRect = viewport()->rect();
    QRectF visibleSceneRect = mapToScene(viewportRect).boundingRect();
    statusBar = new QGraphicsRectItem(visibleSceneRect.x(),visibleSceneRect.y (),visibleSceneRect.width(),visibleSceneRect.height()/24);
    statusBar->setBrush(QColorConstants::Svg::brown);
    statusBar->setZValue(13);
    scene->addItem(statusBar);
    statusBar->show();

    stopButton= new  uniqueQPushButton(QPixmap("E:/C&C++/Qt/NationalWar/res/buttons/stop.png"),* scene,visibleSceneRect.x()+visibleSceneRect.width()-visibleSceneRect.height()/24,visibleSceneRect.y(),visibleSceneRect.height()/24,visibleSceneRect.height()/24);
    stopButton->setZValue(14);
    scene->addWidget(stopButton);
    stopButton->show();
    connect(stopButton, SIGNAL(clicked()),this, SLOT(stopDate()));

    QPixmap attackImage = QPixmap("E:/C&C++/Qt/NationalWar/res/statusIcon/attack.png");
    attackIcon = new QGraphicsPixmapItem(attackImage);
    QTransform transform1;
    transform1.scale(visibleSceneRect.height()/24/attackImage.width(),visibleSceneRect.height()/24/attackImage.height());
    attackIcon->setTransform(transform1);
    scene->addItem(attackIcon);
    attackIcon->setPos(visibleSceneRect.x()+visibleSceneRect.width()/4,visibleSceneRect.y ());
    attackIcon->setZValue(14);
    attackText = new QGraphicsTextItem(intToString(attackNum));
    attackText->setFont(QFont("Arial", visibleSceneRect.height()/36));
    attackText->setZValue(15);
    attackText->setDefaultTextColor(Qt::black);
    scene->addItem(attackText);
    attackText->setPos(visibleSceneRect.x()+visibleSceneRect.width()/4+visibleSceneRect.height()/24,visibleSceneRect.y ());
    attackText->show();

    QPixmap moneyImage = QPixmap("E:/C&C++/Qt/NationalWar/res/statusIcon/money.png");
    moneyIcon = new QGraphicsPixmapItem(moneyImage);
    QTransform transform2;
    transform2.scale(visibleSceneRect.height()/24/moneyImage.width(),visibleSceneRect.height()/24/moneyImage.height());
    moneyIcon->setTransform(transform2);
    scene->addItem(moneyIcon);
    moneyIcon->setPos(visibleSceneRect.x()+visibleSceneRect.width()/2-visibleSceneRect.height()/72,visibleSceneRect.y ());
    moneyIcon->setZValue(14);
    moneyText = new QGraphicsTextItem(intToString(moneyNum)+"+"+intToString(taxNum));
    moneyText->setFont(QFont("Arial", visibleSceneRect.height()/36));
    moneyText->setZValue(15);
    moneyText->setDefaultTextColor(Qt::black);
    scene->addItem(moneyText);
    moneyText->setPos(visibleSceneRect.x()+visibleSceneRect.width()/2-visibleSceneRect.height()/72+visibleSceneRect.height()/24,visibleSceneRect.y ());
    moneyText->show();

    QPixmap soldierImage = QPixmap("E:/C&C++/Qt/NationalWar/res/statusIcon/soldier.png");
    soldierIcon = new QGraphicsPixmapItem(soldierImage);
    QTransform transform3;
    transform3.scale(visibleSceneRect.height()/24/soldierImage.width(),visibleSceneRect.height()/24/soldierImage.height());
    soldierIcon->setTransform(transform3);
    scene->addItem(soldierIcon);
    soldierIcon->setPos(visibleSceneRect.x()+visibleSceneRect.width()/4*3-visibleSceneRect.height()/36,visibleSceneRect.y ());
    soldierIcon->setZValue(14);
    soldierText = new QGraphicsTextItem(intToString(populationNum)+"+"+intToString(growthNum));
    soldierText->setFont(QFont("Arial", visibleSceneRect.height()/36));
    soldierText->setZValue(15);
    soldierText->setDefaultTextColor(Qt::black);
    scene->addItem(soldierText);
    soldierText->setPos(visibleSceneRect.x()+visibleSceneRect.width()/4*3-visibleSceneRect.height()/36+visibleSceneRect.height()/24,visibleSceneRect.y ());
    soldierText->show();

   dateText = new QGraphicsTextItem(gameDate.toString("yyyy-MM-dd"));
    dateText->setFont(QFont("Arial", visibleSceneRect.height()/36));
    dateText->setZValue(15);
    dateText->setDefaultTextColor(Qt::black);
    scene->addItem(dateText);
    dateText->setPos(visibleSceneRect.x()+visibleSceneRect.width()/8,visibleSceneRect.y ());
    dateText->show();
}

void Game::changeStatusBar() {
    QRect viewportRect = viewport()->rect();
    QRectF visibleSceneRect = mapToScene(viewportRect).boundingRect();

   statusBar->setRect(visibleSceneRect.x(),visibleSceneRect.y (),visibleSceneRect.width(),visibleSceneRect.height()/24);

    stopButton->setPos(visibleSceneRect.x()+visibleSceneRect.width()-visibleSceneRect.height()/24,visibleSceneRect.y(),visibleSceneRect.height()/24,visibleSceneRect.height()/24);


    attackIcon->setPos(visibleSceneRect.x()+visibleSceneRect.width()/4,visibleSceneRect.y ());
    QTransform transform1;
    QRectF rect1 = attackIcon->boundingRect();
    transform1.scale(visibleSceneRect.height()/24/rect1.width(), visibleSceneRect.height()/24/rect1.height());
    attackIcon->setTransform(transform1);

    moneyIcon->setPos(visibleSceneRect.x()+visibleSceneRect.width()/2-visibleSceneRect.height()/72,visibleSceneRect.y ());
    QTransform transform2;
    QRectF rect2 = moneyIcon->boundingRect();
    transform2.scale(visibleSceneRect.height()/24/rect2.width(), visibleSceneRect.height()/24/rect2.height());
    moneyIcon->setTransform(transform2);

    soldierIcon->setPos(visibleSceneRect.x()+visibleSceneRect.width()/4*3-visibleSceneRect.height()/36,visibleSceneRect.y ());
    QTransform transform3;
    QRectF rect3 = soldierIcon->boundingRect();
    transform3.scale(visibleSceneRect.height()/24/rect3.width(), visibleSceneRect.height()/24/rect3.height());
    soldierIcon->setTransform(transform3);

    attackText->setPos(visibleSceneRect.x()+visibleSceneRect.width()/4+visibleSceneRect.height()/24,visibleSceneRect.y ());
    attackText->setFont(QFont("Arial", visibleSceneRect.height()/36));

    moneyText->setPos(visibleSceneRect.x()+visibleSceneRect.width()/2-visibleSceneRect.height()/72+visibleSceneRect.height()/24,visibleSceneRect.y ());
    moneyText->setFont(QFont("Arial", visibleSceneRect.height()/36));

    soldierText->setPos(visibleSceneRect.x()+visibleSceneRect.width()/4*3-visibleSceneRect.height()/36+visibleSceneRect.height()/24,visibleSceneRect.y ());
    soldierText->setFont(QFont("Arial", visibleSceneRect.height()/36));

    dateText->setPos(visibleSceneRect.x()+visibleSceneRect.width()/8,visibleSceneRect.y ());
    dateText->setFont(QFont("Alex Brush", visibleSceneRect.height()/36));

}

void Game::touch(Province * p) {
    if(p->name=="user") {
        selectedItem = true;
        if (selectedProvince != nullptr) selectedProvince->getPicture()->setGraphicsEffect(nullptr);
        selectedProvince = p;
        if (selectedTroop != nullptr) selectedTroop->getPicture()->setGraphicsEffect(nullptr);
        selectedTroop = nullptr;
        QGraphicsColorizeEffect *effect = new QGraphicsColorizeEffect;
        effect->setColor(Qt::darkGreen); // Set the desired hue
        p->getPicture()->setGraphicsEffect(effect);
        QRect viewportRect = viewport()->rect();
        QRectF visibleSceneRect = mapToScene(viewportRect).boundingRect();
        detailsBar->setRect(visibleSceneRect.x(), visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3,
                            visibleSceneRect.width() / 4, visibleSceneRect.height() / 4);
        greenRect->setRect(visibleSceneRect.x() + visibleSceneRect.width() / 32,
                           visibleSceneRect.y() + visibleSceneRect.height() / 32 * 29,
                           visibleSceneRect.width() / 16 * 3 / recruitTime[p][1] * recruitTime[p][0],
                           visibleSceneRect.height() / 64);
        redRect->setRect(visibleSceneRect.x() + visibleSceneRect.width() / 32,
                         visibleSceneRect.y() + visibleSceneRect.height() / 32 * 29, visibleSceneRect.width() / 16 * 3,
                         visibleSceneRect.height() / 64);

        detailsBar->show();
        greenRect->show();
        redRect->show();
        delete provincePopulationText;
        delete provinceMoneyText;
        delete provinceTaxText;
        delete inductionText;
        delete troopNumericalStrengthText;
        delete troopAttackText;
        if (inductButton != nullptr) {
            inductButton->deletePicture();
            delete inductButton;
        }
        provincePopulationText = nullptr;
        provincePopulationText = nullptr;
        provinceMoneyText = nullptr;
        provinceTaxText = nullptr;
        inductionText = nullptr;
        inductButton = nullptr;
        troopNumericalStrengthText = nullptr;
        troopAttackText = nullptr;

        provincePopulationText = new QGraphicsTextItem("Population:" + intToString(p->population()));
        provincePopulationText->setFont(QFont("Arial", visibleSceneRect.height() / 36));
        provincePopulationText->setZValue(15);
        provincePopulationText->setDefaultTextColor(Qt::black);
        scene->addItem(provincePopulationText);
        provincePopulationText->setPos(visibleSceneRect.x(), visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3);
        provincePopulationText->show();
        provinceMoneyText = new QGraphicsTextItem("Money:" + intToString(p->money()));
        provinceMoneyText->setFont(QFont("Arial", visibleSceneRect.height() / 36));
        provinceMoneyText->setZValue(15);
        provinceMoneyText->setDefaultTextColor(Qt::black);
        scene->addItem(provinceMoneyText);
        provinceMoneyText->setPos(visibleSceneRect.x(), visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3 +
                                                        visibleSceneRect.height() / 72 * 3);
        provinceMoneyText->show();
        provinceTaxText = new QGraphicsTextItem("Tax:" + intToString(p->tax()));
        provinceTaxText->setFont(QFont("Arial", visibleSceneRect.height() / 36));
        provinceTaxText->setZValue(15);
        provinceTaxText->setDefaultTextColor(Qt::black);
        scene->addItem(provinceTaxText);
        provinceTaxText->setPos(visibleSceneRect.x(), visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3 +
                                                      visibleSceneRect.height() / 12);
        provinceTaxText->show();

        inductButton = new uniqueQPushButton(QPixmap("E:/C&C++/Qt/NationalWar/res/buttons/button.png"), *scene,
                                             visibleSceneRect.x() + visibleSceneRect.width() / 16,
                                             visibleSceneRect.y() + visibleSceneRect.height() / 32 * 30,
                                             visibleSceneRect.width() / 8, visibleSceneRect.height() / 32);
        scene->addWidget(inductButton);
        inductButton->setZValue(17);
        inductButton->show();
        inductionText = new QGraphicsTextItem("Induct");
        inductionText->setFont(QFont("Arial", visibleSceneRect.height() / 72));
        inductionText->setZValue(17);
        inductionText->setDefaultTextColor(QColor(255, 215, 0));
        scene->addItem(inductionText);
        inductionText->setPos(visibleSceneRect.x() + visibleSceneRect.width() / 64 * 7,
                              visibleSceneRect.y() + visibleSceneRect.height() / 640 * 601);
        inductionText->show();
        connect(inductButton, &QPushButton::clicked, [=]() {
            induction(p); // p is captured by value
        });

        detailsBar->setRect(visibleSceneRect.x(), visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3,
                            visibleSceneRect.width() / 4, visibleSceneRect.height() / 4);
        detailsBar->show();
    }
}

void Game::touch(Troop *t) {
    if(t->name=="user"){
        selectedItem = false;
        if (selectedProvince != nullptr) selectedProvince->getPicture()->setGraphicsEffect(nullptr);
        selectedProvince = nullptr;
        if (selectedTroop != nullptr) selectedTroop->getPicture()->setGraphicsEffect(nullptr);
        selectedTroop = t;
        QGraphicsColorizeEffect *effect = new QGraphicsColorizeEffect;
        effect->setColor(Qt::darkGreen); // Set the desired hue
        t->getPicture()->setGraphicsEffect(effect);
        QRect viewportRect = viewport()->rect();
        QRectF visibleSceneRect = mapToScene(viewportRect).boundingRect();
        detailsBar->setRect(visibleSceneRect.x(), visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3,
                            visibleSceneRect.width() / 4, visibleSceneRect.height() / 4);
        greenRect->setRect(visibleSceneRect.x() + visibleSceneRect.width() / 32,
                           visibleSceneRect.y() + visibleSceneRect.height() / 32 * 29,
                           visibleSceneRect.width() / 16 * 3, visibleSceneRect.height() / 64);
        redRect->setRect(visibleSceneRect.x() + visibleSceneRect.width() / 32,
                         visibleSceneRect.y() + visibleSceneRect.height() / 32 * 29, visibleSceneRect.width() / 16 * 3,
                         visibleSceneRect.height() / 64);
        detailsBar->show();
        greenRect->show();
        redRect->show();
        delete provincePopulationText;
        delete provinceMoneyText;
        delete provinceTaxText;
        delete inductionText;
        delete troopNumericalStrengthText;
        delete troopAttackText;
        if (inductButton != nullptr) {
            inductButton->deletePicture();
            delete inductButton;
        };
        provincePopulationText = nullptr;
        provincePopulationText = nullptr;
        provinceMoneyText = nullptr;
        provinceTaxText = nullptr;
        inductionText = nullptr;
        inductButton = nullptr;
        troopNumericalStrengthText = nullptr;
        troopAttackText = nullptr;


        troopNumericalStrengthText = new QGraphicsTextItem("Military Strength:" + intToString(t->numericalStrength()));
        troopNumericalStrengthText->setFont(QFont("Arial", visibleSceneRect.height() / 36));
        troopNumericalStrengthText->setZValue(15);
        troopNumericalStrengthText->setDefaultTextColor(Qt::black);
        scene->addItem(troopNumericalStrengthText);
        troopNumericalStrengthText->setPos(visibleSceneRect.x(),
                                           visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3);
        troopNumericalStrengthText->show();
        troopAttackText = new QGraphicsTextItem("Attack:" + intToString(t->attack()));
        troopAttackText->setFont(QFont("Arial", visibleSceneRect.height() / 36));
        troopAttackText->setZValue(15);
        troopAttackText->setDefaultTextColor(Qt::black);
        scene->addItem(troopAttackText);
        troopAttackText->setPos(visibleSceneRect.x(), visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3 +
                                                      visibleSceneRect.height() / 72 * 3);
        troopAttackText->show();
    }

}

void Game::setShowDetails() {
    QRect viewportRect = viewport()->rect();
    QRectF visibleSceneRect = mapToScene(viewportRect).boundingRect();
    detailsBar = new QGraphicsRectItem(visibleSceneRect.x(),visibleSceneRect.y()+visibleSceneRect.height()/4*3,visibleSceneRect.width()/4,visibleSceneRect.height()/4);
    detailsBar->setBrush(QColorConstants::Svg::brown);
    detailsBar->setZValue(14);

    scene->addItem(detailsBar);
    detailsBar->hide();
    greenRect=new QGraphicsRectItem(visibleSceneRect.x()+visibleSceneRect.width()/32,visibleSceneRect.y()+visibleSceneRect.height()/32*29,visibleSceneRect.width()/16*3,visibleSceneRect.height()/64);
    redRect=new QGraphicsRectItem(visibleSceneRect.x()+visibleSceneRect.width()/32,visibleSceneRect.y()+visibleSceneRect.height()/32*29,visibleSceneRect.width()/16*3,visibleSceneRect.height()/64);
    greenRect->setBrush(QColorConstants::Svg::green);
    redRect->setBrush(QColorConstants::Svg::red);
    greenRect->setZValue(18);
    redRect->setZValue(17);
    scene->addItem(greenRect);
    scene->addItem(redRect);
    greenRect->hide();
    redRect->hide();
}
void Game::changeDetailBar(){
    if(detailsBar->isVisible()){
        QRect viewportRect = viewport()->rect();
        QRectF visibleSceneRect = mapToScene(viewportRect).boundingRect();
        detailsBar->setRect(visibleSceneRect.x(),visibleSceneRect.y()+visibleSceneRect.height()/4*3,visibleSceneRect.width()/4,visibleSceneRect.height()/4);
         redRect->setRect(visibleSceneRect.x()+visibleSceneRect.width()/32,visibleSceneRect.y()+visibleSceneRect.height()/32*29,visibleSceneRect.width()/16*3,visibleSceneRect.height()/64);

        if(selectedItem) {
            greenRect->setRect(visibleSceneRect.x()+visibleSceneRect.width()/32,visibleSceneRect.y()+visibleSceneRect.height()/32*29,visibleSceneRect.width()/16*3/recruitTime[selectedProvince][1]*recruitTime[selectedProvince][0],visibleSceneRect.height()/64);
            provincePopulationText->setFont(QFont("Arial", visibleSceneRect.height() / 36));
            provincePopulationText->setPos(visibleSceneRect.x(),
                                           visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3);
            provinceMoneyText->setFont(QFont("Arial", visibleSceneRect.height() / 36));
            provinceMoneyText->setPos(visibleSceneRect.x(), visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3 +
                                                            visibleSceneRect.height() / 72 * 3);
            provinceTaxText->setFont(QFont("Arial", visibleSceneRect.height() / 36));
            provinceTaxText->setPos(visibleSceneRect.x(), visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3 +
                                                          visibleSceneRect.height() / 12);
            inductButton->setPos(visibleSceneRect.x() + visibleSceneRect.width() / 16,
                                 visibleSceneRect.y() + visibleSceneRect.height() / 32 * 30,
                                 visibleSceneRect.width() / 8, visibleSceneRect.height() / 32);
            inductionText->setFont(QFont("Arial", visibleSceneRect.height() / 72));
            inductionText->setPos(visibleSceneRect.x() + visibleSceneRect.width() / 64 * 7,
                                  visibleSceneRect.y() + visibleSceneRect.height() / 640 * 601);

        }
       else{
            greenRect->setRect(visibleSceneRect.x()+visibleSceneRect.width()/32,visibleSceneRect.y()+visibleSceneRect.height()/32*29,visibleSceneRect.width()/16*3,visibleSceneRect.height()/64);

            troopNumericalStrengthText->setFont(QFont("Arial", visibleSceneRect.height() / 36));
           troopNumericalStrengthText->setPos(visibleSceneRect.x(),
                                          visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3);
           troopAttackText->setFont(QFont("Arial", visibleSceneRect.height() / 36));
           troopAttackText->setPos(visibleSceneRect.x(), visibleSceneRect.y() + visibleSceneRect.height() / 4 * 3 +
                                                           visibleSceneRect.height() / 72 * 3);
       }

    }
}

void Game::dateChange() {

    checkOccupation();
    populationNum=0;
    growthNum=0;
    moneyNum=0;
    taxNum=0;
    attackNum=0;
    for(Province * province : provinces){
        if(province->name=="user") {
            province->countDetails();
            populationNum = populationNum + province->population();
            growthNum = growthNum + province->growthRate();
            moneyNum = moneyNum + province->money();
            taxNum = taxNum + province->tax();
        }
    }
    for(Troop * troop : troops){
        if(troop->name=="user") {
            attackNum = attackNum + troop->attack();
        }

    }
    gameDate=gameDate.addDays(1);
    attackText->setPlainText(intToString(attackNum));
    moneyText->setPlainText(intToString(moneyNum)+"+"+intToString(taxNum));
    soldierText->setPlainText(intToString(populationNum)+"+"+intToString(growthNum));
    dateText->setPlainText(gameDate.toString("yyyy-MM-dd"));
    for(Province * province : provinces){
     if(recruitTime[province][0]!=recruitTime[province][1]){
         if(recruitTime[province][0]+4==recruitTime[province][1]){

             troops.append(new Troop(province->x(),province->y(),province->width(),province->height(),* scene,QPixmap("E:/C&C++/Qt/NationalWar/res/troop/tank.png"),rowNum,province->name));
             Troop * tem = troops.last();
             connect(tem->button, &generalItemPushButton::clicked, [=]() {touch( tem);});
             connect(tem->button, &generalItemPushButton::rightClicked, [=]() {
                 wheatherAttack(tem);
             });
             connect(tem->button, SIGNAL(clicked()),player, SLOT(militaryResponse()));
             location.insert(tem,province);
             QVector<short> temShort;
             temShort.append(1);
             temShort.append(1);
             moveTime[ troops.last()]= temShort;

         }
         recruitTime[province][0]=recruitTime[province][0]+4;
         
     }
    }
    for(Troop * troop : troops){
        if(troop->isOccupy){
            if( moveTime[ troop][0]== moveTime[troop][1]){
                location[troop]->changeMaster("user");
                troop->isOccupy= false;

           }
            else moveTime[ troop][0]++;
       }
        else {
            if( moveTime[ troop][0]!= moveTime[troop][1]){
                moveTime[ troop][0]++;
            }
         move(troop);
     }

    }
    QRect viewportRect = viewport()->rect();
    QRectF visibleSceneRect = mapToScene(viewportRect).boundingRect();
    if(selectedItem) {


        greenRect->setRect(visibleSceneRect.x() + visibleSceneRect.width() / 32,
                           visibleSceneRect.y() + visibleSceneRect.height() / 32 * 29,
                           visibleSceneRect.width() / 16 * 3 / recruitTime[selectedProvince][1] *
                           recruitTime[selectedProvince][0], visibleSceneRect.height() / 64);
    }
    if(!selectedItem){
        greenRect->setRect(visibleSceneRect.x() + visibleSceneRect.width() / 32,
                           visibleSceneRect.y() + visibleSceneRect.height() / 32 * 29,
                           visibleSceneRect.width() / 16 * 3 / moveTime[selectedTroop][1] *
                                   moveTime[selectedTroop][0], visibleSceneRect.height() / 64);

    }

    if(selectedItem){
      provincePopulationText->setPlainText("Population:" + intToString(selectedProvince->population()));
        provinceMoneyText->setPlainText("Money:" + intToString(selectedProvince->money()));
        provinceTaxText->setPlainText("Tax:" + intToString(selectedProvince->tax()));

    }
    else{
       troopNumericalStrengthText->setPlainText("Military Strength:" + intToString(selectedTroop->numericalStrength()));
        troopAttackText->setPlainText("Attack:" + intToString(selectedTroop->attack()));
    }

    }

void Game::stopDate() {
    if(dateTimer->isActive()) dateTimer->stop();
    else dateTimer->start();
//qDebug()<<"ss";
}

void Game::fastDate() {
    if(dateTimer->interval()>100) dateTimer->setInterval(dateTimer->interval()-100);

}

void Game::slowDate() {
    dateTimer->setInterval(dateTimer->interval()+100);
}

void Game::checkTerrain() {

for(Province * province : provinces){
    province->terrainNormalization();
}
}

void Game::checkMountainAndSea() {
    for(Province * province : provinces){
        province->mountainAndSeaNormalization();
    }

}
void Game::setDetails() {
    generator.seed(QTime::currentTime().msec());
    for(Province * province : provinces){

        province->setDetail(generator);
    }

}

QString Game::intToString(unsigned int n) {
    if(n<1000) return QString::number(n);
    if(n<1000000){
        unsigned int nBig=n/1000;
        unsigned int nSmall=n%1000;
        return QString::number(nBig)+'.'+ QString::number(nSmall)[0]+'K';
    }
    if(n<1000000000){
        unsigned int nBig=n/1000000;
        unsigned int nSmall=n%1000000;
        return QString::number(nBig)+'.'+ QString::number(nSmall)[0]+'M';
    }
    if(n<1000000000000){
        unsigned int nBig=n/1000000000;
        unsigned int nSmall=n%1000000000;
        return QString::number(nBig)+'.'+ QString::number(nSmall)[0]+'G';
    }
    return "out of range";
}

void Game::induction(Province *p) {
    if( moneyNum>=costMoney&& populationNum>=costPopulation) {
        recruitTime[p][0] = 0;
        recruitTime[p][1] = 120;
        int tem1=costMoney,tem2=costPopulation;
        for(Province * q:provinces){
        QVector<Province *> around;
        around.append(q);
        if(q->leftUp()!= nullptr) around.append(q->leftUp());
        if(q->leftDown()!= nullptr)around.append(q->leftDown());
        if(q->Down()!= nullptr)around.append(q->Down());
        if(q->Up()!= nullptr)around.append(q->Up());
        if(q->rightDown()!= nullptr)around.append(q->rightDown());
        if(q->rightUp()!= nullptr)around.append(q->rightUp());
        for(Province * province :around){
        if(province->name=="user") {
           if(tem1>0){
           if (province->money ()> tem1) {
               province->setMoney(province->money ()- tem1);
               tem1 = 0;
           }
           else {
               tem1 = tem1 - province->money();
               province->setMoney(0);
           }
           }
           if(tem2>0){
               if (province->population() > tem2) {
                   province->setPopulation (province->population() - tem2);
                   tem2 = 0;
               }
               else {
                   tem2 = tem2 - province->population();
                   province->setPopulation(0);
               }
           }

       }
         }
        if(tem1==0&&tem2==0) break;
        }

    }

}
void Game::aiInduce(Province *p){
    recruitTime[p][0] = 0;
    recruitTime[p][1] = 120;
    int tem1=costMoney,tem2=costPopulation;
    for(Province * q:provinces){
        QVector<Province *> around;
        around.append(q);
        if(q->leftUp()!= nullptr) around.append(q->leftUp());
        if(q->leftDown()!= nullptr)around.append(q->leftDown());
        if(q->Down()!= nullptr)around.append(q->Down());
        if(q->Up()!= nullptr)around.append(q->Up());
        if(q->rightDown()!= nullptr)around.append(q->rightDown());
        if(q->rightUp()!= nullptr)around.append(q->rightUp());
        for(Province * province :around){
            if(province->name=="AI") {
                if(tem1>0){
                    if (province->money ()> tem1) {
                        province->setMoney(province->money ()- tem1);
                        tem1 = 0;
                    }
                    else {
                        tem1 = tem1 - province->money();
                        province->setMoney(0);
                    }
                }
                if(tem2>0){
                    if (province->population() > tem2) {
                        province->setPopulation (province->population() - tem2);
                        tem2 = 0;
                    }
                    else {
                        tem2 = tem2 - province->population();
                        province->setPopulation(0);
                    }
                }

            }
        }
        if(tem1==0&&tem2==0) break;
    }
}

void Game::troopMove(Province * p) {

    bool found = false;
    for (Province * province : location.values()) {
        if (province == p) {
            found = true;
            break;
        }
    }

    if(!found){
        if(selectedItem==0){
            path[selectedTroop]=findWay(location[selectedTroop],p);
            moveTime[ selectedTroop][0]=0;
            moveTime[troops.last()][1]=path[selectedTroop].size();
            selectedTroop->isOccupy= false;

        }
    }


}
void Game::aiMove(Troop * t,Province * p){
    path[selectedTroop]=findWay(location[selectedTroop], p);
    moveTime[ selectedTroop][0]=0;
    moveTime[troops.last()][1]=path[selectedTroop].size();
    selectedTroop->isOccupy = false;
}

QVector<Province*> Game::findWay(Province * begin,Province * end) {
    QVector<Province*> Path;
    Province *p=begin;
     while(p!=end){
      Province * tem;
      int min=1000000;
      if(p->leftUp()!= nullptr&&min > abs(end->x() - p->leftUp()->x()) + abs(end->y() - p->leftUp()->y())) {
          tem = p->leftUp();
          min = abs(end->x() - p->leftUp()->x()) + abs(end->y() - p->leftUp()->y());

      }
      if(p->Up()!= nullptr&&min>abs(end->x()-p->Up()->x())+abs(end->y()-p->Up()->y())){
          tem=p->Up();
          min=abs(end->x()-p->Up()->x())+abs(end->y()-p->Up()->y());
      }
      if(p->rightUp()!= nullptr&&min>abs(end->x()-p->rightUp()->x())+abs(end->y()-p->rightUp()->y())){
             tem=p->rightUp();
             min=abs(end->x()-p->rightUp()->x())+abs(end->y()-p->rightUp()->y());
         }
      if(p->rightDown()!= nullptr&&min>abs(end->x()-p->rightDown()->x())+abs(end->y()-p->rightDown()->y())){
             tem=p->rightDown();
             min=abs(end->x()-p->rightDown()->x())+abs(end->y()-p->rightDown()->y());
         }
      if(p->leftDown()!= nullptr&&min>abs(end->x()-p->leftDown()->x())+abs(end->y()-p->leftDown()->y())){
             tem=p->leftDown();
             min=abs(end->x()-p->leftDown()->x())+abs(end->y()-p->leftDown()->y());
         }
      if(p->Down()!= nullptr&&min>abs(end->x()-p->Down()->x())+abs(end->y()-p->Down()->y())){
             tem=p->Down();
             min=abs(end->x()-p->Down()->x())+abs(end->y()-p->Down()->y());
         }
         Path.append(tem);
         p=tem;
     }
    return Path;
}

void Game::move(Troop *t) {
if(path.contains(t)){
    t->setPosition(path[t][0]->x(),path[t][0]->y());
    location[t]=path[t][0];

    path[t].remove(0);

    if( path[t].isEmpty()){
        path.remove(t);
    }
    t->show();
}

}

QVector<QVector<int>> Game::generateNoiseMatrix(int width, int height, int seed, int min, int max) {
    noise::module::Perlin perlin;
    perlin.SetSeed(seed);

    QVector<QVector<int>> noiseMatrix;
    for (int y = 0; y < height; ++y) {
        QVector<int> tem;
        for (int x = 0; x < width; ++x) {
            double x_coord = x / (double)width;
            double y_coord = y / (double)height;
            double noise_value = perlin.GetValue(x_coord, y_coord,1);

            // Scale and bias the Noise value to fit your desired range
            int value = (int)(noise_value * (max - min) / 2 + (max + min) / 2);
            tem.append( value);
        }
        noiseMatrix.append(tem);
    }

    return noiseMatrix;
}

void Game::checkOccupation() {
    QMapIterator<Troop*, Province*> i(location);
    while (i.hasNext()) {
        i.next();
       Troop * t = i.key();
        Province* p = i.value();

        if(t->name!=p->name&&!t->isOccupy){
            if(!path.contains(t)){
                moveTime[t][0]=0;
                moveTime[t][1]=30;
                t->isOccupy=true;

            }
        }

    }
}

void Game::wheatherAttack(Troop *t) {
if(!selectedItem){
    if(location[selectedTroop]->leftDown()==location[t]||
    location[selectedTroop]->leftUp()==location[t]||
    location[selectedTroop]->Up()==location[t]||
    location[selectedTroop]->Down()==location[t]||
    location[selectedTroop]->rightUp()==location[t]||
    location[selectedTroop]->rightDown()==location[t]){
        QVector<Troop *> damagedTroop=selectedTroop->attack(t,selectedTroop);
        if(!damagedTroop.isEmpty()) clearDetailBar();
       for(Troop * troop : damagedTroop){
           int index = -1;
           for (int i = 0; i < troops.size(); ++i) {
               if (troops[i] == troop) {
                   index = i;
                   break;
               }
           }
           if (index != -1) {
               Troop * widgetToRemove = troops.takeAt(index);
               delete widgetToRemove;

           }

       }
    }

}
}

void Game::aiAttack(Troop * t1,Troop * t2){
    QVector<Troop *> damagedTroop=selectedTroop->attack(t1,t2);
    if(!damagedTroop.isEmpty()) clearDetailBar();
    for(Troop * troop : damagedTroop){
        int index = -1;
        for (int i = 0; i < troops.size(); ++i) {
            if (troops[i] == troop) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            Troop * widgetToRemove = troops.takeAt(index);
            delete widgetToRemove;

        }

    }
}

void Game::clearDetailBar() {
    selectedItem=-1;
    if(selectedProvince!=nullptr){
        selectedProvince->getPicture()->setGraphicsEffect(nullptr);
        selectedProvince = nullptr;
    }
    if(selectedTroop!=nullptr){
        selectedTroop->getPicture()->setGraphicsEffect(nullptr);
        selectedTroop = nullptr;
    }
    delete provincePopulationText;
    delete provinceMoneyText;
    delete provinceTaxText;
    delete inductionText;
    delete troopNumericalStrengthText;
    delete troopAttackText;
    if(inductButton!= nullptr) {
        inductButton->deletePicture();
        delete inductButton;
    }
    provincePopulationText=nullptr;
    provincePopulationText=nullptr;
    provinceMoneyText=nullptr;
    provinceTaxText=nullptr;
    inductionText=nullptr;
    inductButton= nullptr;
    troopNumericalStrengthText=nullptr;
    troopAttackText=nullptr;
    if(detailsBar!= nullptr&&detailsBar->isVisible()) detailsBar->setVisible(false);
    if(greenRect!= nullptr&&greenRect->isVisible()) greenRect->setVisible(false);
    if(redRect!= nullptr&&redRect->isVisible()) redRect->setVisible(false);
}







