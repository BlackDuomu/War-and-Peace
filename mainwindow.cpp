#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    //initialize

    showFullScreen();

    //create starter

    starter = new Starter(width(),height());
    setCentralWidget(starter);
    starter->show();

    //connect to game

    connect(starter->startButton, SIGNAL(clicked()),this, SLOT(toGame()));


}

MainWindow::~MainWindow() {}

void MainWindow::toGame() {
    game = new Game(width(),height());
    setCentralWidget(game);
    game->show();
}
