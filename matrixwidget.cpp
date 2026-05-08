#include "matrixwidget.h"
#include <QMovie>
#include <QToolTip>
#include <QPainter>
#include <QTimer>
#include <QHeaderView>
#include <QMessageBox>
#include <QFile>
#include <QDebug>

MatrixWidget::MatrixWidget(QWidget *parent) : QWidget(parent)
{

    setAttribute(Qt::WA_TranslucentBackground);
    setAutoFillBackground(false);


    setStyleSheet(
        "QTableWidget { background-color: rgba(255,255,255,200); }"
        "QPushButton, QGroupBox, QLabel, QLineEdit { background-color: rgba(255,255,255,200); }"
        );

    QHBoxLayout *mainLayout = new QHBoxLayout(this);

    helperLabel = new QLabel(this);
    helperMovie = new QMovie("D:/Laba3/minion-minions.gif");
    helperLabel->setMovie(helperMovie);
    helperLabel->setScaledContents(true);
    helperLabel->resize(60,60);
    helperLabel->hide();
    helperTimer = new QTimer(this);
    helperTimer->setSingleShot(true);
    connect(helperTimer, &QTimer::timeout, helperLabel, &QLabel::hide);

    soundEffect = new QSoundEffect(this);
    soundEffect->setSource(QUrl::fromLocalFile("D:/Laba3/smeh-minonov.wav"));
    soundEffect->setVolume(1.0);

    if (!QFile::exists("D:/Laba3/smeh-minonov.wav")) {
        qDebug() << "Предупреждение: звуковой файл не найден";
    }

    QVBoxLayout *controlLayout = new QVBoxLayout;

    QGroupBox *groupA = new QGroupBox("Матрица A");
    QVBoxLayout *layoutA = new QVBoxLayout;
    QHBoxLayout *sizeALayout = new QHBoxLayout;
    sizeALayout->addWidget(new QLabel("Строки:"));
    rowsASpin = new QSpinBox;
    rowsASpin->setRange(1, 10);
    sizeALayout->addWidget(rowsASpin);
    sizeALayout->addWidget(new QLabel("Столбцы:"));
    colsASpin = new QSpinBox;
    colsASpin->setRange(1, 10);
    sizeALayout->addWidget(colsASpin);
    setSizeAButton = new QPushButton("Установить");
    sizeALayout->addWidget(setSizeAButton);
    layoutA->addLayout(sizeALayout);
    tableA = new QTableWidget;
    tableA->setMinimumSize(200, 150);
    layoutA->addWidget(tableA);
    groupA->setLayout(layoutA);
    controlLayout->addWidget(groupA);

    QGroupBox *groupB = new QGroupBox("Матрица B");
    QVBoxLayout *layoutB = new QVBoxLayout;
    QHBoxLayout *sizeBLayout = new QHBoxLayout;
    sizeBLayout->addWidget(new QLabel("Строки:"));
    rowsBSpin = new QSpinBox;
    rowsBSpin->setRange(1, 10);
    sizeBLayout->addWidget(rowsBSpin);
    sizeBLayout->addWidget(new QLabel("Столбцы:"));
    colsBSpin = new QSpinBox;
    colsBSpin->setRange(1, 10);
    sizeBLayout->addWidget(colsBSpin);
    setSizeBButton = new QPushButton("Установить");
    sizeBLayout->addWidget(setSizeBButton);
    layoutB->addLayout(sizeBLayout);
    tableB = new QTableWidget;
    tableB->setMinimumSize(200, 150);
    layoutB->addWidget(tableB);
    groupB->setLayout(layoutB);
    controlLayout->addWidget(groupB);

    QGroupBox *opsGroup = new QGroupBox("Операции");
    QGridLayout *opsLayout = new QGridLayout;

    QPushButton *addBtn = new QPushButton("A + B");
    QPushButton *subBtn = new QPushButton("A - B");
    QPushButton *mulScalarBtn = new QPushButton("Умножить на скаляр");
    QPushButton *mulBtn = new QPushButton("A * B");
    QPushButton *transposeBtn = new QPushButton("Транспонировать A");
    QPushButton *detBtn = new QPushButton("Определитель A");
    QPushButton *invBtn = new QPushButton("Обратная A");
    QPushButton *refBtn = new QPushButton("REF (ступенчатый вид)");
    QPushButton *rrefBtn = new QPushButton("RREF сокращенный ступенчатый вид");
    QPushButton *rankBtn = new QPushButton("Ранг A");
    QPushButton *normBtn = new QPushButton("Норма A");

    opsLayout->addWidget(addBtn, 0, 0);
    opsLayout->addWidget(subBtn, 0, 1);
    opsLayout->addWidget(mulScalarBtn, 0, 2);
    opsLayout->addWidget(mulBtn, 1, 0);
    opsLayout->addWidget(transposeBtn, 1, 1);
    opsLayout->addWidget(detBtn, 1, 2);
    opsLayout->addWidget(invBtn, 2, 0);
    opsLayout->addWidget(refBtn, 2, 1);
    opsLayout->addWidget(rrefBtn, 2, 2);
    opsLayout->addWidget(rankBtn, 3, 0);
    opsLayout->addWidget(normBtn, 3, 1);

    opsGroup->setLayout(opsLayout);
    controlLayout->addWidget(opsGroup);

    QHBoxLayout *scalarLayout = new QHBoxLayout;
    scalarLayout->addWidget(new QLabel("Скаляр:"));
    scalarEdit = new QLineEdit("1");
    scalarLayout->addWidget(scalarEdit);
    controlLayout->addLayout(scalarLayout);
    controlLayout->addStretch();

    QVBoxLayout *resultLayout = new QVBoxLayout;
    resultLayout->addWidget(new QLabel("Результат:"));
    tableResult = new QTableWidget;
    tableResult->setMinimumSize(300, 300);
    resultLayout->addWidget(tableResult);

    mainLayout->addLayout(controlLayout, 1);
    mainLayout->addLayout(resultLayout, 1);

    connect(setSizeAButton, &QPushButton::clicked, this, &MatrixWidget::onSetSizeA);
    connect(setSizeBButton, &QPushButton::clicked, this, &MatrixWidget::onSetSizeB);
    connect(addBtn, &QPushButton::clicked, this, &MatrixWidget::onAdd);
    connect(subBtn, &QPushButton::clicked, this, &MatrixWidget::onSubtract);
    connect(mulScalarBtn, &QPushButton::clicked, this, &MatrixWidget::onMultiplyScalar);
    connect(mulBtn, &QPushButton::clicked, this, &MatrixWidget::onMultiply);
    connect(transposeBtn, &QPushButton::clicked, this, &MatrixWidget::onTranspose);
    connect(detBtn, &QPushButton::clicked, this, &MatrixWidget::onDeterminant);
    connect(invBtn, &QPushButton::clicked, this, &MatrixWidget::onInverse);
    connect(refBtn, &QPushButton::clicked, this, &MatrixWidget::onRef);
    connect(rrefBtn, &QPushButton::clicked, this, &MatrixWidget::onRref);
    connect(rankBtn, &QPushButton::clicked, this, &MatrixWidget::onRank);
    connect(normBtn, &QPushButton::clicked, this, &MatrixWidget::onNorm);

    rowsASpin->setValue(3);
    colsASpin->setValue(3);
    rowsBSpin->setValue(3);
    colsBSpin->setValue(3);
    onSetSizeA();
    onSetSizeB();
}

MatrixWidget::~MatrixWidget() {}

void MatrixWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QPixmap pixmap("D:/Laba3/minions_bg.jpg");
    if (!pixmap.isNull()) {
        painter.drawPixmap(rect(), pixmap);
    } else {
        painter.fillRect(rect(), QColor(200, 200, 255));
        qDebug() << "Файл D:/Laba3/minions_bg.jpg не найден или не может быть загружен";
    }
    QWidget::paintEvent(event);
}

void MatrixWidget::resizeTable(QTableWidget *table, int rows, int cols)
{
    table->setRowCount(rows);
    table->setColumnCount(cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (!table->item(i, j)) {
                table->setItem(i, j, new QTableWidgetItem("0"));
            }
        }
    }
}

bool MatrixWidget::getMatrixFromTable(QTableWidget *table, Matrix &outMatrix)
{
    int rows = table->rowCount();
    int cols = table->columnCount();
    Matrix m(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            QTableWidgetItem *item = table->item(i, j);
            bool ok;
            double val = item ? item->text().toDouble(&ok) : 0.0;
            if (!ok) {
                QModelIndex idx = table->model()->index(i, j);
                QRect cellRect = table->visualRect(idx);
                QPoint globalCenter = table->viewport()->mapToGlobal(cellRect.center());
                showHelper(globalCenter, "Ошибка в ячейке (" + QString::number(i+1) + "," + QString::number(j+1) + "): '" + item->text() + "' не число");
                return false;
            }
            m.set(i, j, val);
        }
    }
    outMatrix = m;
    return true;
}

void MatrixWidget::displayMatrix(const Matrix& m, QTableWidget *table)
{
    int rows = m.getRows();
    int cols = m.getCols();
    resizeTable(table, rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            table->item(i, j)->setText(QString::number(m.get(i, j)));
        }
    }
}

void MatrixWidget::showResultInTable(const Matrix& m)
{
    displayMatrix(m, tableResult);
}

void MatrixWidget::showResultInText(const QString& text)
{
    tableResult->clear();
    tableResult->setRowCount(1);
    tableResult->setColumnCount(1);
    tableResult->setItem(0, 0, new QTableWidgetItem(text));
}

void MatrixWidget::onSetSizeA()
{
    resizeTable(tableA, rowsASpin->value(), colsASpin->value());
}

void MatrixWidget::onSetSizeB()
{
    resizeTable(tableB, rowsBSpin->value(), colsBSpin->value());
}

void MatrixWidget::onAdd()
{
    Matrix A, B;
    if (!getMatrixFromTable(tableA, A)) return;
    if (!getMatrixFromTable(tableB, B)) return;
    try {
        Matrix C = A.add(B);
        showResultInTable(C);
    } catch (const std::exception& e) {
        showHelper(tableA, QString("Ошибка при сложении: ") + e.what());
    }
}

void MatrixWidget::onSubtract()
{
    Matrix A, B;
    if (!getMatrixFromTable(tableA, A)) return;
    if (!getMatrixFromTable(tableB, B)) return;
    try {
        Matrix C = A.add(B.multiplyScalar(-1));
        showResultInTable(C);
    } catch (const std::exception& e) {
        showHelper(tableA, QString("Ошибка при вычитании: ") + e.what());
    }
}

void MatrixWidget::onMultiplyScalar()
{
    bool ok;
    double s = scalarEdit->text().toDouble(&ok);
    if (!ok) {
        showHelper(scalarEdit, "Введите число (например, 2.5)");
        return;
    }
    if (scalarEdit->text().trimmed().isEmpty()) {
        showHelper(scalarEdit, "Поле скаляра не может быть пустым");
        return;
    }
    Matrix A;
    if (!getMatrixFromTable(tableA, A)) return;
    Matrix C = A.multiplyScalar(s);
    showResultInTable(C);
}

void MatrixWidget::onMultiply()
{
    Matrix A, B;
    if (!getMatrixFromTable(tableA, A)) return;
    if (!getMatrixFromTable(tableB, B)) return;
    try {
        Matrix C = A.multiply(B);
        showResultInTable(C);
    } catch (const std::exception& e) {
        showHelper(tableA, QString("Ошибка умножения матриц: ") + e.what());
    }
}

void MatrixWidget::onTranspose()
{
    Matrix A;
    if (!getMatrixFromTable(tableA, A)) return;
    Matrix C = A.transpose();
    showResultInTable(C);
}

void MatrixWidget::onDeterminant()
{
    Matrix A;
    if (!getMatrixFromTable(tableA, A)) return;
    try {
        double det = A.determinant();
        showResultInText(QString("Определитель = %1").arg(det));
    } catch (const std::exception& e) {
        showHelper(tableA, QString("Ошибка взятия определителя: ") + e.what());
    }
}

void MatrixWidget::onInverse()
{
    Matrix A;
    if (!getMatrixFromTable(tableA, A)) return;
    try {
        Matrix inv = A.inverse();
        showResultInTable(inv);
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void MatrixWidget::onRef()
{
    Matrix A;
    if (!getMatrixFromTable(tableA, A)) return;
    try {
        A.toRowEchelonForm();
        showResultInTable(A);
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void MatrixWidget::onRref()
{
    Matrix A;
    if (!getMatrixFromTable(tableA, A)) return;
    try {
        A.toReducedRowEchelonForm();
        showResultInTable(A);
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void MatrixWidget::onRank()
{
    Matrix A;
    if (!getMatrixFromTable(tableA, A)) return;
    try {
        int r = A.rank();
        showResultInText(QString("Ранг = %1").arg(r));
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void MatrixWidget::onNorm()
{
    Matrix A;
    if (!getMatrixFromTable(tableA, A)) return;
    try {
        double n = A.norm();
        showResultInText(QString("Евклидова норма = %1").arg(n));
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void MatrixWidget::showHelper(QWidget *target, const QString &message)
{
    if (helperTimer->isActive()) helperTimer->stop();

    QPoint globalTopLeft = target->mapToGlobal(QPoint(0, 0));
    QPoint localPos = this->mapFromGlobal(globalTopLeft);
    int x = localPos.x() + target->width() + 10;
    int y = localPos.y();

    if (x + helperLabel->width() > this->width())
        x = localPos.x() - helperLabel->width() - 10;

    helperLabel->move(x, y);
    helperMovie->start();
    helperLabel->show();
    helperLabel->raise();
    helperLabel->activateWindow();
    helperTimer->start(6000);


    if (!soundEffect || soundEffect->status() != QSoundEffect::Ready) {
        delete soundEffect;
        soundEffect = new QSoundEffect(this);
        soundEffect->setSource(QUrl::fromLocalFile("D:/Laba3/smeh-minonov.wav"));
        soundEffect->setVolume(1.0);
    }
    soundEffect->play();

    QToolTip::showText(target->mapToGlobal(QPoint(0, target->height())), message, target);
}

void MatrixWidget::showHelper(const QPoint& globalPos, const QString& message)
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

    helperLabel->move(x, y);
    helperMovie->start();
    helperLabel->show();
    helperLabel->raise();
    helperLabel->activateWindow();
    helperTimer->start(6000);



    if (!soundEffect || soundEffect->status() != QSoundEffect::Ready) {
        delete soundEffect;
        soundEffect = new QSoundEffect(this);
        soundEffect->setSource(QUrl::fromLocalFile("D:/Laba3/smeh-minonov.wav"));
        soundEffect->setVolume(1.0);
    }
    soundEffect->play();

    QToolTip::showText(globalPos, message);
}
