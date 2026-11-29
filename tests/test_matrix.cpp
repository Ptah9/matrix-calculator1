/**
 * @file test_matrix.cpp
 * @brief Модульные тесты библиотеки «Калькулятор матриц» (Google Test).
 */
#include <gtest/gtest.h>

#include <stdexcept>

#include "matrix.h"

TEST(MatrixTest, CreateMatrixNormalCase) {
    Matrix matrix = create_matrix(3, 4);

    EXPECT_EQ(matrix.rows, 3);
    EXPECT_EQ(matrix.cols, 4);
    EXPECT_NE(matrix.data, nullptr);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j) {
            EXPECT_DOUBLE_EQ(matrix.data[i][j], 0.0);
        }
    }

    free_matrix(matrix);
}

TEST(MatrixTest, CreateMatrixRejectsInvalidDimensions) {
    EXPECT_THROW(create_matrix(0, 3), std::invalid_argument);
    EXPECT_THROW(create_matrix(3, -1), std::invalid_argument);
}

TEST(MatrixTest, AdditionNormalCase) {
    double left[4] = {1.0, 2.0, 3.0, 4.0};
    double right[4] = {10.0, 20.0, 30.0, 40.0};

    Matrix a = matrix_from_array(left, 2, 2);
    Matrix b = matrix_from_array(right, 2, 2);
    Matrix sum = matrix_add(a, b);

    EXPECT_DOUBLE_EQ(sum.data[0][0], 11.0);
    EXPECT_DOUBLE_EQ(sum.data[0][1], 22.0);
    EXPECT_DOUBLE_EQ(sum.data[1][0], 33.0);
    EXPECT_DOUBLE_EQ(sum.data[1][1], 44.0);

    free_matrix(a);
    free_matrix(b);
    free_matrix(sum);
}

TEST(MatrixTest, AdditionRejectsSizeMismatch) {
    Matrix a = create_matrix(2, 2);
    Matrix b = create_matrix(2, 3);

    EXPECT_THROW(matrix_add(a, b), std::invalid_argument);

    free_matrix(a);
    free_matrix(b);
}

TEST(MatrixTest, MultiplicationNormalCase) {
    double left[6] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
    double right[6] = {7.0, 8.0, 9.0, 10.0, 11.0, 12.0};

    Matrix a = matrix_from_array(left, 2, 3);
    Matrix b = matrix_from_array(right, 3, 2);
    Matrix product = matrix_multiply(a, b);

    EXPECT_EQ(product.rows, 2);
    EXPECT_EQ(product.cols, 2);
    EXPECT_DOUBLE_EQ(product.data[0][0], 58.0);
    EXPECT_DOUBLE_EQ(product.data[0][1], 64.0);
    EXPECT_DOUBLE_EQ(product.data[1][0], 139.0);
    EXPECT_DOUBLE_EQ(product.data[1][1], 154.0);

    free_matrix(a);
    free_matrix(b);
    free_matrix(product);
}

TEST(MatrixTest, MultiplicationRejectsIncompatibleShapes) {
    Matrix a = create_matrix(2, 3);
    Matrix b = create_matrix(2, 3);

    EXPECT_THROW(matrix_multiply(a, b), std::invalid_argument);

    free_matrix(a);
    free_matrix(b);
}

TEST(MatrixTest, FromArrayCopiesValues) {
    double source[4] = {1.0, 2.0, 3.0, 4.0};
    Matrix matrix = matrix_from_array(source, 2, 2);

    source[0] = 100.0;

    EXPECT_DOUBLE_EQ(matrix.data[0][0], 1.0);
    EXPECT_DOUBLE_EQ(matrix.data[1][1], 4.0);

    free_matrix(matrix);
}

TEST(MatrixTest, FromArrayRejectsNullPointer) {
    EXPECT_THROW(matrix_from_array(nullptr, 2, 2), std::invalid_argument);
}

TEST(MatrixTest, Solve2x2NormalCase) {
    // 2x + 3y = 8, 5x + y = 7  ->  x = 1, y = 2
    double coefficients[4] = {2.0, 3.0, 5.0, 1.0};
    double free_terms[2] = {8.0, 7.0};

    Matrix a = matrix_from_array(coefficients, 2, 2);
    Matrix b = matrix_from_array(free_terms, 2, 1);
    Matrix x = solve_2x2(a, b);

    EXPECT_EQ(x.rows, 2);
    EXPECT_EQ(x.cols, 1);
    EXPECT_DOUBLE_EQ(x.data[0][0], 1.0);
    EXPECT_DOUBLE_EQ(x.data[1][0], 2.0);

    free_matrix(a);
    free_matrix(b);
    free_matrix(x);
}

TEST(MatrixTest, Solve2x2RejectsDegenerateSystem) {
    // Строки пропорциональны, определитель равен нулю.
    double coefficients[4] = {1.0, 2.0, 2.0, 4.0};
    double free_terms[2] = {3.0, 6.0};

    Matrix a = matrix_from_array(coefficients, 2, 2);
    Matrix b = matrix_from_array(free_terms, 2, 1);

    EXPECT_THROW(solve_2x2(a, b), std::domain_error);

    free_matrix(a);
    free_matrix(b);
}

TEST(MatrixTest, Solve2x2RejectsWrongShape) {
    Matrix a = create_matrix(3, 3);
    Matrix b = create_matrix(3, 1);

    EXPECT_THROW(solve_2x2(a, b), std::invalid_argument);

    free_matrix(a);
    free_matrix(b);
}
