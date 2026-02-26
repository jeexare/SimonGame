#include "model.h"

using std::rand;

/**
 * @authors Gabriela Rubio and Adlyn Holmes
 * @date 2/25/2026 TODOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
 * Assignment 6: Simon Game
 */
Model::Model(QObject *parent)
    : QObject{parent}
{
    isPlaying = wonGame = lostGame = isPlayerTurn = false;

    progress = 0; // percentage completion of the game
    buttonCount = 2; // number of buttons on the UI

    sequence = {};
    inputSequence = {};
}

bool Model::validateInputSequence() {
    for (int i = 0; i < progress; i++)
        if (sequence[i] != inputSequence[i]) {
            inputSequence.clear();
            return false;
        }

    inputSequence.clear();
    return true;
}

void Model::generateSequence() {
    int randomNumber;
    for (int i = 0; i < 100; i++) {
        randomNumber = rand() % buttonCount;
        sequence.push_back(randomNumber);
    }
}

void Model::gameBegins() {
    sequence = generateSequence();
    emit gameStarted(sequence);
    isPlaying = true;
    emit playSequence();
}

void Model::addInput(int buttonValue) {
    inputSequence.push_back(buttonValue);

    if ((int) inputSequence.size() == progress) {
        if (progress < 99 && validateInputSequence()) {
            progress++;
            emit progressChanged(progress);
            emit playSequence();
        } else if (validateInputSequence()) {
            progress++;
            emit progressChanged(progress);
            wonGame = true;
            isPlaying = false;
            emit playerWon();
        } else {
            lostGame = true;
            isPlaying = false;
            progress = 0;
            emit progressChanged(progress);
            emit playerLost();
        }
    }
}
