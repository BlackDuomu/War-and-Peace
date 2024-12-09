#include "musicplayer.h"

musicPlayer::musicPlayer(QObject *parent): QThread{parent}{







    generator=QRandomGenerator();
 //set bgm

     player = new QMediaPlayer;
     audioOutput1 = new QAudioOutput;
     audioOutput1->setVolume(100);
     player->setAudioOutput(audioOutput1);
     generator.seed(QTime::currentTime().msec()); // Seed the generator
     bgmName="E:/C&C++/Qt/NationalWar/res/music/"+QString::number(generator.generate()%37+1)+".mp3";
     player->setSource(QUrl::fromLocalFile(bgmName));


     //set music change

     bgmChangeTimer = new QTimer();
     QObject::connect(bgmChangeTimer, SIGNAL(timeout()), this, SLOT(bgmChange()));
    bgmChangeTimer->start(int(player->duration()));
//    player->play();

     troopSoundPlayer = new QMediaPlayer () ;
     audioOutput2 = new QAudioOutput;
     audioOutput2->setVolume(100);
     troopSoundPlayer->setAudioOutput(audioOutput2);
}

void musicPlayer::run() {


}

void musicPlayer::bgmChange() {
    generator.seed(QTime::currentTime().msec()); // Seed the generator
    bgmName="E:/C&C++/Qt/NationalWar/res/music/"+QString::number(generator.generate()%37+1)+".mp3";
    player->setSource(QUrl::fromLocalFile(bgmName));
//    player->play();
    bgmChangeTimer->start(int(player->duration()));
}

void musicPlayer::militaryResponse() {
    troopSoundName="E:/C&C++/Qt/NationalWar/res/troopSound/"+QString::number(generator.generate()%4+1)+".wav";
    troopSoundPlayer->setSource(QUrl::fromLocalFile(troopSoundName));
//    troopSoundPlayer->play();

}
