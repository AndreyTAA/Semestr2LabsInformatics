#ifndef WORDINDEXWIDGET_H
#define WORDINDEXWIDGET_H

#include <QWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QLabel>
#include "TaskA-12.h"

class WordIndexWidget : public QWidget
{
    Q_OBJECT
public:
    explicit WordIndexWidget(QWidget *parent = nullptr);

private slots:
    void onBuildIndex();
    void onAddStopWords();
    void onRemoveStopWord();
    void onClear();
    void onClearStopWords();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QTextEdit   *textEdit;
    QLineEdit   *stopWordsEdit;
    QPushButton *buildButton;
    QPushButton *addStopButton;
    QPushButton *removeStopButton;
    QPushButton *clearStopButton;
    QPushButton *clearButton;
    QTableWidget *resultTable;

    WordAndIndexes wordIndex;

    void updateResultTable();
    void showError(const QString &msg);
};

#endif // WORDINDEXWIDGET_H
