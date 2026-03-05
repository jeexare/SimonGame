#include "mainwindow.h"
#include "model.h"
#include <QApplication>

/**
 * @authors Adlyn Holmes and Gabriela Rubio
 * Github: @adlynholmes and @jeexare
 * https://github.com/UofU-CS3505/cs3505-assignment6-adlynholmes
 *
 * We added audio output for user feedback. When pressing buttons,
 * or displaying the sequence, winning, losing or starting the game,
 * an 8-bit sound is played.
 *
 * @date 3/4/2026
 *
 * @brief qMain Runs the loop for the QT Widget App
 * @param argc amount of parameters
 * @param argv parameter list
 * @return exit code
 */

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Model model;
    MainWindow w(&model);
    w.show();
    return a.exec();
}
