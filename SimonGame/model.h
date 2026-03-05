#ifndef MODEL_H
#define MODEL_H

#include <QObject>
#include <vector>
#include <QDebug>
#include <QTimer>
#include <QMediaPlayer>
#include <QAudioOutput>

using std::vector;

/**
 * @brief The Model class
 * This class handles the backend logic for the Simon game.
 * It handles the state of the game, the data for the progress,
 * user input sequence, and the generation of a sequence.
 *
 * Uses integers to correspond to the buttons on the UI,
 * as well as boolean variables to keep track of the game's status.
 *
 * @authors Gabriela Rubio and Adlyn Holmes
 * @date 2/25/2026 TODOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
 * Assignment 6: Simon Game
 */
class Model : public QObject
{
    Q_OBJECT

private:
    bool isPlaying;
    bool wonGame;
    bool lostGame;
    // bool isPlayerTurn; Check if we need later TODOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO

    int progress;
    double speed;
    int buttonCount;

    vector<int> sequence;
    vector<int> inputSequence;
    int sequenceSize;

    QMediaPlayer* soundEffect;
    QAudioOutput* audioOutput;

    /**
     * @brief validateInputSequence checks the input sequence from the user against the established sequence.
     * @return whether or not the user's input sequence is valid (true if valid, false if otherwise)
     */
    bool validateInputSequence();
    /**
     * @brief generateSequence generates a sequence of integers starting with 0s and 1s (for
     *        two buttons). Each integer corresponds to a button (red or blue) on the view.
     * @return the sequence of integers that correspond to which button should light up.
     */
    void generateSequence();


public:
    explicit Model(QObject *parent = nullptr);

    ~Model();

public slots:
    /**
     * @brief gameBegins Sets the random sequence vector,
     *        and signals to the view to start the game and display the sequence
     */
    void gameBegins();

    /**
     * @brief addInput receives button pressed, and updates the input vector accordingly
     * @param buttonValue the integer value corresponding to the button pressed
     */
    void addInput(int buttonValue);

signals:
    /**
     * @brief startGame is emitted everytime the game starts
     * @param sequence the sequence for this game
     */
    void gameStartedSignal(QMediaPlayer* soundEffect, QAudioOutput* audioPlayer);

    /**
     * @brief hasWon is emitted when the player wins the game
     */
    void playerWonSignal(QMediaPlayer* soundEffect, QAudioOutput* audioPlayer);

    /**
     * @brief hasLost is emitted when the player loses the game
     */
    void playerLostSignal(QMediaPlayer* soundEffect, QAudioOutput* audioPlayer);

    /**
     * @brief progressChanged is emmited when the progress changes
     * @param currentProgress between 0-99
     */
    void progressChangedSignal(int currentProgress);

    /**
     * @brief playSequence emitted when it's time to play the sequence
     */
    void playSequenceSignal(std::vector<int> sequence, double speed, QMediaPlayer* soundEffect, QAudioOutput* audioOutput);
};

#endif // MODEL_H
