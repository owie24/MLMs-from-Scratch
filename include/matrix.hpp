#ifndef _MATRIX_
#define _MATRIX_

#include <initializer_list>
#include <vector>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <iostream>

class Matrix {
    public:
        Matrix(int rows, int columns);

        Matrix(std::initializer_list<std::initializer_list<double>> init);

        static Matrix Identity(int size);

        Matrix Transpose();

        Matrix Inverse();

        double Determinant();

        int NumberOfRows();
        int NumberOfColumns();

        Matrix operator+(const Matrix& other);

        Matrix operator*(const Matrix& other);
        Matrix operator*(int scaler);
        Matrix operator*(float scaler);
        Matrix operator*(long scaler);
        Matrix operator*(double scaler);

        std::vector<double>& operator[](int row);

        Matrix& operator=(const Matrix& other);

        friend std::ostream& operator<<(std::ostream& os, const Matrix& m);

    private:
        std::vector<std::vector<double>> matrix;
        int numRows;
        int numColumns;

        static double Determinant_Helper(Matrix& matrix);

};

#endif