#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include "statisticswidget.h"
#include "wordindexwidget.h"
#include "MonstersCorporation.h"

class HanoiWidget;
class MatrixWidget;
class StatisticsWidget;
class WordIndexWidget;
class MainWindowSequneces;


class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void showHanoiPage();
    void showMatrixPage();

private:
    QStackedWidget *stackedWidget;
    HanoiWidget *hanoiWidget;
    MatrixWidget *MatrixCalculatorWidget;
    StatisticsWidget *statisticsWidget;
    WordIndexWidget *wordIndexWidget;
    MainWindowSequences *sequencesWidget;

};

#endif // MAINWINDOW_H


