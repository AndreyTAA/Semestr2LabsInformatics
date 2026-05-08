#ifndef HANOIWIDGET_H
#define HANOIWIDGET_H

#include <QWidget>
#include <QStack>
#include <QTimer>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSpinBox>

class HanoiWidget : public QWidget
{
    Q_OBJECT
public:
    explicit HanoiWidget(QWidget *parent = nullptr);
    ~HanoiWidget();

    void setRingsCount(int n);

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void solve();
    void nextMove();
    void reset();

private:
    QWidget* createControlPanel();
    QWidget* createLogPanel();
    void generateMoves(int n, int from, int to, int via);
    void performMove(int from, int to);
    void updateLog(const QString& move);
    void resetState();

    int ringsCount;
    QStack<int> rods[3];
    QVector<QString> moves;
    int currentMoveIndex;
    QTimer *animationTimer;
    QTextEdit *logTextEdit;

    QPushButton *toggleLogButton;
    QWidget *logPanel;
    QPushButton *solveButton;
    QPushButton *resetButton;
    QPushButton *clearLogButton;
    QSpinBox *ringsSpinBox;
};

#endif // HANOIWIDGET_H
