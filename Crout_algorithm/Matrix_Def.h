#ifndef MATRIX_DEF_H_
#define MATRIX_DEF_H_

#include <vector>
#include "interval.h" 

// SPRAWDZIC CZY NIE JEST POTRZEBNE " namespace interval_arithmetic "

// INTERVAL MA NIEZBEDNE BIBLIOTEKI ALE NIE WIEM CZY NIE BEDZIE BLEDOW ZE WZGLEDU NA TO ZE VECTOR JEST PRZED INCLUDEM TYCH CRUCIAL BIBLIOTEK

// OPIS BIBLIOTEKI MATRIX_DEF.H:
// CEL: OPTYMALNA IMPLEMENTACJA I PRZECHOWYWANIE MACIERZY SYMETRYCZNEJ I TROJDIAGONALNEJ 
// ( STWORZENIE STRUKTUR (2) KTORE BEDA PRZECHOWYWALY JEDYNIE CZESC PRZEKAZANYCH MACIERZY )

// SPOSOB WYKONANIA ( PRZECHOWYWANIA MACIERZY ):
// DLA MACIERZY SYMETRYCZNEJ - JEDEN WEKTOR 1D + WZOR NA MAPOWANIE INDEKSOW:
// TWORZENIE JEDNEGO WEKTORA PRZECHOWUJACEGO PRZESTRZEN POD GLOWNA PRZEKATNA ( INCL. GLOWNA PRZEKATNA )

// DLA MACIERZY TROJDIAGONALNEJ - TWORZENIE 4 WEKTOROW. 
// 1. PRZECHOWUJE PRZEKATNA GORNA 2. PRZECHOWUJE GLOWNA PRZEKATNA 3. PRZECHOWUJE DOLNA PRZEKATNA 4. PRZECHOWUJE WEKTOR WYNIKOW

// DEFINICJE DLA MACIERZY POWINNY OPEROWAC NA TYPACH: LONG DOUBLE i TYPIE PRZEDZIALOWYM ( ARYTMETYKA PRZEDZIALOWA )


// WYNIKIEM MA BYC EFEKT GDZIE PO WPISANIU W MAIN() TridiagonalMatrix<long double> ZOSTANIE UTWORZONY OBIEKT DLA "long double" i dla TridiagonalMatrix<Interval<mpreal>>
// ZOSTANIE UTWORZONY OBIEKT "PRZEDZIALOWY"
// OCZYWISCIE TO SAMO DLA MACIERZY SYMETRYCZNEJ


// Implementacja macierzy trojdiagonalnej i Symetrycznej( arytmetyka: zmiennopozycyjna + przedzialowa [real + przedzialy] )

template<typename T> 
    struct TriDiagonal_Matrix_Univ{
        long long n; // wielkosc macierzy;
        vector<T> diagonal(n);
        vector<T> upper_diagonal(n-1);
        vector<T> lower_diagonal(n-1);
    }; // Optymalne przechowywanie jedynie 3 diagonali (reszta to zera);

template<typename T>
    struct Symmetric_Matrix_Univ{
        long long n; // wielkosc macierzy;
        if(!n%2)
            unsigned long long vec_size = (0.5*n)*(n+1); // Check czy unsigned niezbedny;
        else
            unsigned long long vec_size = (n)*((n+1)*0.5); // Zapewnienie wzglednej stabilnosci numerycznej;
        vector<T> upper_triangle(vec_size);
    };
    // Sposob umieszczania kom. mac w wektorze: 
    // na k-tym idx umieszczamy element (i, j) przy czym k = i*n - (w zaleznosci czy iMOD2==0) i(i-1)/2 + (j-i);
    // pomijac 'i' pierwszych el. w kazdym z podawanych wierszy (dla oszczednosci pamieci) 
    // odczytywanie:
    // dla gornego trojkata odczytac z idx 'k' ktory oblicza sie po podstawieniu do powyzszego wzoru 'i', 'j'
    // dla dolnego trojkata  zamienic 'i' z 'j'


#endif