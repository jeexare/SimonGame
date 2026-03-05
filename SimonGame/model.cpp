#include "model.h"

using std::rand;

/**
 * @authors Gabriela Rubio and Adlyn Holmes
 * @date 3/4/2026
 * Assignment 6: Simon Game
 */
Model::Model(QObject *parent)
    : QObject{parent}
{
    progress = 0; // percentage completion of the game
    speed = 1.0;

    sequence = {};
    inputSequence = {};

    soundEffect = new QMediaPlayer;
    audioOutput = new QAudioOutput;
    soundEffect->setAudioOutput(audioOutput);
}

Model::~Model()
{
    delete soundEffect;
    delete audioOutput;
}

bool Model::validateInputSequence()
{
    for (size_t i = 0; i < inputSequence.size(); i++)
        if (sequence.at(i) != inputSequence.at(i))
            return false;
    return true;
}

void Model::generateSequence()
{
    sequence.clear();
    srand(time(0)); // Seed the RNG
    int randomNumber;

    for (int i = 0; i < 100; i++)
    {
        randomNumber = rand() % 2; // Random number between 0-1
        sequence.push_back(randomNumber);
    }
}

void Model::gameBegins()
{
    // Reset progress and generate new sequence
    progress = 0;
    generateSequence();

    // Update view
    emit progressChangedSignal(progress);
    emit gameStartedSignal(soundEffect, audioOutput);
    emit playSequenceSignal(sequence, speed, soundEffect, audioOutput);
}

void Model::addInput(int buttonValue)
{
    inputSequence.push_back(buttonValue);

    // Emit sound for button pressed
    if (buttonValue == 1)
        emit playButton1Signal(soundEffect, audioOutput);
    else
        emit playButton0Signal(soundEffect, audioOutput);

    // Check that the input is valid
    bool isInputValid = validateInputSequence();

    // If input is invalid
    if (!isInputValid)
    {
        inputSequence.clear();
        emit playerLostSignal(soundEffect, audioOutput);
    }

    // If the player is done inputing for the current round's length
    else if ((int) inputSequence.size() == progress + 1)
    {
        // If the input is valid and we're not at the end of game
        if (progress < 99 && isInputValid)
        {
            inputSequence.clear();
            speed = speed - 0.05;
            emit disableInputButtonsSignal();
            QTimer::singleShot(1000, this, [this]() { emit playSequenceSignal(sequence, speed, soundEffect, audioOutput); });
        }

        // If end of game and input is valid
        else if (isInputValid)
        {
            inputSequence.clear();
            emit playerWonSignal(soundEffect, audioOutput);
        }

        // Increment progress at end of turn
        progress++;
        emit progressChangedSignal(progress);
    }
}
