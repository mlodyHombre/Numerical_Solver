#ifndef SOLVER_H_
#define SOLVER_H_

#include "Matrix_Def.h"

// MACIERZ TROJDIAGONALNA:
template<typename T>
std::vector<T> Crout_Tridiagonal(TriDiagonal_Matrix_Univ<T>& Matrix, const std::vector<T> d){
    
    std::vector<T> upper(Matrix.n-1);
    std::vector<T> main_diag(Matrix.n);
    std::vector<T> y(Matrix.n); // wektor pomocniczy 'y' do rownania Ly=d. L(nxn) y(1xn) a zatem mozna mnozyc.

    upper[0] = Matrix.upper_diagonal[0]/Matrix.diagonal[0];
    main_diag[0] = Matrix.diagonal[0];
    y[0] = d[0]/Matrix.diagonal[0];  
    for(long long i = 1; i < Matrix.n; i++){
        main_diag[i] = Matrix.diagonal[i] - upper[i-1]*Matrix.lower_diagonal[i-1];
        y[i] = ( d[i] - Matrix.lower_diagonal[i-1]*y[i-1] )/main_diag[i];

        if(i < Matrix.n-1){
            upper[i] = Matrix.upper_diagonal[i]/main_diag[i];
        }
    }

    std::vector<T> x(Matrix.n);
    
    x[Matrix.n-1] = y[Matrix.n-1];
    for(long long i = Matrix.n-2; i >= 0; i--)
        x[i] = y[i] - x[i+1]*upper[i];

    return x;
}

#endif