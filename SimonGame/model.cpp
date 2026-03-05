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
    isPlaying = wonGame = lostGame = false;

    progress = 0; // percentage completion of the game
    buttonCount = 2; // number of buttons on the UI
    speed = 1.0;

    sequence = {};
    inputSequence = {};
    sequenceSize = 5;

    soundEffect = new QMediaPlayer;
    audioOutput = new QAudioOutput;
    soundEffect->setAudioOutput(audioOutput);
}

Model::~Model() {
    delete soundEffect;
    delete audioOutput;
}

bool Model::validateInputSequence()
{
    for (int i = 0; i < 1; i++)
        if (sequence.at(i) != inputSequence.at(i))
            return false;

    return true;
}

void Model::generateSequence()
{
    srand(time(0));
    int randomNumber;
    for (int i = 0; i < sequenceSize; i++)
    {
        randomNumber = rand() % buttonCount;
        sequence.push_back(randomNumber);
    }
}

void Model::gameBegins()
{
    generateSequence();
    emit gameStartedSignal(soundEffect, audioOutput);
    isPlaying = true;
    emit playSequenceSignal(sequence, speed, soundEffect, audioOutput);
}

void Model::addInput(int buttonValue)
{

    inputSequence.push_back(buttonValue);

    if (buttonValue == 1)
    {
        // soundEffect->stop();
        qDebug() << "Button 1 pressed: " << soundEffect->isPlaying();
        soundEffect->setSource(QUrl("qrc:/audio/8BitBeep1.mp3"));
        audioOutput->setVolume(1.0);
        soundEffect->play();
    }
    else
    {
        qDebug() << "Button 0 pressed: " << soundEffect->isPlaying();;
        // soundEffect->stop();
        soundEffect->setSource(QUrl("qrc:/audio/8BitBeep0.mp3"));
        audioOutput->setVolume(1.0);
        soundEffect->play();
    }

    // CHECK FOR BUG: LOSING ON FIRST TURN, THEN COPY NEXT GAMES SEQUENCE then it crashes --------------------------------------------
    if (!validateInputSequence())
    {
        inputSequence.clear();
        sequence.clear();
        progress = 0;
        emit progressChangedSignal(progress);
        lostGame = true;
        isPlaying = false;
        emit playerLostSignal(soundEffect, audioOutput);
    }
    else if ((int) inputSequence.size() == progress + 1)
    {
        if (progress < sequenceSize - 1 && validateInputSequence())
        {
            inputSequence.clear();
            progress++;
            speed = speed - 0.05;
            emit progressChangedSignal(progress);
            emit playSequenceSignal(sequence, speed, soundEffect, audioOutput);
        }
        else if (validateInputSequence())
        {
            inputSequence.clear();
            sequence.clear();
            progress++;
            emit progressChangedSignal(progress);
            wonGame = true;
            isPlaying = false;
            emit playerWonSignal(soundEffect, audioOutput);
        }

    }


}
