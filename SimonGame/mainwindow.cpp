#include "mainwindow.h"
#include "ui_mainwindow.h"

/**
 * @brief MainWindow::MainWindow the view for our UI component
 * @param model the model object for the backend
 * @param parent inherits from QMainWindow
 *
 * @authors Gabriela Rubio and Adlyn Holmes
 * @date 3/4/2026
 * Assignment 6: Simon Game
 */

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

void MainWindow::displaySequence(vector<int> sequence, double speed, QMediaPlayer* soundEffect)
{
    int progress = ui->progressBar->value();

    for (int i = 0; i < progress + 1; i++)
    {
        // Increase waiting time to flash the next button in the sequence
        QTimer::singleShot((i * 1200) * speed, this, [this, sequence, i, speed, soundEffect] ()
        {
            if (sequence.at(i) == 0)
            {
                soundEffect->setSource(QUrl("qrc:/audio/8BitBeep0.mp3")); // Set sound to button 0
                highlightButton(0, speed, soundEffect);
            }
            else
            {
                soundEffect->setSource(QUrl("qrc:/audio/8BitBeep1.mp3")); // Set sound to button 1
                highlightButton(1, speed, soundEffect);
            }
        });
    }

    // Enable buttons after sequence is done playing
    QTimer::singleShot(((progress + 1) * 1250) * speed, this, [this]()
    {
        ui->button0->setEnabled(true);
        ui->button1->setEnabled(true);
    });
}

void MainWindow::highlightButton(int buttonValue, double speed, QMediaPlayer* soundEffect)
{
    soundEffect->play();

    if (buttonValue == 0)  // Highlight button 0
    {
        ui->button0->setStyleSheet("QPushButton#button0:disabled {background-color: rgb(255, 255, 255);}");
        QTimer::singleShot(1000 * speed, this, [this] ()
        {
            ui->button0->setStyleSheet("");
        });
    }
    else if (buttonValue == 1) // Highlight button 1
    {
        ui->button1->setStyleSheet("QPushButton#button1:disabled {background-color: rgb(255, 255, 255);}");
        QTimer::singleShot(1000 * speed, this, [this] ()
        {
            ui->button1->setStyleSheet("");
        });
    }
}

void MainWindow::showPlayerLost(QMediaPlayer* soundEffect)
{
    // Show and hide label
    ui->loseLabel->show();
    QTimer::singleShot(2530, this, [this] () {
        ui->loseLabel->hide();
    });

    // Play sound
    soundEffect->setSource(QUrl("qrc:/audio/8BitLosingSound.mp3"));
    soundEffect->play();

    // Enable and disable buttons
    ui->startButton->setEnabled(true);
    ui->button0->setEnabled(false);
    ui->button1->setEnabled(false);
}

void MainWindow::showPlayerWon(QMediaPlayer* soundEffect)
{
    // Show and hide label
    ui->winLabel->show();
    QTimer::singleShot(3000, this, [this] () {
        ui->winLabel->hide();
    });

    // Play sound
    soundEffect->setSource(QUrl("qrc:/audio/8BitWinningSound.mp3"));
    soundEffect->play();

    // Enable and disable buttons
    ui->startButton->setEnabled(true);
    ui->button0->setEnabled(false);
    ui->button1->setEnabled(false);
}

void MainWindow::playButton0Sound(QMediaPlayer* soundEffect)
{
    soundEffect->setSource(QUrl("qrc:/audio/8BitBeep0.mp3"));
    soundEffect->play();
}

void MainWindow::playButton1Sound(QMediaPlayer* soundEffect)
{
    soundEffect->setSource(QUrl("qrc:/audio/8BitBeep1.mp3"));
    soundEffect->play();
}
