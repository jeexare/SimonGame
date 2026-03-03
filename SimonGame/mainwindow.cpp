#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(Model* model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // timerId = startTimer(1000);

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
            &Model::progressChanged,
            this,
            &MainWindow::changeProgressBar);

    connect(model,
            &Model::gameStartedSignal,
            this,
            &MainWindow::startGame);

    connect(model,
            &Model::playSequence,
            this,
            [this](vector<int> sequence){ this->displaySequence(sequence);});


}

MainWindow::~MainWindow()
{
    // killTimer(timerId);
    delete ui;
}

void MainWindow::changeProgressBar(int progress)
{
    ui->progressBar->valueChanged(progress);
}

void MainWindow::startGame()
{
    ui->startButton->setEnabled(false);
}

void MainWindow::displaySequence(vector<int> sequence)
{
    int progress = ui->progressBar->value();

    qDebug() << "Running displaySequence";
    qDebug() << "Progress: " << progress;

    for (int i = 0; i < progress + 1; i++)
    {
        // Add a singleshot that wraps the if-statement
        // the time increases with progress, to delay the buttons highlighting
        QTimer::singleShot(progress * 1000, this, [this, sequence, i] () {
            if (sequence.at(i) == 0)
            {
                qDebug() << "viewSequence[i] == 0";
                highlightButton(0); // Add speed parameter
                // Find a way to pause code so it doesn't run everything at the same time
            } else
            {
                qDebug() << "viewSequence[i] == 1";
                highlightButton(1);
            }
        });

    }

    QTimer::singleShot((progress + 1) * 1010, this, [this]() {
        ui->button0->setEnabled(true);
        ui->button1->setEnabled(true);
    });
}


void MainWindow::highlightButton(int buttonValue)
{
    if (buttonValue == 0)
    {
        QString styleSheet0 = ui->button0->styleSheet();
        ui->button0->setStyleSheet("QPushButton#button0:disabled {background-color: rgb(255, 255, 255);}");

        QTimer::singleShot(1000, this, [this]() {
            ui->button0->setStyleSheet("");
        });
    } else if (buttonValue == 1)
    {
        QString styleSheet1 = ui->button1->styleSheet();
        ui->button1->setStyleSheet("QPushButton#button1:disabled {background-color: rgb(255, 255, 255);}");

        QTimer::singleShot(1000, this, [this]() {
            ui->button1->setStyleSheet("");
        });
    }
}

// void MainWindow::timerEvent(QTimerEvent *event)
// {

// }
