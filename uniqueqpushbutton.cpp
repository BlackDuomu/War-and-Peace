#include "uniqueqpushbutton.h"

uniqueQPushButton::uniqueQPushButton(QPixmap buttonImage,QGraphicsScene & scene,double ax,double ay,double aw,double ah) :buttonImage(buttonImage){

    //set button

    setGeometry(ax,ay ,aw, ah);
    setStyleSheet("QPushButton { "
                  "border: none; background-color: transparent; "
                  "color: #FFD700;"
//                  "font-family: Alex Brush;"
                  "}");
    //set image

    buttonImage = buttonImage.scaled(aw, ah, Qt::KeepAspectRatio);
    image = new QGraphicsPixmapItem( buttonImage);

    //set scene

    scene.addItem(image);
    image->setPos(ax, ay);
    image->show();


}

void uniqueQPushButton::setZValue(int z) {
    image->setZValue(z);
}

void uniqueQPushButton::setPos(double ax, double ay, double aw, double ah) {
    setGeometry(ax,ay,aw,ah);
    image->setPos(ax,ay);
    QTransform transform;
    QRectF rect = image->boundingRect();
    transform.scale(aw/rect.width(), ah/rect.height());
    image->setTransform(transform);
}

