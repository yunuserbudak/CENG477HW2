#ifndef MATRIX_H
#define MATRIX_H
#include <vector>
#include <stdexcept>
#include <iostream>

class Matrix{
    public:
    int row;
    int column;

    std::vector<std::vector<double>> matrix;


    public:
        Matrix(int i, int j);
        Matrix(const Matrix& other);





};

Matrix matrixMultiply(Matrix A, Matrix B);


#endif