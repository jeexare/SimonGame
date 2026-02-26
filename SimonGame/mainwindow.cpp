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

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::changeProgressBar(int progress)
{
    ui->progressBar->valueChanged(progress);
}

