#include "troop.h"



Troop::Troop(int ax, int ay, int aw, int ah, QGraphicsScene &scene,QPixmap image) {
    //set basic data

    //set this

    scene.addWidget(this);

    //set button

    button = new QPushButton();
    button->setGeometry(ax-aw/2,ay-ah/2,aw/2, ah);
    button->setStyleSheet("QPushButton { "
                          "border: none; background-color: transparent; "
                          "color: #FFD700;"
                          "}");
    scene.addWidget(button);
    QObject::connect(button, SIGNAL(clicked()),this, SLOT(touch()));


//    set image

    image = image.scaled(aw, (aw/6*5), Qt::KeepAspectRatio);
    picture = new QGraphicsPixmapItem( image);


    //set scene

    scene.addItem(picture);
    picture->setPos(ax-(aw/2.0), ay-((aw/6.0*5)/2));
    picture->setZValue(11);
    //set scene

    scene.addItem(picture);
   picture->setPos(ax-aw/2, ay-ah/2);
    picture->show();
}

void Troop::touch() {

}

QGraphicsPixmapItem * Troop::getPicture() {
    return picture;
}
