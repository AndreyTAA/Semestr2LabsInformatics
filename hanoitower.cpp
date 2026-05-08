#include "hanoitower.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QSpinBox>
#include <QLabel>
#include <QMessageBox>

HanoiWidget::HanoiWidget(QWidget *parent)
    : QWidget(parent)
    , ringsCount(3)
    , currentMoveIndex(0)
{

    setAttribute(Qt::WA_TranslucentBackground);
    setAutoFillBackground(false);

    setStyleSheet(
        "QLabel { color: white; font-weight: bold; background-color: rgba(0,0,0,150); border-radius: 3px; padding: 2px; }"
        "QSpinBox { background-color: rgba(0,0,0,180); color: white; border: 1px solid gray; border-radius: 3px; }"
        "QPushButton { background-color: rgba(0,0,0,180); color: white; border: 1px solid gray; border-radius: 5px; padding: 5px; }"
        "QPushButton:hover { background-color: rgba(50,50,50,200); }"
        "QTextEdit { background-color: rgba(0,0,0,180); color: white; }"
        );

    setMinimumSize(800, 400);

    animationTimer = new QTimer(this);
    animationTimer->setInterval(500);
    connect(animationTimer, &QTimer::timeout, this, &HanoiWidget::nextMove);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(createControlPanel());

    logPanel = createLogPanel();
    logPanel->setVisible(false);
    mainLayout->addWidget(logPanel);

    resetState();
}

HanoiWidget::~HanoiWidget() {}

void HanoiWidget::setRingsCount(int n)
{
    if (n <= 0) return;
    ringsCount = n;
    reset();
}

void HanoiWidget::resetState()
{
    for (int i = 0; i < 3; ++i)
        rods[i].clear();

    for (int i = ringsCount; i >= 1; --i)
        rods[0].push(i);

    currentMoveIndex = 0;
    moves.clear();
    if (logTextEdit)
        logTextEdit->clear();
    update();
}

void HanoiWidget::reset()
{
    resetState();
    if (animationTimer->isActive())
        animationTimer->stop();
}

void HanoiWidget::generateMoves(int n, int from, int to, int via)
{
    if (n == 1) {
        moves.append(QString("%1 %2").arg(from).arg(to));
    } else {
        generateMoves(n - 1, from, via, to);
        moves.append(QString("%1 %2").arg(from).arg(to));
        generateMoves(n - 1, via, to, from);
    }
}

void HanoiWidget::solve()
{
    if (animationTimer->isActive())
        animationTimer->stop();

    resetState();
    moves.clear();
    generateMoves(ringsCount, 0, 2, 1);
    currentMoveIndex = 0;
    animationTimer->start();
}

void HanoiWidget::performMove(int from, int to)
{
    if (rods[from].isEmpty()) return;
    int ring = rods[from].pop();
    if (!rods[to].isEmpty() && rods[to].top() < ring) {
        rods[from].push(ring);
        QMessageBox::warning(this, "Ошибка", "Нельзя положить большее кольцо на меньшее!");
        return;
    }
    rods[to].push(ring);
}

void HanoiWidget::nextMove()
{
    if (currentMoveIndex >= moves.size()) {
        animationTimer->stop();
        logTextEdit->append("Решение завершено!");
        return;
    }

    QString move = moves[currentMoveIndex];
    QStringList parts = move.split(' ');
    int from = parts[0].toInt();
    int to   = parts[1].toInt();

    performMove(from, to);
    updateLog(QString("Переместить кольцо с %1 на %2").arg(from+1).arg(to+1));

    currentMoveIndex++;
    update();
}

void HanoiWidget::updateLog(const QString& move)
{
    if (logTextEdit)
        logTextEdit->append(move);
}

void HanoiWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);


    QPixmap bgPixmap("D:/Laba3/hanoi_bg.jpg");
    if (!bgPixmap.isNull()) {
        painter.drawPixmap(rect(), bgPixmap);
    } else {

        painter.fillRect(rect(), QColor(240, 240, 240));
    }


    painter.setRenderHint(QPainter::Antialiasing);

    int width = this->width();
    int height = this->height();

    int baseY = height - 50;
    int rodTopY = height - 200;
    int spacing = width / 4;
    int rodPositions[3] = { spacing, 2 * spacing, 3 * spacing };

    painter.setPen(QPen(Qt::black, 3));
    painter.drawLine(50, baseY, width - 50, baseY);

    int maxRingSize = ringsCount;
    int maxRingWidth = spacing - 30;

    for (int i = 0; i < 3; ++i) {
        int x = rodPositions[i];
        painter.drawLine(x, baseY, x, rodTopY);

        QStack<int> stack = rods[i];
        int ringCount = stack.size();

        for (int j = 0; j < ringCount; ++j) {
            int ringSize = stack[j];
            int ringWidth = (ringSize * maxRingWidth) / maxRingSize;
            if (ringWidth < 10) ringWidth = 10;
            int rectX = x - ringWidth / 2;
            int rectY = baseY - (j + 1) * 20;
            painter.setBrush(QBrush(QColor(100 + ringSize * 20, 150, 200)));
            painter.drawRoundedRect(rectX, rectY, ringWidth, 18, 5, 5);
        }
    }
}

QWidget* HanoiWidget::createControlPanel()
{
    QWidget *panel = new QWidget;
    QHBoxLayout *layout = new QHBoxLayout(panel);
    QLabel *label = new QLabel("Количество колец:");
    label->setFixedHeight(20);
    label->setAlignment(Qt::AlignCenter);
    layout->addWidget(label);
    ringsSpinBox = new QSpinBox;
    ringsSpinBox->setRange(1, 10);
    ringsSpinBox->setValue(ringsCount);
    layout->addWidget(ringsSpinBox);

    QPushButton *setRingsButton = new QPushButton("Установить");
    layout->addWidget(setRingsButton);
    connect(setRingsButton, &QPushButton::clicked, [this]() {
        setRingsCount(ringsSpinBox->value());
    });

    toggleLogButton = new QPushButton("Показать лог");
    connect(toggleLogButton, &QPushButton::clicked, [this]() {
        bool visible = logPanel->isVisible();
        logPanel->setVisible(!visible);
        toggleLogButton->setText(visible ? "Показать лог" : "Скрыть лог");
    });
    layout->addWidget(toggleLogButton);

    solveButton = new QPushButton("Решить");
    layout->addWidget(solveButton);
    connect(solveButton, &QPushButton::clicked, this, &HanoiWidget::solve);

    resetButton = new QPushButton("Сброс");
    layout->addWidget(resetButton);
    connect(resetButton, &QPushButton::clicked, this, &HanoiWidget::reset);

    return panel;
}

QWidget* HanoiWidget::createLogPanel()
{
    QWidget *panel = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(panel);
    logTextEdit = new QTextEdit;
    logTextEdit->setReadOnly(true);
    logTextEdit->setMaximumHeight(150);
    layout->addWidget(new QLabel("Лог перемещений:"));
    layout->addWidget(logTextEdit);

    clearLogButton = new QPushButton("Очистить лог");
    layout->addWidget(clearLogButton);
    connect(clearLogButton, &QPushButton::clicked, [this]() {
        logTextEdit->clear();
    });

    return panel;
}
