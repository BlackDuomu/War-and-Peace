#include <QThread>
#include <QMediaPlayer>
#include <QMediaDevices>
#include <QAudioOutput>
#include <QTimer>
#include <QTime>
#include <QRandomGenerator>
#include <QSoundEffect>
#include <QDir>
#include <QDebug>

#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H




class musicPlayer : public QThread
{
    Q_OBJECT
public:
    explicit musicPlayer(QObject *parent = nullptr);
    void run() override;
private:
    QString bgmName;
    QString troopSoundName;

    QMediaPlayer * player;
    QMediaPlayer * troopSoundPlayer;
    QTimer *bgmChangeTimer;
    QAudioOutput * audioOutput1;
    QAudioOutput * audioOutput2;
    QRandomGenerator generator;

public slots:
    void bgmChange();
void militaryResponse();
};

#endif // MUSICPLAYER_H
