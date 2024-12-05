#include "starter.h"

Starter::Starter(int width,int height=0):width(width),height(height) {

    //initialize

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
   


    //set background
    srand(time(nullptr)); // Seed the generator
    bgName="E:/C&C++/Qt/NationalWar/res/bg/"+std::to_string(rand()%34+1)+".jpg";
    bg = new QImage(bgName.data());
    * bg = bg->scaled(width,height);
    setBackgroundBrush(QBrush(QImage(*bg)));

    //set background timer

    bgChangeTimer = new QTimer();
    QObject::connect(bgChangeTimer,SIGNAL(timeout()),this,SLOT(bgChange()));
    bgChangeTimer->start(10000);

   // //set music

   // bgMusic = new QMediaPlayer;
   // audioOutput = new QAudioOutput;
   // bgMusic->setAudioOutput(audioOutput);
   // srand(time(nullptr)); // Seed the generator
   // bgmName="E:/C&C++/Qt/NationalWar/res/music/"+std::to_string(rand()%37+1)+".mp3";
   // bgMusic->setSource(QUrl::fromLocalFile(bgmName.data()));
   // audioOutput->setVolume(100);
   // bgMusic->play();
   // //set music change

   // bgmChangeTimer = new QTimer();
   // QObject::connect(bgmChangeTimer, SIGNAL(timeout()), this, SLOT(bgmChange()));
   // bgmChangeTimer->start(int(bgMusic->duration()));

    //set startScene

    startScene = new QGraphicsScene;
    setScene(startScene);
    startScene->setSceneRect(0,0,width,height);

    //set start button

    QPixmap pixmap("E:/C&C++/Qt/NationalWar/res/buttons/button.png");
    startButton= new uniqueQPushButton(pixmap,* startScene,100,height-110,pixmap.width()*1.5,pixmap.height()*1.5);
    startButton->setText("Start");
    startScene->addWidget(startButton);
    startButton->show();

    //set selectScene

//    selectScene = new QGraphicsScene;
//    QComboBox * comboBox = new QComboBox;
//    comboBox->addItem("Option 1");
//    comboBox->addItem("Option 2");
//    comboBox->addItem("Option 3");
//    comboBox->setGeometry(500, 500, 100, 100);
//    selectScene->addWidget(comboBox);
//    setScene(selectScene);
//    selectScene->setSceneRect(0,0,width,height);


}

void Starter::bgmChange() {
    srand(time(nullptr)); // Seed the generator
    bgmName="E:/C&C++/Qt/NationalWar/res/music/"+std::to_string(rand()%37+1)+".mp3";
    bgMusic->setSource(QUrl::fromLocalFile(bgmName.data()));
    audioOutput->setVolume(100);
    bgMusic->play();
    bgmChangeTimer->start(int(bgMusic->duration()));
}

void Starter::bgChange() {
    srand(time(nullptr)); // Seed the generator
    bgName="E:/C&C++/Qt/NationalWar/res/bg/"+std::to_string(rand()%34+1)+".jpg";
    bg = new QImage(bgName.data());
    * bg = bg->scaled(width,height);
    setBackgroundBrush(QBrush(QImage(*bg)));
}
