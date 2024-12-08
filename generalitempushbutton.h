#ifndef GENERALITEMPUSHBUTTON_H
#define GENERALITEMPUSHBUTTON_H

#include <QPushButton>
#include <QMouseEvent>

class generalItemPushButton : public QPushButton
{
    Q_OBJECT
public:
    generalItemPushButton(const QString &text= nullptr, QWidget *parent = nullptr) ;

protected:
    void mousePressEvent(QMouseEvent *event) override;

signals:
void rightClicked();
};
#endif // GENERALITEMPUSHBUTTON_H
