#ifndef MATRIXCALCULATOR_H
#define MATRIXCALCULATOR_H

#include <cmath>
#include <iostream>
#include <stdexcept>
#include "ArraySequence.h"

class Matrix {
private:
    ArraySequence<ArraySequence<double>> data;
    int rows;
    int cols;

public:
    Matrix() : rows(0), cols(0) {}
    Matrix(int r, int c, double init = 0.0);
    Matrix(const ArraySequence<ArraySequence<double>>& arr);
    Matrix(const Matrix& other);
    Matrix& operator=(const Matrix& other);

    int getRows() const { return rows; }
    int getCols() const { return cols; }
    double get(int i, int j) const;
    void set(int i, int j, double val);

    Matrix add(const Matrix& other) const;
    Matrix multiplyScalar(double s) const;
    Matrix multiply(const Matrix& other) const;
    Matrix transpose() const;
    double norm() const;

    void swapRows(int i, int j);
    void multiplyRow(int i, double factor);
    void addRowToRow(int src, int dest, double factor);

    void toRowEchelonForm();
    void toReducedRowEchelonForm();

    double determinant() const;
    Matrix inverse() const;
    int rank() const;

    void print() const;
    static Matrix inputFromConsole();
};

#endif // MATRIXCALCULATOR_H
