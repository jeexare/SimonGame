#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "model.h"
#include <QTimer>
#include <QDebug>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(Model* model, QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void changeProgressBar(int progress);

    void startGame();

    void displaySequence(std::vector<int> sequence);

private:
    Ui::MainWindow *ui;

    void highlightButton(int buttonValue);
};
#endif // MAINWINDOW_H
