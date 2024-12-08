#ifndef STARTER_H
#define STARTER_H

#include <ctime>
#include <random>
#include <string>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QImage>
#include <QTimer>
#include <QTime>
#include <QObject>
#include <QMediaPlayer>
#include <QMediaDevices>
#include <QAudioOutput>
#include <QPushButton>
#include <QComboBox>
#include <QGroupBox>
#include <QLabel>
#include <QHBoxLayout>
#include <QRandomGenerator>
#include "uniqueqpushbutton.h"

class Starter:public QGraphicsView {
    Q_OBJECT
public:
    Starter(int width,int height);
public slots:
    void bgChange();//change background
//    void bgmChange();//change backgroundmusic
public:

private:
    int width;
    int height;
    QString bgName;
    QString bgmName;
    QGraphicsScene * startScene;
    QGraphicsScene * selectScene;
    QImage * bg;
    QTimer *bgChangeTimer;
    QMediaPlayer * bgMusic;
    QTimer *bgmChangeTimer;
    QAudioOutput * audioOutput;
    uniqueQPushButton * startButton;
    QRandomGenerator generator;
friend class MainWindow;
};

#endif // STARTER_H
