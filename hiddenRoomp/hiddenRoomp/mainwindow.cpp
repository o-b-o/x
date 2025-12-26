#include "mainwindow.h"
#include "openglwidget.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    pointsWidget = new PointsWidget(this);
    setCentralWidget(pointsWidget);
    resize(400, 400);
    pointsWidget->setFocus(); // enfoca la pantalla principal para permitir interaccion por medio del teclado

}

MainWindow::~MainWindow() {}
