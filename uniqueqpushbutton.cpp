#include "uniqueqpushbutton.h"

uniqueQPushButton::uniqueQPushButton(QPixmap buttonImage,QGraphicsScene & scene,double ax,double ay,double aw,double ah) {

    //set button

    setGeometry(ax,ay ,aw, ah);
    setStyleSheet("QPushButton { "
                  "border: none; background-color: transparent; "
                  "color: #FFD700;"
//                  "font-family: Alex Brush;"
                  "}");
    //set image


    image = new QGraphicsPixmapItem( buttonImage);
    QTransform transform;
    transform.scale(aw/buttonImage.width(), ah/buttonImage.height());
    image->setTransform(transform);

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

void uniqueQPushButton::deletePicture() {
    delete  image;

}

