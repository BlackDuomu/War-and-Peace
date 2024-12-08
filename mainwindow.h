#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsView>
#include <QGraphicsScene>
#include "starter.h"
#include "game.h"
#include "musicplayer.h"


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private:
    Starter * starter;
    Game * game;
    musicPlayer * player;
public slots:
    void toGame();//to main game view

};
#endif // MAINWINDOW_H
