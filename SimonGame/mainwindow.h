#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "model.h"
#include <QDebug>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @brief The MainWindow class outlines the View components and handles connections
 * between the View and the Model
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // Constructor that initializes the Model object to connect to
    MainWindow(Model* model, QWidget *parent = nullptr);

    // Destructor that deletes the pointers necessary for the audio
    ~MainWindow();

public slots:

    /**
     * @brief changeProgressBar Changes the View by updating the progress percentage
     * @param progress the progress to change the percentage progress value to
     */
    void changeProgressBar(int progress);

    /**
     * @brief startGame starts the game
     */
    void startGame();

    /**
     * @brief displaySequence Displays the sequence passed in from the Model. This flashes
     * the buttons on the View according to the passed in sequence, speeding up the flashes each time.
     * @param sequence the sequence of button alternations (between 0 and 1, each corresponding to a button)
     * @param speed the speed to increase the button flashes by
     * @param soundEffect the QmediaPlayer object to play the sound effect
     * @param audioOutput the QAudioOutput object to play the sound effect
     */
    void displaySequence(std::vector<int> sequence, double speed, QMediaPlayer* soundEffect, QAudioOutput* audioOutput);

    /**
     * @brief showPlayerLost Shows the screen and plays the sound according to the player
     * losing the game
     * @param soundEffect the QmediaPlayer object to play the sound effect
     * @param audioOutput the QAudioOutput object to play the sound effect
     */
    void showPlayerLost(QMediaPlayer* soundEffect, QAudioOutput* audioOutput);

    /**
     * @brief shpwPlayerWon Shows the screen and plays the sound according to the player
     * winning the game
     * @param soundEffect the QmediaPlayer object to play the sound effect
     * @param audioOutput the QAudioOutput object to play the sound effect
     */
    void showPlayerWon(QMediaPlayer* soundEffect, QAudioOutput* audioOutput);

    /**
     * @brief playButton0Sound plays the sound for button 0 when pressed
     * @param soundEffect the QmediaPlayer object to play the sound effect
     * @param audioOutput the QAudioOutput object to play the sound effect
     */
    void playButton0Sound(QMediaPlayer* soundEffect, QAudioOutput* audioOutput);

    /**
     * @brief playButton1Sound plays the sound for button 1 when pressed
     * @param soundEffect the QmediaPlayer object to play the sound effect
     * @param audioOutput the QAudioOutput object to play the sound effect
     */
    void playButton1Sound(QMediaPlayer* soundEffect, QAudioOutput* audioOutput);

    /**
     * @brief disableInputButtons disables the input buttons when the signal is emitted
     */
    void disableInputButtons();

private:
    // UI pointer
    Ui::MainWindow *ui;

    /**
     * @brief highlightButton helper method that uses QTimer single shot static method
     * to create the flashing buttons
     * @param buttonValue The value corresponding to the button to flash (0 or 1)
     * @param speed The speed of flashing the buttons to increment by (multiplies the time
     * delayed of flashing the buttons by this factor)
     * @param soundEffect The sound effect object used to play the sound
     */
    void highlightButton(int buttonValue, double speed, QMediaPlayer* soundEffect);
};
#endif // MAINWINDOW_H
