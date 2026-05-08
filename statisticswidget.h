#ifndef STATISTICSWIDGET_H
#define STATISTICSWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QComboBox>
#include <QTimer>
#include <QMovie>
#include <QSoundEffect>

class StatisticsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit StatisticsWidget(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onCompute();

private:
    QLineEdit   *elementsEdit;
    QComboBox   *typeCombo;
    QSpinBox    *nSpin;
    QSpinBox    *lenSpin;
    QSpinBox    *subseqLenSpin;
    QPushButton *computeButton;
    QTextEdit   *resultEdit;

    QLabel *helperLabel;
    QMovie *helperMovie;
    QTimer *helperTimer;
    QSoundEffect *soundEffect;

    void showHelper(QWidget *target, const QString &message);
    void showHelper(const QPoint &globalPos, const QString &message);

    void showError(const QString &message);
};

#endif // STATISTICSWIDGET_H
