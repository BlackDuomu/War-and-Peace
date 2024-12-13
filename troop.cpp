#include "troop.h"



Troop::Troop(int ax, int ay, int aw, int ah, QGraphicsScene &scene,QPixmap image,int horizontalQuantity,QString name):troop_x(ax),troop_y(ay),troop_width(aw),troop_height(ah),horizontalQuantity(horizontalQuantity) ,name(name),
                                                                                                                      scene(&scene){
    //set basic data
    troop_rightX = troop_x+(horizontalQuantity*3/2*troop_width);
    troop_leftX = troop_x-(horizontalQuantity*3/2*troop_width);

    troop_numericalStrength=1000;
    troop_attack=5000;
     isOccupy = false;
    //set this

    proxyWidget.append(scene.addWidget(this));

    //set button

    button = new generalItemPushButton();
    button->setGeometry(ax-aw/2,ay-ah/2,aw/2, ah);
    button->setStyleSheet("QPushButton { "
                          "border: none; background-color: transparent; "
                          "color: #FFD700;"
                          "}");
    proxyWidget.append(scene.addWidget(button));
    QObject::connect(button, SIGNAL(clicked()),this, SLOT(touch()));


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
    leftPicture->setPos(troop_leftX-(aw/2.0), ay-((aw/6.0*5)/2));
    leftPicture->setZValue(10);
    leftPicture->show();
    //right picture
    scene.addItem(rightPicture);
    rightPicture->setPos(troop_rightX-(aw/2.0), ay-((aw/6.0*5)/2));
    rightPicture->setZValue(10);
    rightPicture->show();
}

void Troop::touch() {

}
void Troop::changePosition(int position) {

    if(!position){
        //left
        troop_x=troop_x+horizontalQuantity*3/2*troop_width;
        troop_leftX=troop_leftX+horizontalQuantity*3/2*troop_width;
        troop_rightX=troop_rightX+horizontalQuantity*3/2*troop_width;
        picture->setPos(troop_x-(troop_width/2.0), troop_y-((troop_width/6.0*5)/2));
        leftPicture->setPos(troop_leftX-(troop_width/2.0), troop_y-((troop_width/6.0*5)/2));
        rightPicture->setPos(troop_rightX-(troop_width/2.0), troop_y-((troop_width/6.0*5)/2));


    }
    else{
        //right
        troop_x=troop_x-horizontalQuantity*3/2*troop_width;
        troop_leftX=troop_leftX-horizontalQuantity*3/2*troop_width;
        troop_rightX=troop_rightX-horizontalQuantity*3/2*troop_width;
        picture->setPos(troop_x-(troop_width/2.0), troop_y-((troop_width/6.0*5)/2));
        leftPicture->setPos(troop_leftX-(troop_width/2.0), troop_y-((troop_width/6.0*5)/2));
        rightPicture->setPos(troop_rightX-(troop_width/2.0), troop_y-((troop_width/6.0*5)/2));


    }
    showTroop();
    button->setGeometry(troop_x-(troop_width/4),troop_y-((troop_width/6*5)/2),troop_width/2, (troop_width/6*5));
}

void Troop::showTroop() {
    picture->show();
    leftPicture->show();
    rightPicture->show();
}

QGraphicsPixmapItem * Troop::getPicture() {
    return picture;
}

int Troop::numericalStrength() const {
    return troop_numericalStrength;

}

int Troop::attack() const {
    return troop_attack;
}

int Troop::x() const {
    return troop_x;
}

int Troop::y() const {
    return troop_y;
}

int Troop::leftX() const {
    return troop_leftX;
}

int Troop::rightX() const {
    return troop_rightX;
}

int Troop::width() {
    return   troop_width;
}

int Troop::height() {
    return troop_height;
}

void Troop::setPosition(int x, int y) {
    troop_x=x;
    troop_y=y;
    troop_rightX = troop_x+(horizontalQuantity*3/2*troop_width);
    troop_leftX = troop_x-(horizontalQuantity*3/2*troop_width);
    button->setGeometry(troop_x-troop_width/2,troop_y-troop_height/2,troop_width/2, troop_height);
    picture->setPos(troop_x-(troop_width/2.0), troop_y-((troop_width/6.0*5)/2));
    picture->show();
    leftPicture->setPos(troop_leftX-(troop_width/2.0), troop_y-((troop_width/6.0*5)/2));
    leftPicture->show();
    rightPicture->setPos(troop_rightX-(troop_width/2.0), troop_y-((troop_width/6.0*5)/2));
    rightPicture->show();
}

QVector<Troop *> Troop::attack(Troop *t1, Troop *t2) {
    if(t2->troop_attack/50<30){
        t1->troop_numericalStrength=t1->troop_numericalStrength-30;
    }
    else {
        t1->troop_numericalStrength = t1->troop_numericalStrength - t2->troop_attack / 50;
    }
    if(t1->troop_attack/50<30){
        t2->troop_numericalStrength=t2->troop_numericalStrength-30;
    }
    else {
        t2->troop_numericalStrength = t2->troop_numericalStrength - t1->troop_attack / 50;
    }


    QVector<Troop *> deadTroop;
    if(t1->troop_numericalStrength<0)  deadTroop.append(t1);
    if(t2->troop_numericalStrength<0)  deadTroop.append(t2);
    t1->troop_attack=t1->troop_numericalStrength*5;
    t2->troop_attack=t2->troop_numericalStrength*5;
    return deadTroop;
}

Troop::~Troop() {
for(QGraphicsProxyWidget * tem:proxyWidget) {
    scene.removeItem(tem);
}
    delete button;
    scene.removeItem(picture);
    delete picture;
    scene.removeItem(leftPicture);
    delete leftPicture ;
    scene.removeItem(rightPicture);
    delete rightPicture ;

}


