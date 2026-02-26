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
}

void MainWindow::displaySequence()
{
    int progress = ui->progressBar->value();
    for (int i = 0; i < progress; i++)
    {
        if (viewSequence[i] == 0)
        {
            ui->button0->setEnabled(true);
            ui->button0->setEnabled(false);
        } else
        {
            ui->button1->setEnabled(true);
            ui->button1->setEnabled(false);
        }
    }
}
