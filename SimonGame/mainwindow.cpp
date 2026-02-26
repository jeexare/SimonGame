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
            &Model::gameStarted,
            this,
            [this](vector<int> sequence){ this->startGame(sequence);});

    connect(model,
            &Model::playSequence,
            this,
            &MainWindow::displaySequence);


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

void MainWindow::startGame(vector<int> sequence)
{
    ui->startButton->setEnabled(false);
    viewSequence = sequence;
    qDebug() << viewSequence;
}

void MainWindow::displaySequence()
{
    int progress = ui->progressBar->value();
    // QTimer *timer = new QTimer(this);

    // connect(timer, SIGNAL(timeout()), this, SLOT(highlightButton0()));
    // connect(timer, SIGNAL(timeout()), this, SLOT(highlightButton1()));

    qDebug() << "Running displaySequence";
    qDebug() << "Progress: " << progress;

    for (int i = 0; i < progress + 1; i++)
    {
        // Add a singleshot that wraps the if-statement
        // the time increases with progress, to delay the buttons highlighting
        if (viewSequence.at(i) == 0)
        {
            qDebug() << "viewSequence[i] == 0";
            highlightButton(0); // Add speed parameter
            // Find a way to pause code so it doesn't run everything at the same time
        } else
        {
            qDebug() << "viewSequence[i] == 1";
            highlightButton(1);
        }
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
