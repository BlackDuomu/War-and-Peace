#include "province.h"

Province:: Province(int ax,int ay,int aw, QPixmap image,QGraphicsScene & scene,int t,int sw,int sh,int i,int j,int horizontalQuantity,QString name):province_x(ax),province_y(ay),province_width(aw),province_height(aw/6*5),sceneWidth(sw),sceneHeight(sh),i(i),j(j),horizontalQuantity(horizontalQuantity),name(name){
    //set basic data

    province_rightX = province_x+(horizontalQuantity*3/2*province_width);
    province_leftX = province_x-(horizontalQuantity*3/2*province_width);


    //set terrain
    if(t==6) terrain=3;
    else terrain=t;

    //set this

    scene.addWidget(this);

    //set button

    button = new generalItemPushButton();
    button->setGeometry(ax-(aw/4),ay-((aw/6*5)/2),aw/2, (aw/6*5));
    button->setStyleSheet("QPushButton { "
                  "border: none; background-color: transparent; "
                  "color: #FFD700;"
                  "}");
    button->setParent(this);
    scene.addWidget(button);
//    QObject::connect(button, SIGNAL(clicked()),this, SLOT(touch()));
    // left button
//    leftButton = new QPushButton();
//    leftButton->setGeometry(leftX-(aw/4),ay-((aw/6*5)/2),aw/2, (aw/6*5));
//    leftButton->setStyleSheet("QPushButton { "
//                          "border: none; background-color: transparent; "
//                          "color: #FFD700;"
//                          "}");
//    scene.addWidget(leftButton);
//    QObject::connect(leftButton, SIGNAL(clicked()),this, SLOT(touch()));
//    //right button
//    rightButton = new QPushButton();
//    rightButton->setGeometry(leftX-(aw/4),ay-((aw/6*5)/2),aw/2, (aw/6*5));
//    rightButton->setStyleSheet("QPushButton { "
//                          "border: none; background-color: transparent; "
//                          "color: #FFD700;"
//                          "}");
//    scene.addWidget(rightButton);
//    QObject::connect(rightButton, SIGNAL(clicked()),this, SLOT(touch()));

//    set image

     image = image.scaled(aw, (aw/6*5), Qt::KeepAspectRatio);
     picture = new QGraphicsPixmapItem( image);
    leftPicture = new QGraphicsPixmapItem( image);
    rightPicture = new QGraphicsPixmapItem( image);


    //set scene

    scene.addItem(picture);
    picture->setPos(ax-(aw/2.0), ay-((aw/6.0*5)/2));
    picture->setZValue(10);
//    picture->show();
    //left picture
    scene.addItem(leftPicture);
    leftPicture->setPos(province_leftX-(aw/2.0), ay-((aw/6.0*5)/2));
    leftPicture->setZValue(10);
    leftPicture->show();
    //right picture
    scene.addItem(rightPicture);
    rightPicture->setPos(province_rightX-(aw/2.0), ay-((aw/6.0*5)/2));
    rightPicture->setZValue(10);
    rightPicture->show();
//    set show
//    connect(this, SIGNAL(click()),this, SLOT(ifOut()));
    ifShow= true;
}

void Province::touch(/*Game &g*/) {

//    QGraphicsColorizeEffect *effect = new QGraphicsColorizeEffect;
//    effect->setColor(Qt::darkGreen); // Set the desired hue
//
//// Apply the effect to the item
//    picture->setGraphicsEffect(effect);

}

Province::Province() {

}

void Province::hideProvince() {
    picture->hide();
    leftPicture->hide();
    rightPicture->hide();

}

void Province::showProvince() {
    picture->show();
    leftPicture->show();
    rightPicture->show();
}

void Province::setLocation(Province *leftUpp, Province *Upp, Province *rightUpp, Province *rightDownn, Province *leftDownn,Province *Downn) {
    province_leftUp=leftUpp;
    province_Up=Upp;
    province_rightUp=rightUpp;
    province_rightDown=rightDownn;
    province_leftDown=leftDownn;
    province_Down=Downn;

}

int Province::ifOut(QRectF rect) {
   if(!rect.contains(QPointF(province_x,province_y))){
       hideProvince();
       ifShow= false;
       return 0;
   }
       showProvince();
       ifShow= true;
    return 0;


}

void Province::changePosition(int position) {

if(!position){
    //left
    province_x=province_x+horizontalQuantity*3/2*province_width;
    province_leftX=province_leftX+horizontalQuantity*3/2*province_width;
    province_rightX=province_rightX+horizontalQuantity*3/2*province_width;
    picture->setPos(province_x-(province_width/2.0), province_y-((province_width/6.0*5)/2));
    leftPicture->setPos(province_leftX-(province_width/2.0), province_y-((province_width/6.0*5)/2));
    rightPicture->setPos(province_rightX-(province_width/2.0), province_y-((province_width/6.0*5)/2));


}
else{
    //right
    province_x=province_x-horizontalQuantity*3/2*province_width;
    province_leftX=province_leftX-horizontalQuantity*3/2*province_width;
    province_rightX=province_rightX-horizontalQuantity*3/2*province_width;
    picture->setPos(province_x-(province_width/2.0), province_y-((province_width/6.0*5)/2));
    leftPicture->setPos(province_leftX-(province_width/2.0), province_y-((province_width/6.0*5)/2));
    rightPicture->setPos(province_rightX-(province_width/2.0), province_y-((province_width/6.0*5)/2));


}
    showProvince();
    button->setGeometry(province_x-(province_width/4),province_y-((province_width/6*5)/2),province_width/2, (province_width/6*5));
}

void Province::showAroundProvince() {



        showProvince();
        if(province_leftUp!=nullptr) province_leftUp->showProvince();
        if( province_Up!=nullptr) province_Up->showProvince();
        if(province_rightUp!=nullptr) province_rightUp->showProvince();
        if(province_rightDown!=nullptr) province_rightDown->showProvince();
        if(province_leftDown!=nullptr) province_leftDown->showProvince();
        if(province_Down!=nullptr) province_Down->showProvince();





}

void Province::hideAroundProvince() {

        hideProvince();
        if(province_leftUp!=nullptr) province_leftUp->hideProvince();
        if( province_Up!=nullptr) province_Up->hideProvince();
        if(province_rightUp!=nullptr) province_rightUp->hideProvince();
        if(province_rightDown!=nullptr) province_rightDown->hideProvince();
        if(province_leftDown!=nullptr) province_leftDown->hideProvince();
        if(province_Down!=nullptr) province_Down->hideProvince();

}

int Province::x() const {
    return province_x;
}

int Province::y() const {
    return province_y;
}

int Province::leftX() const {
    return province_leftX;
}

int Province::rightX() const {
    return province_rightX;
}

int Province::width() const {
    return province_width;
}

int Province::height() const {
    return province_height;
}

Province *Province::leftUp() {
    return province_leftUp;
}

Province *Province::Up() {
    return province_Up;
}

Province *Province::rightUp() {
    return province_rightUp;
}

Province *Province::rightDown() {
    return province_rightDown;
}

Province *Province::leftDown() {
    return province_leftDown;
}

Province *Province::Down() {
    return province_Down;
}

unsigned int Province::population() const {
    return province_population;
}

unsigned int Province::money() const {
    return province_money;
}

unsigned int Province::tax() const {
    return province_tax;
}

QGraphicsPixmapItem *Province::getPicture() {
    return picture;
}
unsigned int Province::growthRate() {
    return province_growthRate;
}

void Province::terrainNormalization() {
        QVector<int> terrains;
        if(this->leftUp()!= nullptr) terrains.append(this->leftUp()->terrain);
        else terrains.append(0);
        if(this->Up()!= nullptr) terrains.append(this->Up()->terrain);
        else terrains.append(0);
        if(this->rightUp()!= nullptr) terrains.append(this->rightUp()->terrain);
        else terrains.append(0);
        if(this->rightDown()!= nullptr) terrains.append(this->rightDown()->terrain);
        else terrains.append(0);
        if(this->leftDown()!= nullptr) terrains.append(this->leftDown()->terrain);
        else terrains.append(0);
        if(this->Down()!= nullptr) terrains.append(this->Down()->terrain);
        else terrains.append(0);
        int majorityValue;
        bool majorBool = false;
        if (terrain==1&&findMajorityValue(terrains, majorityValue,4)&&majorityValue!=0) majorBool = true;
        if ( terrain==2&&findMajorityValue(terrains, majorityValue,6)&&majorityValue!=0) majorBool = true;
        if (terrain==3&&findMajorityValue(terrains, majorityValue,6)&&majorityValue!=0) majorBool = true;
        if (terrain==4&&findMajorityValue(terrains, majorityValue,4)&&majorityValue!=0) majorBool = true;
        if (terrain==5&&findMajorityValue(terrains, majorityValue,4)&&majorityValue!=0) majorBool = true;




        if(majorBool){

            this->terrain=majorityValue;
            QString t ="E:/C&C++/Qt/NationalWar/res/province/"+QString::number(majorityValue)+".png";
            QPixmap image =QPixmap(t);

            image = image.scaled(width(), height(), Qt::KeepAspectRatio);

            picture->setPixmap(image);
            leftPicture->setPixmap(image);
            rightPicture->setPixmap(image);
        }


}

bool Province::findMajorityValue(const QVector<int>& values, int& majorityValue,int majorityCount) {
    std::map<int, int> countMap;

    for (int value : values) {
        countMap[value]++;
        if (countMap[value] >= majorityCount) {
            majorityValue = value;
            return true;
        }
    }

    return false;
}

void Province::mountainAndSeaNormalization() {
    QVector<int> terrains;
    terrains.append(terrain);
    if(this->leftUp()!= nullptr) terrains.append(this->leftUp()->terrain);
    else terrains.append(0);
    if(this->Up()!= nullptr) terrains.append(this->Up()->terrain);
    else terrains.append(0);
    if(this->rightUp()!= nullptr) terrains.append(this->rightUp()->terrain);
    else terrains.append(0);
    if(this->rightDown()!= nullptr) terrains.append(this->rightDown()->terrain);
    else terrains.append(0);
    if(this->leftDown()!= nullptr) terrains.append(this->leftDown()->terrain);
    else terrains.append(0);
    if(this->Down()!= nullptr) terrains.append(this->Down()->terrain);
    else terrains.append(0);
    std::map<int, int> countMap;

    for (int Terrain : terrains) {
        countMap[Terrain]++;

    }
    if (terrain==3&&countMap[3] <=3) {
        int guess=rand()/5+1;
        if(guess==1) this->terrain = 1;
        if(guess==4)  this->terrain = 4;

        if(guess==5||guess==2||guess==3) this->terrain = 5;
        QString t = "E:/C&C++/Qt/NationalWar/res/province/" + QString::number(this->terrain) + ".png";
        QPixmap image = QPixmap(t);

        image = image.scaled(width(), height(), Qt::KeepAspectRatio);

        picture->setPixmap(image);
        leftPicture->setPixmap(image);
        rightPicture->setPixmap(image);

    }
}

void Province::setDetail( QRandomGenerator & generator) {
    if(terrain==1||terrain==4||terrain==5){
        province_population=generator.generate()%1301+200;
        province_growthRate=50;
        province_tax=province_population/50;
    }
    if(terrain==2){
        province_population=generator.generate()%301+200;
        province_growthRate=20;
        province_tax=province_population/50;
    }
    if(terrain==3){
        province_population=0;
        province_growthRate=0;
        province_tax=5;
    }
    growthLimit=province_population*4;
    province_money=0;

}

void Province::countDetails() {

        if(province_population + province_growthRate>growthLimit){
            province_population=growthLimit;
        }
        else {
            province_population = province_population + province_growthRate;
        }
    province_tax=province_population/50;
    province_money=province_money+province_tax;

}

void Province::changeProvince() {
    QString t;
    if(name=="AI")   t = "E:/C&C++/Qt/NationalWar/res/newProvince/" + QString::number(this->terrain+6) + ".png";
    else t = "E:/C&C++/Qt/NationalWar/res/newProvince/" + QString::number(this->terrain) + ".png";

    QPixmap image = QPixmap(t);

    image = image.scaled(width(), height(), Qt::KeepAspectRatio);

    picture->setPixmap(image);
    leftPicture->setPixmap(image);
    rightPicture->setPixmap(image);
}

void Province::setPopulation(unsigned int population) {
province_population=population;
}

void Province::setMoney(unsigned int money) {
province_money=money;
}

void Province::changeMaster(QString newMaster) {
    QString t;
    name=newMaster;
    if(newMaster=="AI")   t = "E:/C&C++/Qt/NationalWar/res/newProvince/" + QString::number(this->terrain+6) + ".png";
    else t = "E:/C&C++/Qt/NationalWar/res/newProvince/" + QString::number(this->terrain) + ".png";

    QPixmap image = QPixmap(t);

    image = image.scaled(width(), height(), Qt::KeepAspectRatio);

    picture->setPixmap(image);
    leftPicture->setPixmap(image);
    rightPicture->setPixmap(image);
}


//void Province::creatBoard(const QBrush& color) {
//    qreal radius = width() / 2;
//
//    // Hexagon center is the center of the bounding rectangle
//    QPointF center = rect().center();
//
//    QPolygonF hexagon;
//    for (int i = 0; i < 6; ++i) {
//        // Calculate the angle for each vertex (60 degrees apart)
//        qreal angle = i * 60 * M_PI / 180;
//        qreal x = center.x() + radius * qCos(angle);
//        qreal y = center.y() + radius * qSin(angle);
//        hexagon << QPointF(x, y);
//    }
//    QGraphicsPolygonItem *hexBorderItem = new QGraphicsPolygonItem(hexagon);
//    hexBorderItem->setPen(QPen(color, 3));  // Blue border with thickness 3
//    hexBorderItem->setBrush(Qt::NoBrush);
//    scene->addItem(hexBorderItem);
//
//    // Adjust the position of the hexagonal border item (if needed)
//    hexBorderItem->setPos(pixmapRect.topLeft());
//}





