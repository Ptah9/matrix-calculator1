/**
 * @file matrix.cpp
 * @brief Реализация базовых операций над матрицами и решения СЛАУ 2x2.
 */
#include "matrix.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {

/// Порог, ниже которого определитель считается нулевым.
constexpr double kEpsilon = 1e-12;

}  // namespace

Matrix create_matrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Matrix dimensions must be positive integers");
    }

    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;
    mat.data = new double*[rows];

    for (int i = 0; i < rows; ++i) {
        try {
            mat.data[i] = new double[cols];
        } catch (const std::bad_alloc&) {
            for (int j = 0; j < i; ++j) {
                delete[] mat.data[j];
            }
            delete[] mat.data;
            throw;
        }
        for (int j = 0; j < cols; ++j) {
            mat.data[i][j] = 0.0;
        }
    }

    return mat;
}

void free_matrix(Matrix m) {
    if (m.data == nullptr) {
        return;
    }
    for (int i = 0; i < m.rows; ++i) {
        delete[] m.data[i];
    }
    delete[] m.data;
}

Matrix matrix_add(Matrix a, Matrix b) {
    if (a.rows != b.rows || a.cols != b.cols) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }

    Matrix result = create_matrix(a.rows, a.cols);
    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < a.cols; ++j) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }
    return result;
}

Matrix matrix_multiply(Matrix a, Matrix b) {
    if (a.cols != b.rows) {
        throw std::invalid_argument("Matrix dimensions are not compatible for multiplication");
    }

    Matrix result = create_matrix(a.rows, b.cols);
    // Порядок циклов i-k-j: строки правой матрицы читаются последовательно.
    for (int i = 0; i < a.rows; ++i) {
        for (int k = 0; k < a.cols; ++k) {
            const double factor = a.data[i][k];
            if (factor == 0.0) {
                continue;
            }
            for (int j = 0; j < b.cols; ++j) {
                result.data[i][j] += factor * b.data[k][j];
            }
        }
    }
    return result;
}

void print_matrix(Matrix m) {
    if (m.data == nullptr) {
        std::cout << "<empty matrix>" << std::endl;
        return;
    }

    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.cols; ++j) {
            std::cout << std::setw(12) << std::fixed << std::setprecision(4) << m.data[i][j];
        }
        std::cout << std::endl;
    }
}

Matrix matrix_from_array(double* data, int rows, int cols) {
    if (data == nullptr) {
        throw std::invalid_argument("Source array must not be null");
    }
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Matrix dimensions must be positive integers");
    }

    Matrix result = create_matrix(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result.data[i][j] = data[i * cols + j];
        }
    }
    return result;
}

Matrix solve_2x2(Matrix a, Matrix b) {
    if (a.rows != 2 || a.cols != 2) {
        throw std::invalid_argument("Coefficient matrix must be 2x2");
    }
    if (b.rows != 2 || b.cols != 1) {
        throw std::invalid_argument("Right-hand side must be a 2x1 column");
    }

    const double determinant = a.data[0][0] * a.data[1][1] - a.data[0][1] * a.data[1][0];
    if (std::fabs(determinant) < kEpsilon) {
        throw std::domain_error("System is degenerate: determinant is zero");
    }

    // Метод Крамера: неизвестные — отношение определителей матриц с заменённым столбцом.
    const double determinant_x = b.data[0][0] * a.data[1][1] - a.data[0][1] * b.data[1][0];
    const double determinant_y = a.data[0][0] * b.data[1][0] - b.data[0][0] * a.data[1][0];

    Matrix solution = create_matrix(2, 1);
    solution.data[0][0] = determinant_x / determinant;
    solution.data[1][0] = determinant_y / determinant;
    return solution;
}
