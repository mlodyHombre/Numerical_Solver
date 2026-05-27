#ifndef SOLVER_H_
#define SOLVER_H_

#include <vector>
#include <stdexcept>
#include <cmath>
#include "Matrix_Def.h"

// =================================================================
// 1. MACIERZ TRÓJDIAGONALNA - SOLVER CROUTA
// =================================================================
template<typename T>
std::vector<T> Crout_Tridiagonal(TriDiagonal_Matrix_Univ<T>& Matrix, const std::vector<T>& d) {
    long long n = Matrix.n;
    
    std::vector<T> upper(n - 1);
    std::vector<T> main_diag(n);
    std::vector<T> y(n);
    std::vector<T> x(n);

    // KROK 1: Warunki brzegowe
    main_diag[0] = Matrix.diagonal[0];
    upper[0] = Matrix.upper_diagonal[0] / main_diag[0];
    y[0] = d[0] / main_diag[0];

    // KROK 2: Dekompozycja i Podstawianie w przód
    for (long long i = 1; i < n; i++) {
        // Nowa przekątna z uwzględnieniem przesunięcia indeksu dla dolnej przekątnej
        main_diag[i] = Matrix.diagonal[i] - upper[i - 1] * Matrix.lower_diagonal[i - 1];
        
        // Wyliczanie wektora pomocniczego y
        y[i] = (d[i] - Matrix.lower_diagonal[i - 1] * y[i - 1]) / main_diag[i];

        // Wyliczanie wektora upper (oprócz ostatniego elementu)
        if (i < n - 1) {
            upper[i] = Matrix.upper_diagonal[i] / main_diag[i];
        }
    }

    // KROK 3: Podstawianie wsteczne
    x[n - 1] = y[n - 1];
    for (long long i = n - 2; i >= 0; i--) {
        x[i] = y[i] - x[i + 1] * upper[i];
    }
    
    return x;
}

// =================================================================
// 2. PEŁNA MACIERZ SYMETRYCZNA (SPAKOWANA) - SOLVER LDL^T
// =================================================================
template<typename T>
std::vector<T> Crout_Symmetric_Full_LDL(const Symmetric_Matrix_Univ<T>& Matrix, const std::vector<T>& b) {
    long long n = Matrix.n;

    auto get_A_idx = [n](long long i, long long j) {
        if (i > j) std::swap(i, j); 
        return i * n - (i * (i - 1)) / 2 + (j - i);
    };

    auto get_L_idx = [](long long i, long long j) {
        return (i * (i - 1)) / 2 + j;
    };

    std::vector<T> D(n);                               
    std::vector<T> L_packed((n * (n - 1)) / 2);
    std::vector<T> y(n);                               
    std::vector<T> x(n);                               

    // ETAP 1
    for (long long j = 0; j < n; j++) {
        T sum_D = T(); // POPRAWKA: Rzutowanie na typ T
        for (long long k = 0; k < j; k++) {
            T L_jk = L_packed[get_L_idx(j, k)];
            sum_D = sum_D + (L_jk * L_jk * D[k]); // POPRAWKA: Rozwinięcie +=
        }
        
        D[j] = Matrix.upper_triangle[get_A_idx(j, j)] - sum_D;

        // Kontrola osobliwości
        // UWAGA: Jeśli dla Interval wyrzuci błąd przy std::abs, zakomentuj ten warunek na czas testów
        /*
        if (std::abs(D[j]) < 1e-50) { 
            throw std::runtime_error("Macierz jest bliska osobliwosci!");
        }
        */

        for (long long i = j + 1; i < n; i++) {
            T sum_L = T();
            for (long long k = 0; k < j; k++) {
                T L_ik = L_packed[get_L_idx(i, k)];
                T L_jk = L_packed[get_L_idx(j, k)];
                sum_L = sum_L + (L_ik * L_jk * D[k]); // POPRAWKA
            }
            L_packed[get_L_idx(i, j)] = (Matrix.upper_triangle[get_A_idx(i, j)] - sum_L) / D[j];
        }
    }

    // ETAP 2
    y[0] = b[0];
    for (long long i = 1; i < n; i++) {
        T sum_y = T();
        for (long long j = 0; j < i; j++) {
            sum_y = sum_y + (L_packed[get_L_idx(i, j)] * y[j]); // POPRAWKA
        }
        y[i] = b[i] - sum_y;
    }

    // ETAP 3
    x[n - 1] = y[n - 1] / D[n - 1];
    for (long long i = n - 2; i >= 0; i--) {
        T sum_x = T();
        for (long long j = i + 1; j < n; j++) {
            sum_x = sum_x + (L_packed[get_L_idx(j, i)] * x[j]); // POPRAWKA
        }
        x[i] = (y[i] / D[i]) - sum_x;
    }

    return x;
}

#endif