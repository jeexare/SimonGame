#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFile>

MainWindow::MainWindow(Model* model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->loseLabel->hide();
    ui->winLabel->hide();

    // From View to Model
    connect(ui->button0,
            &QPushButton::clicked,
            model,
            [model](){ model->addInput(0); });

    connect(ui->button1,
            &QPushButton::clicked,
            model,
            [model](){ model->addInput(1); });

    connect(ui->startButton,
            &QPushButton::clicked,
            model,
            &Model::gameBegins);

    // From Model to View
    connect(model,
            &Model::disableInputButtonsSignal,
            this,
            &MainWindow::disableInputButtons);

    connect(model,
            &Model::progressChangedSignal,
            this,
            &MainWindow::changeProgressBar);

    connect(model,
            &Model::gameStartedSignal,
            this,
            &MainWindow::startGame);

    connect(model,
            &Model::playSequenceSignal,
            this,
            &MainWindow::displaySequence);

    connect(model,
            &Model::playerLostSignal,
            this,
            &MainWindow::showPlayerLost);

    connect(model,
            &Model::playerWonSignal,
            this,
            &MainWindow::showPlayerWon);

    connect(model,
            &Model::playButton0Signal,
            this,
            &MainWindow::playButton0Sound);

    connect(model,
            &Model::playButton1Signal,
            this,
            &MainWindow::playButton1Sound);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::changeProgressBar(int progress)
{
    ui->progressBar->setValue(progress);
}

void MainWindow::startGame()
{
    ui->startButton->setEnabled(false);
}

void MainWindow::disableInputButtons()
{
    ui->button0->setEnabled(false);
    ui->button1->setEnabled(false);
}

void MainWindow::displaySequence(vector<int> sequence, double speed, QMediaPlayer* soundEffect, QAudioOutput* audioOutput)
{
    int progress = ui->progressBar->value();

    audioOutput->setVolume(1.0);

    for (int i = 0; i < progress + 1; i++)
    {
        QTimer::singleShot((i * 1200) * speed, this, [this, sequence, i, speed, soundEffect] ()
        {
            if (sequence.at(i) == 0)
            {
                soundEffect->setSource(QUrl("qrc:/audio/8BitBeep0.mp3"));
                highlightButton(0, speed, soundEffect);
            }
            else
            {
                soundEffect->setSource(QUrl("qrc:/audio/8BitBeep1.mp3"));
                highlightButton(1, speed, soundEffect);
            }
        });
    }

    QTimer::singleShot(((progress + 1) * 1250) * speed, this, [this]()
    {
        ui->button0->setEnabled(true);
        ui->button1->setEnabled(true);
    });
}

void MainWindow::highlightButton(int buttonValue, double speed, QMediaPlayer* soundEffect)
{
    if (buttonValue == 0)
    {
        QString styleSheet0 = ui->button0->styleSheet();
        ui->button0->setStyleSheet("QPushButton#button0:disabled {background-color: rgb(255, 255, 255);}");
        soundEffect->play();

        QTimer::singleShot(900 * speed, this, [this] ()
        {
            ui->button0->setStyleSheet("");

        });
    } else if (buttonValue == 1)
    {
        QString styleSheet1 = ui->button1->styleSheet();
        ui->button1->setStyleSheet("QPushButton#button1:disabled {background-color: rgb(255, 255, 255);}");
        soundEffect->play();

        QTimer::singleShot(900 * speed, this, [this] ()
        {
            ui->button1->setStyleSheet("");
        });
    }
}

void MainWindow::showPlayerLost(QMediaPlayer* soundEffect, QAudioOutput* audioOutput)
{
    ui->loseLabel->show();

    soundEffect->setSource(QUrl("qrc:/audio/8BitLosingSound.mp3"));
    audioOutput->setVolume(1.0);
    soundEffect->play();

    QTimer::singleShot(2530, this, [this] () {
        ui->loseLabel->hide();
    });

    ui->startButton->setEnabled(true);
    ui->button0->setEnabled(false);
    ui->button1->setEnabled(false);
}

void MainWindow::showPlayerWon(QMediaPlayer* soundEffect, QAudioOutput* audioOutput)
{
    ui->winLabel->show();

    soundEffect->setSource(QUrl("qrc:/audio/8BitWinningSound.mp3"));
    audioOutput->setVolume(1.0);
    soundEffect->play();

    QTimer::singleShot(3000, this, [this] () {
        ui->winLabel->hide();
    });

    ui->startButton->setEnabled(true);
    ui->button0->setEnabled(false);
    ui->button1->setEnabled(false);
}

void MainWindow::playButton0Sound(QMediaPlayer* soundEffect, QAudioOutput* audioOutput)
{
    soundEffect->setSource(QUrl("qrc:/audio/8BitBeep0.mp3"));
    audioOutput->setVolume(1.0);
    soundEffect->play();
}

void MainWindow::playButton1Sound(QMediaPlayer* soundEffect, QAudioOutput* audioOutput)
{
    soundEffect->setSource(QUrl("qrc:/audio/8BitBeep1.mp3"));
    audioOutput->setVolume(1.0);
    soundEffect->play();
}
