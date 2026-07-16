#include "matrix.hpp"

using namespace std;

Matrix::Matrix(int rows, int columns) {
    if (rows < 1 || columns < 1)
        throw runtime_error("Too small dimensions");

    matrix.reserve(rows);
    for (int i = 0; i < rows; i++) {
        vector<double> row;
        row.reserve(columns);
        for (int j = 0; j < columns; j++) {
            row.push_back(0.0);
        }
        matrix.push_back(row);
    }

    numRows = rows;
    numColumns = columns;
}

Matrix::Matrix(initializer_list<initializer_list<double>> init) {
    if (init.size() < 1)
        throw runtime_error("Too small dimensions");

    auto rowIt = init.begin();
    numColumns = rowIt->size();

    if (numColumns < 1)
        throw runtime_error("Too small dimensions");

    matrix.reserve(init.size());

    while (rowIt != init.end()) {
        if (rowIt->size() != numColumns)
            throw runtime_error("Dimension mismatch");

        vector<double> row;
        row.reserve(rowIt->size());
        auto columnIt = rowIt->begin();

        while (columnIt != rowIt->end()) {
            row.push_back(*columnIt);
            columnIt++;
        }
        matrix.push_back(row);
        rowIt++;
    }

    numRows = init.size();
}

Matrix Matrix::Identity(int size) {
    if (size < 1)
        throw runtime_error("Invalid dimensions");

    Matrix m(size, size);
    for (int i = 0; i < size; i++)
        m[i][i] = 1;

    return m;
}

Matrix Matrix::Transpose() {
    Matrix transposed(numColumns, numRows);
    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j < numColumns; j++) {
            transposed[j][i] = matrix[i][j];
        }
    }
    return transposed;
}

Matrix Matrix::Inverse() {
    if (numRows != numColumns)
        throw runtime_error("Dimension mismatch");

    Matrix id = Matrix::Identity(numRows);
    Matrix m = *this;

    for (int col = 0; col < numRows; col++) {
        int pivotRow = col;
        double maxVal = abs(m[col][col]);
        for (int r = col + 1; r < numRows; r++) {
            if (abs(m[r][col]) > maxVal) {
                maxVal = abs(m[r][col]);
                pivotRow = r;
            }
        }

        if (maxVal < 1e-9)
            throw runtime_error("Impossible to inverse");

        if (pivotRow != col) {
            swap(m[pivotRow], m[col]);
            swap(id[pivotRow], id[col]);
        }

        double pivot = m[col][col];
        for (int k = 0; k < numRows; k++) {
            m[col][k] /= pivot;
            id[col][k] /= pivot;
        }

        for (int r = 0; r < numRows; r++) {
            if (r == col) 
                continue;
            double factor = m[r][col];
            if (factor == 0.0) 
                continue;
            for (int k = 0; k < numRows; k++) {
                m[r][k]  -= factor * m[col][k];
                id[r][k] -= factor * id[col][k];
            }
        }
    }

    return id;
}

double Matrix::Determinant() {
    if (numColumns != numRows)
        throw runtime_error("Not a square matrix");

    return Determinant_Helper(*this);
}

double Matrix::Determinant_Helper(Matrix& matrix) {
    if (matrix.numColumns == 1)
        return matrix[0][0];
    else if (matrix.numColumns == 2)
        return (matrix[0][0] * matrix[1][1]) - (matrix[0][1] * matrix[1][0]);

    bool negative = false;
    double det = 0.0;
    for (int i = 0; i < matrix.numColumns; i++) {
        Matrix m(matrix.numColumns - 1, matrix.numColumns - 1);
        for (int j = 1; j < matrix.numColumns; j++) {
            bool passed = false;
            for (int k = 0; k < matrix.numColumns;  k++) {
                if (k == i) {
                    passed = true;
                    continue;
                }
                    
                if (passed)
                    m[j - 1][k - 1] = matrix[j][k];
                else
                    m[j - 1][k] = matrix[j][k];
            }
        }
        double val = Determinant_Helper(m) * matrix[0][i];
            if (negative)
                val *= -1;
            det += val;
            
            negative = !negative;
    }

    return det;
}

int Matrix::NumberOfRows() {
    return numRows;
}

int Matrix::NumberOfColumns() {
    return numColumns;
}

Matrix Matrix::operator*(const Matrix& other) {
    if (numColumns != other.numRows)
        throw runtime_error("Columns does match other matrices rows");

    Matrix m(this->numRows, other.numColumns);
    for (int i = 0; i < this->numRows; i++) {
        for (int j = 0; j < other.numColumns; j++) {
            for (int k = 0; k < this->numColumns; k++) {
                m[i][j] += this->matrix[i][k] * other.matrix[k][j];
            }
        }
    }

    return m;
}

vector<double>& Matrix::operator[](int row) {
    return matrix[row];
}

Matrix& Matrix::operator=(const Matrix& other) {
    matrix = other.matrix;
    numRows = other.numRows;
    numColumns = other.numColumns;
    return *this;
}

ostream& operator<<(std::ostream& os, const Matrix& m) {
    os << endl;
    for (int i = 0; i < m.numRows; i++) {
        for (int j = 0; j < m.numColumns; j++) {
            os << m.matrix[i][j];
            if (j < m.numColumns - 1) {
                os << " ";
            }
        }
        os << endl;
    }
    return os; 
}