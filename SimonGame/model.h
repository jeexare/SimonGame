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
 * @date 3/4/2026
 * Assignment 6: Simon Game
 */
class Model : public QObject
{
    Q_OBJECT

private:
    // Tracks the current input sequence length
    int progress;
    // Tracks the speed factor
    double speed;

    // Randomly generated sequences of 0s and 1s that corresponds to each button in the view
    vector<int> sequence;
    // The current buttons pressed by the users, as a sequence of 0s and 1s
    vector<int> inputSequence;

    // Player for the sound effects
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
    /**
     * @brief Model constructor
     * @param parent inherits from QObject
     */
    explicit Model(QObject *parent = nullptr);

    /**
     * @brief Model destructor. Deletes the sound effect pointers.
     */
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
     * @brief disableInputButtonsSignal emitted to disable the input buttons
     */
    void disableInputButtonsSignal();

    /**
     * @brief playButton0Signal is emitted when button 0 is pressed
     * @param soundEffect the sound effect player object
     * @param audioOutput object to play the audio
     */
    void playButton0Signal(QMediaPlayer* soundEffect, QAudioOutput* audioOutput);

    /**
     * @brief playButton1Signal is emitted when button 1 is pressed
     * @param soundEffect the sound effect player object
     * @param audioOutput object to play the audio
     */
    void playButton1Signal(QMediaPlayer* soundEffect, QAudioOutput* audioOutput);

    /**
     * @brief gameStartedSignal is emitted everytime the game starts
     * @param soundEffect the sound effect player object
     * @param audioOutput object to play the audio
     */
    void gameStartedSignal(QMediaPlayer* soundEffect, QAudioOutput* audioOutput);

    /**
     * @brief playerWonSignal is emitted when the player wins the game
     * @param soundEffect the sound effect player object
     * @param audioOutput object to play the audio
     */
    void playerWonSignal(QMediaPlayer* soundEffect, QAudioOutput* audioOutput);

    /**
     * @brief playerLostSignal is emitted when the player loses the game
     * @param soundEffect the sound effect player object
     * @param audioOutput object to play the audio
     */
    void playerLostSignal(QMediaPlayer* soundEffect, QAudioOutput* audioOutput);

    /**
     * @brief progressChangedSignal is emmited when the progress changes
     * @param currentProgress between 0-99
     */
    void progressChangedSignal(int currentProgress);

    /**
     * @brief playSequenceSignal emitted when it's time to play the sequence
     * @param sequence the sequence of 0s and 1s to display as highlighted buttons in the view
     * @param speed the speed factor to increase the highlighting by
     * @param soundEffect the sound effect player object
     * @param audioOutput object to play the audio
     */
    void playSequenceSignal(std::vector<int> sequence, double speed, QMediaPlayer* soundEffect, QAudioOutput* audioOutput);
};

#endif // MODEL_H
