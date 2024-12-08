#include "generalitempushbutton.h"

generalItemPushButton::generalItemPushButton(const QString &text, QWidget *parent) : QPushButton(text, parent) {

}

void generalItemPushButton::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::RightButton) {
        emit rightClicked();
    }
    QPushButton::mousePressEvent(event);

}
