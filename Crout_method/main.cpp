#include <iostream>
#include <vector>
#include <iomanip> // Do formatowania wyjścia

// Twoje biblioteki do arytmetyki wysokiej precyzji i przedziałowej
#include "mpreal.h"
#include "interval.h"

// Twoje struktury i algorytmy
#include "Matrix_Def.h"
#include "Solver.h"
#include "UI.h"

using namespace mpfr;
using namespace interval_arithmetic;
using namespace std;

int main() {
    RunUI();
    // ==========================================================
    // 0. KONFIGURACJA ŚRODOWISKA MPFR
    // ==========================================================
    // Ustawienie precyzji obliczeń na 256 bitów
    mpreal::set_default_prec(256);

    cout << "===========================================" << endl;
    cout << "     TESTY SOLVERA NUMERYCZNEGO" << endl;
    cout << "===========================================\n" << endl;

    // ==========================================================
    // TEST 1: Metoda Crouta dla Macierzy Trójdiagonalnej (long double)
    // Rozwiązujemy prosty układ, którego wynikiem powinno być x = [1, 1, 1, 1]
    // ==========================================================
    cout << "--- TEST 1: Macierz Trojdiagonalna (long double) ---" << endl;
    
    long long n1 = 4;
    TriDiagonal_Matrix_Univ<long double> mat_tri(n1);
    vector<long double> b_tri(n1);

    // Główna przekątna (wartości: 2)
    for(int i = 0; i < n1; i++) mat_tri.diagonal[i] = 2.0;
    
    // Poboczne przekątne (wartości: -1)
    for(int i = 0; i < n1 - 1; i++) {
        mat_tri.upper_diagonal[i] = -1.0;
        mat_tri.lower_diagonal[i] = -1.0;
    }

    // Wektor wyrazów wolnych dający wynik samych jedynek
    b_tri[0] = 1.0;
    b_tri[1] = 0.0;
    b_tri[2] = 0.0;
    b_tri[3] = 1.0;

    // Wywołanie solvera
    vector<long double> x_tri = Crout_Tridiagonal(mat_tri, b_tri);

    // Wypisanie wyników
    for(long long i = 0; i < n1; i++) {
        cout << "x[" << i << "] = " << x_tri[i] << endl;
    }
    cout << endl;


    // ==========================================================
    // TEST 2: Rozkład LDL^T dla Pełnej Macierzy Symetrycznej (Interval<mpreal>)
    // Układ równań:
    // 4x_0 + 1x_1 + 1x_2 = 6
    // 1x_0 + 3x_1 + 0x_2 = 4
    // 1x_0 + 0x_1 + 2x_2 = 3
    // Wynik powinien wynosić w przybliżeniu x = [1, 1, 1]
    // ==========================================================
    cout << "--- TEST 2: Macierz Symetryczna LDL^T (Interval<mpreal>) ---" << endl;
    
    long long n2 = 3;
    Symmetric_Matrix_Univ<Interval<mpreal>> mat_sym(n2);
    vector<Interval<mpreal>> b_sym(n2);

    // Mapowanie wartości do spakowanego wektora upper_triangle (rozmiar: n*(n+1)/2 = 6)
    // Indeksy wyliczane z: k = i*n - i*(i-1)/2 + (j-i) dla i <= j
    
    // Wiersz 0: (0,0), (0,1), (0,2)
    mat_sym.upper_triangle[0] = Interval<mpreal>("4.0", "4.0");
    mat_sym.upper_triangle[1] = Interval<mpreal>("1.0", "1.0");
    mat_sym.upper_triangle[2] = Interval<mpreal>("1.0", "1.0");
    
    // Wiersz 1: (1,1), (1,2)
    mat_sym.upper_triangle[3] = Interval<mpreal>("3.0", "3.0");
    mat_sym.upper_triangle[4] = Interval<mpreal>("0.0", "0.0");
    
    // Wiersz 2: (2,2)
    mat_sym.upper_triangle[5] = Interval<mpreal>("2.0", "2.0");

    // Wektor wyrazów wolnych
    b_sym[0] = Interval<mpreal>("6.0", "6.0");
    b_sym[1] = Interval<mpreal>("4.0", "4.0");
    b_sym[2] = Interval<mpreal>("3.0", "3.0");

    // Wywołanie solvera
    vector<Interval<mpreal>> x_sym = Crout_Symmetric_Full_LDL(mat_sym, b_sym);

    for(long long i = 0; i < n2; i++) {
    cout << "x[" << i << "] = [" 
         << x_sym[i].a << " ; " 
         << x_sym[i].b << "]" << endl;
}
    cout << endl;

    cout << "Testy zakonczone." << endl;
    return 0;
}