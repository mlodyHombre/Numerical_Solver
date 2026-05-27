#ifndef UI_H
#define UI_H

// Typy arytmetyki do wyboru w menu 1
enum class DataTypeMode {
    LONG_DOUBLE = 1,
    INTERVAL_POINT = 2,
    INTERVAL_RANGE = 3,
    EXIT = 0
};

// Typy macierzy do wyboru w menu 2
enum class MatrixTypeMode {
    TRIDIAGONAL = 1,
    SYMMETRIC = 2
};

// Główna funkcja UI
void RunUI();

#endif