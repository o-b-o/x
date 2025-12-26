#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>


class PointsWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
   PointsWidget *pointsWidget;

};

#endif // MAINWINDOW_H
