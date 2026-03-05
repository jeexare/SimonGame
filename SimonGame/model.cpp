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
    {
        if (sequence.at(i) != inputSequence.at(i))
        {
            return false;
        }
    }

    return true;
}

void Model::generateSequence()
{
    srand(time(0));
    int randomNumber;

    for (int i = 0; i < 100; i++)
    {
        randomNumber = rand() % 2;
        sequence.push_back(randomNumber);
    }
}

void Model::gameBegins()
{
    progress = 0;
    generateSequence();

    emit progressChangedSignal(progress);
    emit gameStartedSignal(soundEffect, audioOutput);
    emit playSequenceSignal(sequence, speed, soundEffect, audioOutput);
}

void Model::addInput(int buttonValue)
{
    inputSequence.push_back(buttonValue);

    if (buttonValue == 1)
    {
        soundEffect->setSource(QUrl("qrc:/audio/8BitBeep1.mp3"));
        audioOutput->setVolume(1.0);
        soundEffect->play();
    }
    else
    {
        soundEffect->setSource(QUrl("qrc:/audio/8BitBeep0.mp3"));
        audioOutput->setVolume(1.0);
        soundEffect->play();
    }

    if (!validateInputSequence())
    {
        inputSequence.clear();
        sequence.clear();
        progress = 0;
        emit progressChangedSignal(progress);
        emit playerLostSignal(soundEffect, audioOutput);
    }
    else if ((int) inputSequence.size() == progress + 1)
    {
        if (progress < 99 && validateInputSequence())
        {
            inputSequence.clear();
            progress++;
            speed = speed - 0.05;
            emit progressChangedSignal(progress);
            QTimer::singleShot(1000, this, [this]() { emit playSequenceSignal(sequence, speed, soundEffect, audioOutput); });
        }
        else if (validateInputSequence())
        {
            inputSequence.clear();
            sequence.clear();
            progress++;
            emit progressChangedSignal(progress);
            emit playerWonSignal(soundEffect, audioOutput);
        }

    }


}
