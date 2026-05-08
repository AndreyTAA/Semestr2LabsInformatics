#include "mainwindow.h"
#include "hanoitower.h"
#include "matrixwidget.h"
#include <QMenuBar>
#include <QMenu>
#include <QAction>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("Корпорация мультяшек");
    resize(900, 600);

    stackedWidget = new QStackedWidget(this);
    setCentralWidget(stackedWidget);


    hanoiWidget = new HanoiWidget(this);
    stackedWidget->addWidget(hanoiWidget);

    MatrixCalculatorWidget = new MatrixWidget(this);
    stackedWidget->addWidget(MatrixCalculatorWidget);

    sequencesWidget = new MainWindowSequences(this);
    stackedWidget->addWidget(sequencesWidget);


    QMenu *tasksMenu = menuBar()->addMenu("Задания");
    QAction *hanoiAction = new QAction("Ханойская башня", this);
    QAction *matrixCalculatorAction = new QAction("Калькулятор матриц",this);
    connect(hanoiAction, &QAction::triggered, this, &MainWindow::showHanoiPage);
    connect(matrixCalculatorAction, &QAction::triggered, this, &MainWindow::showMatrixPage);
    tasksMenu->addAction(hanoiAction);
    tasksMenu->addAction(matrixCalculatorAction);

    statisticsWidget = new StatisticsWidget(this);
    stackedWidget->addWidget(statisticsWidget);
    QAction *statsAction = new QAction("Задача A‑8 (статистика последовательностей)", this);
    connect(statsAction, &QAction::triggered, [this]() { stackedWidget->setCurrentWidget(statisticsWidget); });
    tasksMenu->addAction(statsAction);

    wordIndexWidget = new WordIndexWidget(this);
    stackedWidget->addWidget(wordIndexWidget);
    QAction *wordIndexAction = new QAction("Словарь слов (A-12)", this);
    connect(wordIndexAction, &QAction::triggered, [this]() { stackedWidget->setCurrentWidget(wordIndexWidget); });
    tasksMenu->addAction(wordIndexAction);


    QAction *sequencesAction = new QAction("Работа с последовательностями", this);
    connect(sequencesAction, &QAction::triggered, [this]() {
        stackedWidget->setCurrentWidget(sequencesWidget);
    });
    tasksMenu->addAction(sequencesAction);


    stackedWidget->setCurrentWidget(hanoiWidget);
}

MainWindow::~MainWindow() {}

void MainWindow::showHanoiPage(){
    stackedWidget->setCurrentWidget(hanoiWidget);
}

void MainWindow::showMatrixPage(){
    stackedWidget->setCurrentWidget(MatrixCalculatorWidget);
}
