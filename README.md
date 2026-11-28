# Matrix Calculator

Библиотека «Калькулятор матриц» на C++17: базовые операции над матрицами и решение
системы двух линейных уравнений методом Крамера (вариант 17).

Лабораторная работа №3 по дисциплине «Алгоритмизация и программирование», МГТУ им. Н. Э. Баумана.

## Состав

| Путь | Что это |
|---|---|
| `include/matrix.h` | публичный интерфейс библиотеки |
| `src/matrix.cpp` | реализация операций |
| `src/main.cpp` | демонстрационная программа |
| `tests/test_matrix.cpp` | модульные тесты Google Test |
| `.github/workflows/ci.yml` | CI: сборка, тесты, valgrind, Doxygen |
| `Doxyfile` | конфигурация документации |
| `Dockerfile` | сборка контейнера |

## Сборка и проверка

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
cd build && ctest --output-on-failure
valgrind --leak-check=full --error-exitcode=1 ./tests/matrix_tests
doxygen Doxyfile
```

## Контейнер

```bash
docker build -t matrix-calculator .
docker run --rm matrix-calculator
```
