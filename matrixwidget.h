#ifndef MATRIXWIDGET_H
#define MATRIXWIDGET_H

#include <QWidget>
#include <QSoundEffect>
#include <QTableWidget>
#include <QPushButton>
#include <QSpinBox>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QGridLayout>
#include "MatrixCalculator.h"

class MatrixWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MatrixWidget(QWidget *parent = nullptr);
    ~MatrixWidget();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onSetSizeA();
    void onSetSizeB();
    void onAdd();
    void onSubtract();
    void onMultiplyScalar();
    void onMultiply();
    void onTranspose();
    void onDeterminant();
    void onInverse();
    void onRef();
    void onRref();
    void onRank();
    void onNorm();

private:
    QTableWidget *tableA;
    QTableWidget *tableB;
    QTableWidget *tableResult;

    QSpinBox *rowsASpin, *colsASpin;
    QSpinBox *rowsBSpin, *colsBSpin;
    QPushButton *setSizeAButton, *setSizeBButton;

    QLineEdit *scalarEdit;

    QLabel *helperLabel;
    QMovie *helperMovie;
    QTimer *helperTimer;
    QSoundEffect *soundEffect;

    void resizeTable(QTableWidget *table, int rows, int cols);
    bool getMatrixFromTable(QTableWidget *table, Matrix &outMatrix);
    void displayMatrix(const Matrix& m, QTableWidget *table);
    void showResultInTable(const Matrix& m);
    void showResultInText(const QString& text);
    void showHelper(QWidget *target, const QString& message);
    void showHelper(const QPoint& globalPos, const QString& message);
};

#endif // MATRIXWIDGET_H
