#include "wordindexwidget.h"
#include <QMessageBox>
#include <QPainter>
#include <QHeaderView>

WordIndexWidget::WordIndexWidget(QWidget *parent) : QWidget(parent)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setAutoFillBackground(false);

    setStyleSheet(
        "QLabel, QLineEdit, QTextEdit, QTableWidget, QPushButton {"
        "    background-color: rgba(0,0,0,150);"
        "    color: white;"
        "    border: 1px solid gray;"
        "    border-radius: 3px;"
        "    padding: 2px;"
        "}"
        "QPushButton:hover { background-color: rgba(50,50,50,200); }"
        );
    QVBoxLayout *layout = new QVBoxLayout(this);


    layout->addWidget(new QLabel("Текст для анализа:"));
    textEdit = new QTextEdit;
    textEdit->setPlaceholderText("Введите текст на русском или английском...");
    layout->addWidget(textEdit);


    QHBoxLayout *stopLayout = new QHBoxLayout;
    stopLayout->addWidget(new QLabel("Стоп-слова (через запятую):"));
    stopWordsEdit = new QLineEdit;
    stopWordsEdit->setPlaceholderText("например: и, в, на, с, а, но, или");
    stopLayout->addWidget(stopWordsEdit);
    addStopButton = new QPushButton("Добавить");
    stopLayout->addWidget(addStopButton);
    removeStopButton = new QPushButton("Удалить выбранное");
    stopLayout->addWidget(removeStopButton);
    clearStopButton = new QPushButton("Очистить все стоп-слова");
    stopLayout->addWidget(clearStopButton);
    layout->addLayout(stopLayout);


    QHBoxLayout *actionLayout = new QHBoxLayout;
    buildButton = new QPushButton("Построить индекс");
    clearButton = new QPushButton("Очистить результат");
    actionLayout->addWidget(buildButton);
    actionLayout->addWidget(clearButton);
    layout->addLayout(actionLayout);


    layout->addWidget(new QLabel("Результат (слово → позиции):"));
    resultTable = new QTableWidget;
    resultTable->setColumnCount(2);
    resultTable->setHorizontalHeaderLabels({"Слово", "Позиции (номера слов)"});
    resultTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    resultTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(resultTable);


    connect(buildButton, &QPushButton::clicked, this, &WordIndexWidget::onBuildIndex);
    connect(addStopButton, &QPushButton::clicked, this, &WordIndexWidget::onAddStopWords);
    connect(removeStopButton, &QPushButton::clicked, this, &WordIndexWidget::onRemoveStopWord);
    connect(clearStopButton, &QPushButton::clicked, this, &WordIndexWidget::onClearStopWords);
    connect(clearButton, &QPushButton::clicked, this, &WordIndexWidget::onClear);
}



void WordIndexWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QPixmap bgPixmap("D:/Laba3/gravityFallsFon.jpg");
    if (!bgPixmap.isNull()) {
        painter.drawPixmap(rect(), bgPixmap);
    } else {
        painter.fillRect(rect(), QColor(40, 40, 80));
    }
    QWidget::paintEvent(event);
}

void WordIndexWidget::showError(const QString &msg)
{
    QMessageBox::warning(this, "Ошибка", msg);
}

void WordIndexWidget::onAddStopWords()
{
    QString stopText = stopWordsEdit->text().trimmed();
    if (stopText.isEmpty()) return;

    QStringList words = stopText.split(',', Qt::SkipEmptyParts);
    for (const QString &w : words) {
        wordIndex.addStopWord(w.toStdString());
    }
    stopWordsEdit->clear();
    QMessageBox::information(this, "Готово", QString("Добавлено %1 стоп-слов(а).").arg(words.size()));
}

void WordIndexWidget::onRemoveStopWord()
{
    QString stopText = stopWordsEdit->text().trimmed();
    if (stopText.isEmpty()) {
        showError("Введите стоп-слово для удаления (в точном соответствии)");
        return;
    }

    wordIndex.removeStopWord(stopText.toStdString());
    stopWordsEdit->clear();
    QMessageBox::information(this, "Готово", "Стоп-слово удалено (если существовало).");
}

void WordIndexWidget::onClearStopWords()
{

    wordIndex = WordAndIndexes();
    QMessageBox::information(this, "Готово", "Все стоп-слова удалены.");
}

void WordIndexWidget::onBuildIndex()
{
    QString text = textEdit->toPlainText();
    if (text.isEmpty()) {
        showError("Введите текст для анализа.");
        return;
    }

    try {
        wordIndex.buildIndex(text.toStdString());
        updateResultTable();
    } catch (const std::exception& e) {
        showError(e.what());
    }
}

void WordIndexWidget::updateResultTable()
{
    const auto& entries = wordIndex.getEntries();
    int rowCount = entries.GetLength();
    resultTable->setRowCount(rowCount);
    for (int i = 0; i < rowCount; ++i) {
        const WordAnalitics& entry = entries.Get(i);
        resultTable->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(entry.word_)));

        QString positions;
        for (int j = 0; j < entry.positions_.GetLength(); ++j) {
            positions += QString::number(entry.positions_.Get(j));
            if (j < entry.positions_.GetLength() - 1) positions += ", ";
        }
        resultTable->setItem(i, 1, new QTableWidgetItem(positions));
    }
    resultTable->resizeColumnsToContents();
}

void WordIndexWidget::onClear()
{
    resultTable->setRowCount(0);

}
