#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(Model* model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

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
            [this](vector<int> sequence){ this->displaySequence(sequence); });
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

void MainWindow::displaySequence(vector<int> sequence)
{
    int progress = ui->progressBar->value();

    ui->button0->setEnabled(false);
    ui->button1->setEnabled(false);

    for (int i = 0; i < progress + 1; i++)
    {
        // Add a singleshot that wraps the if-statement
        // the time increases with progress, to delay the buttons highlighting
        QTimer::singleShot(i * 1200, this, [this, sequence, i] ()
        {
            if (sequence.at(i) == 0)
            {
                highlightButton(0); // Add speed parameter
            } else
            {
                highlightButton(1);
            }
        });

    }

    QTimer::singleShot((progress + 1) * 1210, this, [this]()
    {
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

        QTimer::singleShot(1000, this, [this]()
        {
            ui->button0->setStyleSheet("");
        });
    } else if (buttonValue == 1)
    {
        QString styleSheet1 = ui->button1->styleSheet();
        ui->button1->setStyleSheet("QPushButton#button1:disabled {background-color: rgb(255, 255, 255);}");

        QTimer::singleShot(1000, this, [this]()
        {
            ui->button1->setStyleSheet("");
        });
    }
}
