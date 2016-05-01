#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->graphicsView->setScene(&mScene);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing, true);

    showMaximized();
    mScene.showInfo("Chirpan");


}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::resizeEvent(QResizeEvent *e)
{
    QMainWindow::resizeEvent(e);

    ui->graphicsView->setSceneRect(rect());
    mScene.onSizeChanged(rect());
}
