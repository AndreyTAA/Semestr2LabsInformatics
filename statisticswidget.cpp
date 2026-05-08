#include "statisticswidget.h"
#include "TaskA-8.h"
#include <QMessageBox>
#include <QTextStream>
#include <QPainter>
#include <QToolTip>
#include <QFile>
#include <QDebug>
#include <sstream>
#include <string>

StatisticsWidget::StatisticsWidget(QWidget *parent) : QWidget(parent)
{

    setAttribute(Qt::WA_TranslucentBackground);
    setAutoFillBackground(false);


    setStyleSheet(
        "QLabel, QComboBox, QSpinBox, QLineEdit {"
        "    background-color: rgba(0,0,0,150);"
        "    color: white;"
        "    border: 1px solid gray;"
        "    border-radius: 3px;"
        "    padding: 2px;"
        "}"
        "QPushButton {"
        "    background-color: rgba(0,0,0,180);"
        "    color: white;"
        "    border: 1px solid gray;"
        "    border-radius: 5px;"
        "    padding: 5px;"
        "}"
        "QPushButton:hover { background-color: rgba(50,50,50,200); }"
        "QTextEdit { background-color: rgba(0,0,0,150); color: white; }"
        );
    helperLabel = new QLabel(this);
    helperMovie = new QMovie("D:/Laba3/shrekGIF.gif");
    helperLabel->setMovie(helperMovie);
    helperLabel->setScaledContents(true);
    helperLabel->resize(60,60);
    helperLabel->hide();
    helperTimer = new QTimer(this);
    helperTimer->setSingleShot(true);
    connect(helperTimer, &QTimer::timeout, helperLabel, &QLabel::hide);

    soundEffect = new QSoundEffect(this);
    soundEffect->setSource(QUrl::fromLocalFile("D:/Laba3/shrek_audio.wav"));
    soundEffect->setVolume(1.0);
    if (!QFile::exists("D:/Laba3/shrek_audio.wav")){
        qDebug()<<"Звуковой файл не найден";
    }

    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->addWidget(new QLabel("Тип данных:"));
    typeCombo = new QComboBox;
    typeCombo->addItems({"Целые числа (int)", "Вещественные числа (double)", "Строки (string)"});
    layout->addWidget(typeCombo);

    layout->addWidget(new QLabel("Множество элементов (через запятую):"));
    elementsEdit = new QLineEdit;
    layout->addWidget(elementsEdit);

    QHBoxLayout *nLayout = new QHBoxLayout;
    nLayout->addWidget(new QLabel("Количество последовательностей (n):"));
    nSpin = new QSpinBox;
    nSpin->setRange(1, 50);
    nSpin->setValue(5);
    nLayout->addWidget(nSpin);
    layout->addLayout(nLayout);

    QHBoxLayout *lenLayout = new QHBoxLayout;
    lenLayout->addWidget(new QLabel("Длина каждой последовательности:"));
    lenSpin = new QSpinBox;
    lenSpin->setRange(1, 100);
    lenSpin->setValue(20);
    lenLayout->addWidget(lenSpin);
    layout->addLayout(lenLayout);

    QHBoxLayout *subLayout = new QHBoxLayout;
    subLayout->addWidget(new QLabel("Длина подпоследовательности:"));
    subseqLenSpin = new QSpinBox;
    subseqLenSpin->setRange(1, 20);
    subseqLenSpin->setValue(3);
    subLayout->addWidget(subseqLenSpin);
    layout->addLayout(subLayout);

    computeButton = new QPushButton("Сгенерировать и вычислить");
    layout->addWidget(computeButton);

    resultEdit = new QTextEdit;
    resultEdit->setReadOnly(true);
    resultEdit->setFontFamily("Courier New");
    layout->addWidget(resultEdit);

    connect(computeButton, &QPushButton::clicked, this, &StatisticsWidget::onCompute);
}

void StatisticsWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QPixmap bgPixmap("D:/Laba3/shrekHouse.jpg");
    if (!bgPixmap.isNull()) {
        painter.drawPixmap(rect(), bgPixmap);
    } else {
        painter.fillRect(rect(), QColor(40, 40, 80));
    }
    QWidget::paintEvent(event);
}

void StatisticsWidget::showError(const QString &message)
{
    QMessageBox::warning(this, "Ошибка", message);
}

void StatisticsWidget::onCompute()
{

    int typeIdx = typeCombo->currentIndex();


    QString elementsText = elementsEdit->text().trimmed();
    if (elementsText.isEmpty()) {
        showHelper(elementsEdit, "Поле множества элементов не может быть пустым");
        return;
    }
    QStringList parts = elementsText.split(',', Qt::SkipEmptyParts);
    if (parts.isEmpty()) {
        showHelper(elementsEdit, "Некорректный формат. Введите числа через запятую.");
        return;
    }


    size_t n = static_cast<size_t>(nSpin->value());
    size_t len = static_cast<size_t>(lenSpin->value());
    size_t subseqLen = static_cast<size_t>(subseqLenSpin->value());
    if (subseqLen > len) {
        showHelper(subseqLenSpin, "Длина подпоследовательности не может быть больше длины последовательности");
        return;
    }


    if (typeIdx == 0) {
        ArraySequence<int> items;
        bool ok;
        for (const QString &p : parts) {
            int val = p.toInt(&ok);
            if (!ok) {
                showHelper(elementsEdit, "Некорректное целое число: " + p);
                return;
            }
            items.Append(val);
        }
        try {
            Statistics<int> stats(items, n, len);
            auto repeats = stats.getElementsWithMaxRepeats();
            auto subseqs = stats.getSubsequencesWithProperFrequency(subseqLen);


            QString output;
            output += QString("=== Сгенерировано %1 последовательностей длины %2 ===\n").arg(n).arg(len);
            output += "Множество элементов: { ";
            for (int i = 0; i < items.GetLength(); ++i) {
                output += QString::number(items.Get(i));
                if (i < items.GetLength() - 1) output += ", ";
            }
            output += " }\n\n";


            for (size_t i = 0; i < n; ++i) {
                output += QString("Последовательность %1:\n").arg(i+1);

                SegmentedDeque<int> seq = stats.getSequences().Get(i);
                output += "  [ ";
                for (size_t k = 0; k < seq.GetLength(); ++k) {
                    output += QString::number(seq[k]);
                    if (k < seq.GetLength() - 1) output += ", ";
                }
                output += " ]\n";


                int elem = repeats.Get(i).first;
                size_t cnt = repeats.Get(i).second;
                output += QString("  Элемент с максимальным числом повторений подряд: %1 (повторений: %2)\n").arg(elem).arg(cnt);


                auto seqSubs = subseqs.Get(i);
                if (seqSubs.GetLength() == 0) {
                    output += "  Нет подпоследовательностей с частотой в диапазоне средняя ±15%.\n";
                } else {
                    output += "  Подходящие подпоследовательности:\n";
                    for (int j = 0; j < seqSubs.GetLength(); ++j) {
                        SegmentedDeque<int> sub = seqSubs.Get(j);
                        output += "    [ ";
                        for (size_t k = 0; k < sub.GetLength(); ++k) {
                            output += QString::number(sub[k]);
                            if (k < sub.GetLength() - 1) output += ", ";
                        }
                        output += " ]\n";
                    }
                }
                output += "\n";
            }
            resultEdit->setText(output);
        } catch (const std::exception& e) {
            showHelper(computeButton, QString("Ошибка: ") + e.what());
        }
    }
    else if (typeIdx == 1) {
        ArraySequence<double> items;
        bool ok;
        for (const QString &p : parts) {
            double val = p.toDouble(&ok);
            if (!ok) {
                showHelper(elementsEdit, "Некорректное вещественное число: " + p);
                return;
            }
            items.Append(val);
        }
        try {
            Statistics<double> stats(items, n, len);
            auto repeats = stats.getElementsWithMaxRepeats();
            auto subseqs = stats.getSubsequencesWithProperFrequency(subseqLen);

            QString output;
            output += QString("=== Сгенерировано %1 последовательностей длины %2 ===\n").arg(n).arg(len);
            output += "Множество элементов: { ";
            for (int i = 0; i < items.GetLength(); ++i) {
                output += QString::number(items.Get(i));
                if (i < items.GetLength() - 1) output += ", ";
            }
            output += " }\n\n";

            for (size_t i = 0; i < n; ++i) {
                output += QString("Последовательность %1:\n").arg(i+1);
                SegmentedDeque<double> seq = stats.getSequences().Get(i);
                output += "  [ ";
                for (size_t k = 0; k < seq.GetLength(); ++k) {
                    output += QString::number(seq[k]);
                    if (k < seq.GetLength() - 1) output += ", ";
                }
                output += " ]\n";

                double elem = repeats.Get(i).first;
                size_t cnt = repeats.Get(i).second;
                output += QString("  Элемент с максимальным числом повторений подряд: %1 (повторений: %2)\n").arg(elem).arg(cnt);

                auto seqSubs = subseqs.Get(i);
                if (seqSubs.GetLength() == 0) {
                    output += "  Нет подпоследовательностей с частотой в диапазоне средняя ±15%.\n";
                } else {
                    output += "  Подходящие подпоследовательности:\n";
                    for (int j = 0; j < seqSubs.GetLength(); ++j) {
                        SegmentedDeque<double> sub = seqSubs.Get(j);
                        output += "    [ ";
                        for (size_t k = 0; k < sub.GetLength(); ++k) {
                            output += QString::number(sub[k]);
                            if (k < sub.GetLength() - 1) output += ", ";
                        }
                        output += " ]\n";
                    }
                }
                output += "\n";
            }
            resultEdit->setText(output);
        } catch (const std::exception& e) {
            showHelper(computeButton, QString("Ошибка: ") + e.what());
        }
    }
    else if (typeIdx == 2) {
        ArraySequence<std::string> items;
        for (const QString &p : parts) {
            items.Append(p.toStdString());
        }
        try {
            Statistics<std::string> stats(items, n, len);
            auto repeats = stats.getElementsWithMaxRepeats();
            auto subseqs = stats.getSubsequencesWithProperFrequency(subseqLen);

            QString output;
            output += QString("=== Сгенерировано %1 последовательностей длины %2 ===\n").arg(n).arg(len);
            output += "Множество элементов: { ";
            for (int i = 0; i < items.GetLength(); ++i) {
                output += QString::fromStdString(items.Get(i));
                if (i < items.GetLength() - 1) output += ", ";
            }
            output += " }\n\n";

            for (size_t i = 0; i < n; ++i) {
                output += QString("Последовательность %1:\n").arg(i+1);
                SegmentedDeque<std::string> seq = stats.getSequences().Get(i);
                output += "  [ ";
                for (size_t k = 0; k < seq.GetLength(); ++k) {
                    output += QString::fromStdString(seq[k]);
                    if (k < seq.GetLength() - 1) output += ", ";
                }
                output += " ]\n";

                std::string elem = repeats.Get(i).first;
                size_t cnt = repeats.Get(i).second;
                output += QString("  Элемент с максимальным числом повторений подряд: %1 (повторений: %2)\n").arg(QString::fromStdString(elem)).arg(cnt);

                auto seqSubs = subseqs.Get(i);
                if (seqSubs.GetLength() == 0) {
                    output += "  Нет подпоследовательностей с частотой в диапазоне средняя ±15%.\n";
                } else {
                    output += "  Подходящие подпоследовательности:\n";
                    for (int j = 0; j < seqSubs.GetLength(); ++j) {
                        SegmentedDeque<std::string> sub = seqSubs.Get(j);
                        output += "    [ ";
                        for (size_t k = 0; k < sub.GetLength(); ++k) {
                            output += QString::fromStdString(sub[k]);
                            if (k < sub.GetLength() - 1) output += ", ";
                        }
                        output += " ]\n";
                    }
                }
                output += "\n";
            }
            resultEdit->setText(output);
        } catch (const std::exception& e) {
            showHelper(computeButton, QString("Ошибка: ") + e.what());
        }
    }
}

void StatisticsWidget::showHelper(QWidget *target, const QString &message)
{
    if (helperTimer->isActive()) helperTimer->stop();


    QPoint globalCenter = target->mapToGlobal(target->rect().center());
    QPoint localPos = this->mapFromGlobal(globalCenter);


    int helperW = helperLabel->width();
    int helperH = helperLabel->height();


    int x = localPos.x() + target->width() / 2 + 15;
    int y = localPos.y() - helperH / 2;


    if (x + helperW > this->width()) {
        x = localPos.x() - target->width() / 2 - helperW - 15;
    }

    if (x < 0) x = 0;

    if (x + helperW > this->width()) x = this->width() - helperW;


    if (y < 0) y = 0;
    if (y + helperH > this->height()) y = this->height() - helperH;

    helperLabel->move(x, y);
    helperMovie->start();
    helperLabel->show();
    helperLabel->raise();
    helperLabel->activateWindow();
    helperTimer->start(4000);
    if (soundEffect && soundEffect->status() == QSoundEffect::Ready)
        soundEffect->play();
    QToolTip::showText(target->mapToGlobal(QPoint(0, target->height())), message, target);
}

void StatisticsWidget::showHelper(const QPoint &globalPos, const QString &message)
{
    if (helperTimer->isActive()) helperTimer->stop();

    QPoint localPos = this->mapFromGlobal(globalPos);
    int x = localPos.x() + 20;
    int y = localPos.y() - helperLabel->height() / 2;

    if (x + helperLabel->width() > this->width())
        x = localPos.x() - helperLabel->width() - 20;
    if (y < 0) y = 0;
    if (y + helperLabel->height() > this->height())
        y = this->height() - helperLabel->height();

    qDebug() << "Showing helper at" << x << y;
    while (soundEffect->status() != QSoundEffect::Ready){
    }
    helperLabel->move(x, y);
    helperMovie->start();
    helperLabel->show();
    helperLabel->raise();
    helperTimer->start(6000);
    soundEffect->play();

    QToolTip::showText(globalPos, message);
}


