#include "MatrixCalculator.h"


Matrix::Matrix(int r, int c, double init) : rows(r), cols(c) {
    if (r <= 0 || c <= 0) throw std::invalid_argument("Non-positive dimensions");
    for (int i = 0; i < rows; ++i) {
        ArraySequence<double> row;
        for (int j = 0; j < cols; ++j)
            row.Append(init);
        data.Append(row);
    }
}

Matrix::Matrix(const ArraySequence<ArraySequence<double>>& arr) {
    if (arr.GetLength() == 0) {
        rows = cols = 0;
        return;
    }
    rows = arr.GetLength();
    cols = arr.Get(0).GetLength();
    for (int i = 0; i < rows; ++i) {
        if (arr.Get(i).GetLength() != cols)
            throw std::invalid_argument("Jagged array");
        data.Append(arr.Get(i));
    }
}

Matrix::Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
    for (int i = 0; i < rows; ++i)
        data.Append(other.data.Get(i));
}

Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        data = ArraySequence<ArraySequence<double>>();
        rows = other.rows;
        cols = other.cols;
        for (int i = 0; i < rows; ++i)
            data.Append(other.data.Get(i));
    }
    return *this;
}


double Matrix::get(int i, int j) const {
    if (i < 0 || i >= rows || j < 0 || j >= cols)
        throw std::out_of_range("Index out of range");
    return data.Get(i).Get(j);
}

void Matrix::set(int i, int j, double val) {
    if (i < 0 || i >= rows || j < 0 || j >= cols)
        throw std::out_of_range("Index out of range");
    ArraySequence<double> row = data.Get(i);
    row.Set(j, val);
    data.Set(i, row);
}


Matrix Matrix::add(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols)
        throw std::invalid_argument("Dimensions mismatch");
    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.set(i, j, get(i, j) + other.get(i, j));
    return result;
}

Matrix Matrix::multiplyScalar(double s) const {
    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.set(i, j, get(i, j) * s);
    return result;
}

Matrix Matrix::multiply(const Matrix& other) const {
    if (cols != other.rows)
        throw std::invalid_argument("Incompatible dimensions for multiplication");
    Matrix result(rows, other.cols, 0.0);
    for (int i = 0; i < rows; ++i)
        for (int k = 0; k < cols; ++k) {
            double aik = get(i, k);
            if (aik != 0.0)
                for (int j = 0; j < other.cols; ++j)
                    result.set(i, j, result.get(i, j) + aik * other.get(k, j));
        }
    return result;
}

Matrix Matrix::transpose() const {
    Matrix result(cols, rows);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.set(j, i, get(i, j));
    return result;
}

double Matrix::norm() const {
    double sum = 0.0;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j) {
            double v = get(i, j);
            sum += v * v;
        }
    return std::sqrt(sum);
}

void Matrix::swapRows(int i, int j) {
    if (i == j) return;
    ArraySequence<double> row_i = data.Get(i);
    ArraySequence<double> row_j = data.Get(j);
    data.Set(i, row_j);
    data.Set(j, row_i);
}

void Matrix::multiplyRow(int i, double factor) {
    if (factor == 0.0) throw std::invalid_argument("Zero factor");
    ArraySequence<double> row = data.Get(i);
    for (int j = 0; j < cols; ++j)
        row.Set(j, row.Get(j) * factor);
    data.Set(i, row);
}

void Matrix::addRowToRow(int src, int dest, double factor) {
    ArraySequence<double> srcRow = data.Get(src);
    ArraySequence<double> destRow = data.Get(dest);
    for (int j = 0; j < cols; ++j)
        destRow.Set(j, destRow.Get(j) + factor * srcRow.Get(j));
    data.Set(dest, destRow);
}


void Matrix::toRowEchelonForm() {
    int lead = 0;
    for (int r = 0; r < rows; ++r) {
        if (lead >= cols) break;
        int i = r;
        while (i < rows && get(i, lead) == 0.0) ++i;
        if (i == rows) { ++lead; --r; continue; }
        if (i != r) swapRows(i, r);
        double div = get(r, lead);
        if (div != 0.0) multiplyRow(r, 1.0 / div);
        for (int j = r + 1; j < rows; ++j) {
            double factor = get(j, lead);
            if (factor != 0.0)
                addRowToRow(r, j, -factor);
        }
        ++lead;
    }
}

void Matrix::toReducedRowEchelonForm() {
    toRowEchelonForm();
    for (int r = rows - 1; r >= 0; --r) {
        int lead = -1;
        for (int j = 0; j < cols; ++j) {
            if (get(r, j) != 0.0) { lead = j; break; }
        }
        if (lead == -1) continue;
        for (int i = r - 1; i >= 0; --i) {
            double factor = get(i, lead);
            if (factor != 0.0)
                addRowToRow(r, i, -factor);
        }
    }
}


double Matrix::determinant() const {
    if (rows != cols)
        throw std::invalid_argument("Определитель требует квадратной матрицы");
    int n = rows;
    Matrix tmp = *this;
    double det = 1.0;
    int sign = 1;
    for (int i = 0; i < n; ++i) {
        int pivot = i;
        while (pivot < n && tmp.get(pivot, i) == 0.0) ++pivot;
        if (pivot == n) return 0.0;
        if (pivot != i) {
            tmp.swapRows(i, pivot);
            sign = -sign;
        }
        double diag = tmp.get(i, i);
        det *= diag;
        for (int j = i + 1; j < n; ++j) {
            double factor = tmp.get(j, i) / diag;
            if (factor != 0.0)
                tmp.addRowToRow(i, j, -factor);
        }
    }
    return sign * det;
}



Matrix Matrix::inverse() const {
    if (rows != cols)
        throw std::invalid_argument("Обратную матрицу можно получить только от квадратной");
    int n = rows;
    Matrix aug(n, 2 * n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j)
            aug.set(i, j, get(i, j));
        aug.set(i, n + i, 1.0);
    }
    for (int i = 0; i < n; ++i) {
        int pivot = i;
        while (pivot < n && aug.get(pivot, i) == 0.0) ++pivot;
        if (pivot == n)
            throw std::runtime_error("Матрица тривиальна (определитель = 0) нельзя обратную найти");
        if (pivot != i)
            aug.swapRows(i, pivot);
        double diag = aug.get(i, i);
        aug.multiplyRow(i, 1.0 / diag);
        for (int j = 0; j < n; ++j) {
            if (j != i) {
                double factor = aug.get(j, i);
                if (factor != 0.0)
                    aug.addRowToRow(i, j, -factor);
            }
        }
    }
    Matrix inv(n, n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            inv.set(i, j, aug.get(i, n + j));
    return inv;
}


int Matrix::rank() const {
    Matrix tmp = *this;
    tmp.toReducedRowEchelonForm();
    int r = 0;
    for (int i = 0; i < tmp.rows; ++i) {
        bool nonzero = false;
        for (int j = 0; j < tmp.cols; ++j)
            if (tmp.get(i, j) != 0.0) { nonzero = true; break; }
        if (nonzero) ++r;
    }
    return r;
}


void Matrix::print() const {
    std::cout << "[\n";
    for (int i = 0; i < rows; ++i) {
        std::cout << "  [";
        for (int j = 0; j < cols; ++j) {
            std::cout << get(i, j);
            if (j < cols - 1) std::cout << ", ";
        }
        std::cout << "]";
        if (i < rows - 1) std::cout << ",";
        std::cout << "\n";
    }
    std::cout << "]\n";
}

Matrix Matrix::inputFromConsole() {
    int r, c;
    std::cout << "Enter number of rows: ";
    std::cin >> r;
    std::cout << "Enter number of columns: ";
    std::cin >> c;
    Matrix m(r, c);
    std::cout << "Enter matrix elements row by row:\n";
    for (int i = 0; i < r; ++i) {
        std::cout << "Row " << i+1 << ": ";
        for (int j = 0; j < c; ++j) {
            double val;
            std::cin >> val;
            m.set(i, j, val);
        }
    }
    return m;
}
