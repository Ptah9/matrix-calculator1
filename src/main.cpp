/**
 * @file main.cpp
 * @brief Демонстрационная программа «Калькулятор матриц».
 */
#include <iostream>

#include "matrix.h"

int main() {
    double left[4] = {1.0, 2.0, 3.0, 4.0};
    double right[4] = {5.0, 6.0, 7.0, 8.0};
    double coefficients[4] = {2.0, 3.0, 5.0, 1.0};
    double free_terms[2] = {8.0, 7.0};

    Matrix a = matrix_from_array(left, 2, 2);
    Matrix b = matrix_from_array(right, 2, 2);

    std::cout << "Matrix A:" << std::endl;
    print_matrix(a);
    std::cout << "Matrix B:" << std::endl;
    print_matrix(b);

    Matrix sum = matrix_add(a, b);
    std::cout << "A + B:" << std::endl;
    print_matrix(sum);

    Matrix product = matrix_multiply(a, b);
    std::cout << "A * B:" << std::endl;
    print_matrix(product);

    Matrix coefficients_matrix = matrix_from_array(coefficients, 2, 2);
    Matrix free_terms_column = matrix_from_array(free_terms, 2, 1);
    std::cout << "System 2x + 3y = 8, 5x + y = 7:" << std::endl;
    Matrix solution = solve_2x2(coefficients_matrix, free_terms_column);
    std::cout << "x, y:" << std::endl;
    print_matrix(solution);

    free_matrix(a);
    free_matrix(b);
    free_matrix(sum);
    free_matrix(product);
    free_matrix(coefficients_matrix);
    free_matrix(free_terms_column);
    free_matrix(solution);
    return 0;
}
