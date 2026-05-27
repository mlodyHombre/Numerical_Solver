#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <cstdlib>
#include <iomanip> // DODANA BIBLIOTEKA DO FORMATOWANIA DOKŁADNOŚCI

#include "UI.h"
#include "Matrix_Def.h"
#include "Solver.h"
#include "mpreal.h"
#include "interval.h"

using namespace std;
using namespace mpfr;
using namespace interval_arithmetic;

// =====================================================================
// NARZĘDZIA SYSTEMOWE (WINDOWS API)
// =====================================================================

void gotoxy(short x, short y) {
    COORD pos = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void SetupConsole() {
    FreeConsole();
    AllocConsole();
    FILE* fp;
    freopen_s(&fp, "CONOUT$", "w", stdout);
    freopen_s(&fp, "CONIN$", "r", stdin);
    freopen_s(&fp, "CONERR$", "w", stderr);
    
    SetConsoleTitleA("Numerical Solver - Interfejs Interaktywny");

    HANDLE hIn = CreateFileA("CONIN$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
    DWORD modeIn;
    GetConsoleMode(hIn, &modeIn);
    modeIn &= ~ENABLE_QUICK_EDIT_MODE; 
    modeIn |= ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS | ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT | ENABLE_PROCESSED_INPUT;
    SetConsoleMode(hIn, modeIn);
}

// =====================================================================
// RYSOWANIE MENU I NASŁUCHIWANIE (LEWA STRONA)
// =====================================================================

void DrawSeparator() {
    for(int i = 0; i < 30; i++) {
        gotoxy(56, i); cout << "|";
    }
}

void DrawMenu(int selectedOption = 0) {
    gotoxy(0, 0); cout << "========================================================";
    gotoxy(0, 1); cout << "                  NUMERICAL SOLVER                      ";
    gotoxy(0, 2); cout << "========================================================";

    gotoxy(0, 4); cout << (selectedOption == 1 ? " (*) " : " ( ) ") << "Arytmetyka zmiennopozycyjna (long double)";
    gotoxy(0, 6); cout << (selectedOption == 2 ? " (*) " : " ( ) ") << "Arytmetyka przedzialowa (rzeczywiste)";
    gotoxy(0, 8); cout << (selectedOption == 3 ? " (*) " : " ( ) ") << "Arytmetyka przedzialowa (przedzialy)";
    
    gotoxy(0, 10); cout << "--------------------------------------------------------";
    gotoxy(0, 11); cout << "[Kliknij myszka w wybrane kolko powyzszej arytmetyki]";
}

DataTypeMode GetMouseSelection() {
    HANDLE hIn = CreateFileA("CONIN$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
    INPUT_RECORD InRec;
    DWORD NumRead;

    while (true) {
        ReadConsoleInput(hIn, &InRec, 1, &NumRead);
        if (InRec.EventType == MOUSE_EVENT && (InRec.Event.MouseEvent.dwEventFlags == 0 || InRec.Event.MouseEvent.dwEventFlags == DOUBLE_CLICK)) {
            if (InRec.Event.MouseEvent.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED) {
                short clickY = InRec.Event.MouseEvent.dwMousePosition.Y;
                if (clickY >= 3 && clickY <= 5) return DataTypeMode::LONG_DOUBLE;
                if (clickY >= 6 && clickY <= 7) return DataTypeMode::INTERVAL_POINT;
                if (clickY >= 8 && clickY <= 9) return DataTypeMode::INTERVAL_RANGE;
            }
        }
    }
}

void DrawMatrixMenu(int selectedOption = 0) {
    gotoxy(0, 13); cout << "========================================================";
    gotoxy(0, 14); cout << "                WYBIERZ TYP MACIERZY                    ";
    gotoxy(0, 15); cout << "========================================================";

    gotoxy(0, 17); cout << (selectedOption == 1 ? " (*) " : " ( ) ") << "Macierz Trojdiagonalna";
    gotoxy(0, 19); cout << (selectedOption == 2 ? " (*) " : " ( ) ") << "Macierz Symetryczna (spakowana)";
    
    gotoxy(0, 21); cout << "--------------------------------------------------------";
    gotoxy(0, 22); cout << "[Kliknij w wybrane kolko powyzej]";
}

MatrixTypeMode GetMatrixMouseSelection() {
    HANDLE hIn = CreateFileA("CONIN$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
    INPUT_RECORD InRec;
    DWORD NumRead;

    while (true) {
        ReadConsoleInput(hIn, &InRec, 1, &NumRead);
        if (InRec.EventType == MOUSE_EVENT && (InRec.Event.MouseEvent.dwEventFlags == 0 || InRec.Event.MouseEvent.dwEventFlags == DOUBLE_CLICK)) {
            if (InRec.Event.MouseEvent.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED) {
                short clickY = InRec.Event.MouseEvent.dwMousePosition.Y;
                if (clickY >= 16 && clickY <= 18) return MatrixTypeMode::TRIDIAGONAL;
                if (clickY >= 19 && clickY <= 20) return MatrixTypeMode::SYMMETRIC;
            }
        }
    }
}

// =====================================================================
// PRAWA STRONA KONSOLI: OBSŁUGA DANYCH (NOWY LAYOUT)
// =====================================================================

void ClearRightPanel() {
    for(int i = 0; i < 30; i++) {
        gotoxy(58, i); cout << "                                                              ";
    }
}

void ClearInputZone() {
    for(int i = 23; i <= 28; i++) {
        gotoxy(58, i); cout << "                                                              ";
    }
}

void ProcessLongDouble(MatrixTypeMode mType) {
    ClearRightPanel();
    gotoxy(60, 2); cout << ">>> WPROWADZONE DANE (LONG DOUBLE) <<<";
    
    long long n;
    gotoxy(60, 24); cout << "> Podaj wielkosc n: "; cin >> n;
    ClearInputZone(); 
    gotoxy(60, 4); cout << "Wielkosc n = " << n;

    if (mType == MatrixTypeMode::TRIDIAGONAL) {
        TriDiagonal_Matrix_Univ<long double> mat(n);
        vector<long double> d(n);

        gotoxy(60, 24); cout << "> Glowna przekatna (" << n << " el): ";
        for(long long i = 0; i < n; i++) cin >> mat.diagonal[i];
        ClearInputZone();
        gotoxy(60, 5); cout << "Glowna przekatna: ";
        for(long long i = 0; i < n; i++) cout << mat.diagonal[i] << " ";

        gotoxy(60, 24); cout << "> Gorna przekatna (" << n - 1 << " el): ";
        for(long long i = 0; i < n - 1; i++) cin >> mat.upper_diagonal[i];
        ClearInputZone();
        gotoxy(60, 6); cout << "Gorna przekatna: ";
        for(long long i = 0; i < n - 1; i++) cout << mat.upper_diagonal[i] << " ";

        gotoxy(60, 24); cout << "> Dolna przekatna (" << n - 1 << " el): ";
        for(long long i = 0; i < n - 1; i++) cin >> mat.lower_diagonal[i];
        ClearInputZone();
        gotoxy(60, 7); cout << "Dolna przekatna: ";
        for(long long i = 0; i < n - 1; i++) cout << mat.lower_diagonal[i] << " ";

        gotoxy(60, 24); cout << "> Wektor d (" << n << " el): ";
        for(long long i = 0; i < n; i++) cin >> d[i];
        ClearInputZone();
        gotoxy(60, 8); cout << "Wektor d: ";
        for(long long i = 0; i < n; i++) cout << d[i] << " ";

        gotoxy(60, 10); cout << "Trwa obliczanie (Crout)... ";
        vector<long double> result = Crout_Tridiagonal(mat, d);
        
        gotoxy(60, 12); cout << "--- WYNIKI ---";
        cout << scientific << uppercase << setprecision(16);
        for(long long i = 0; i < n; i++) {
            gotoxy(60, 13 + i); cout << "d[" << i + 1 << "] = " << result[i] << ",";
        }
        cout << defaultfloat << nouppercase << setprecision(6);
    } else {
        Symmetric_Matrix_Univ<long double> mat(n);
        vector<long double> d(n);

        for(long long i = 0; i < n; i++) {
            vector<long double> temp_row(n);
            gotoxy(60, 24); cout << "> Wiersz " << i << " (" << n << " el): ";
            for(long long j = 0; j < n; j++) {
                cin >> temp_row[j];
                if (j >= i) { 
                    long long idx = i * n - (i * (i - 1)) / 2 + (j - i);
                    mat.upper_triangle[idx] = temp_row[j];
                }
            }
            ClearInputZone();
            gotoxy(60, 5 + i); cout << "Wiersz " << i << ": ";
            for(long long j = 0; j < n; j++) cout << temp_row[j] << " ";
        }

        long long d_row = 5 + n + 1;
        gotoxy(60, 24); cout << "> Wektor d (" << n << " el): ";
        for(long long i = 0; i < n; i++) cin >> d[i];
        ClearInputZone();
        gotoxy(60, d_row); cout << "Wektor d: ";
        for(long long i = 0; i < n; i++) cout << d[i] << " ";

        gotoxy(60, d_row + 2); cout << "Trwa obliczanie (LDL^T)... ";
        vector<long double> result = Crout_Symmetric_Full_LDL(mat, d);
        
        gotoxy(60, d_row + 4); cout << "--- WYNIKI ---";
        cout << scientific << uppercase << setprecision(16);
        for(long long i = 0; i < n; i++) {
            gotoxy(60, d_row + 5 + i); cout << "d[" << i + 1 << "] = " << result[i] << ",";
        }
        cout << defaultfloat << nouppercase << setprecision(6);
    }
}

void ProcessIntervalPoint(MatrixTypeMode mType) {
    ClearRightPanel();
    gotoxy(60, 2); cout << ">>> WPROWADZONE DANE (PRZEDZIAL - PUNKTY) <<<";
    
    long long n;
    gotoxy(60, 24); cout << "> Wielkosc n = "; cin >> n;
    ClearInputZone();
    gotoxy(60, 4); cout << "Wielkosc n = " << n;
    
    string input;

    if (mType == MatrixTypeMode::TRIDIAGONAL) {
        TriDiagonal_Matrix_Univ<Interval<mpreal>> mat(n);
        vector<Interval<mpreal>> d(n);

        gotoxy(60, 24); cout << "> Glowna przekatna (" << n << " el): ";
        gotoxy(60, 5); cout << "Glowna przekatna: ";
        for(long long i = 0; i < n; i++) {
            cin >> input; mat.diagonal[i] = Interval<mpreal>(input, input);
            gotoxy(78 + (i*5), 5); cout << input << " ";
        }
        ClearInputZone();

        gotoxy(60, 24); cout << "> Gorna przekatna (" << n - 1 << " el): ";
        gotoxy(60, 6); cout << "Gorna przekatna: ";
        for(long long i = 0; i < n - 1; i++) {
            cin >> input; mat.upper_diagonal[i] = Interval<mpreal>(input, input);
            gotoxy(77 + (i*5), 6); cout << input << " ";
        }
        ClearInputZone();

        gotoxy(60, 24); cout << "> Dolna przekatna (" << n - 1 << " el): ";
        gotoxy(60, 7); cout << "Dolna przekatna: ";
        for(long long i = 0; i < n - 1; i++) {
            cin >> input; mat.lower_diagonal[i] = Interval<mpreal>(input, input);
            gotoxy(77 + (i*5), 7); cout << input << " ";
        }
        ClearInputZone();

        gotoxy(60, 24); cout << "> Wektor d (" << n << " el): ";
        gotoxy(60, 8); cout << "Wektor d: ";
        for(long long i = 0; i < n; i++) {
            cin >> input; d[i] = Interval<mpreal>(input, input);
            gotoxy(78 + (i*5), 8); cout << input << " ";
        }
        ClearInputZone();

        gotoxy(60, 10); cout << "Trwa obliczanie (Crout)... ";
        vector<Interval<mpreal>> result = Crout_Tridiagonal(mat, d);
        
        gotoxy(60, 12); cout << "--- WYNIKI ---";
        cout << scientific << uppercase << setprecision(16);
        for(long long i = 0; i < n; i++) {
            gotoxy(60, 13 + i); cout << "d[" << i + 1 << "] = [" << result[i].a << " ; " << result[i].b << "],";
        }
        cout << defaultfloat << nouppercase << setprecision(6);
    } else {
        Symmetric_Matrix_Univ<Interval<mpreal>> mat(n);
        vector<Interval<mpreal>> d(n);

        for(long long i = 0; i < n; i++) {
            gotoxy(60, 24); cout << "> Wiersz " << i << " (" << n << " el): ";
            gotoxy(60, 5 + i); cout << "Wiersz " << i << ": ";
            for(long long j = 0; j < n; j++) {
                cin >> input;
                gotoxy(71 + (j*5), 5 + i); cout << input << " ";
                if (j >= i) { 
                    long long idx = i * n - (i * (i - 1)) / 2 + (j - i);
                    mat.upper_triangle[idx] = Interval<mpreal>(input, input);
                }
            }
            ClearInputZone();
        }

        long long d_row = 5 + n + 1;
        gotoxy(60, 24); cout << "> Wektor d (" << n << " el): ";
        gotoxy(60, d_row); cout << "Wektor d: ";
        for(long long i = 0; i < n; i++) {
            cin >> input; d[i] = Interval<mpreal>(input, input);
            gotoxy(78 + (i*5), d_row); cout << input << " ";
        }
        ClearInputZone();

        gotoxy(60, d_row + 2); cout << "Trwa obliczanie (LDL^T)... ";
        vector<Interval<mpreal>> result = Crout_Symmetric_Full_LDL(mat, d);
        
        gotoxy(60, d_row + 4); cout << "--- WYNIKI ---";
        cout << scientific << uppercase << setprecision(16);
        for(long long i = 0; i < n; i++) {
            gotoxy(60, d_row + 5 + i); cout << "d[" << i + 1 << "] = [" << result[i].a << " ; " << result[i].b << "],";
        }
        cout << defaultfloat << nouppercase << setprecision(6);
    }
}

void ProcessIntervalRange(MatrixTypeMode mType) {
    ClearRightPanel();
    gotoxy(60, 2); cout << ">>> WPROWADZONE DANE (PELNE PRZEDZIALY) <<<";
    
    long long n;
    gotoxy(60, 24); cout << "> Wielkosc n = "; cin >> n;
    ClearInputZone();
    gotoxy(60, 4); cout << "Wielkosc n = " << n;
    
    string low, up;

    if (mType == MatrixTypeMode::TRIDIAGONAL) {
        TriDiagonal_Matrix_Univ<Interval<mpreal>> mat(n);
        vector<Interval<mpreal>> d(n);

        gotoxy(60, 24); cout << "> Glowna przekatna (" << n << " par): ";
        gotoxy(60, 5); cout << "Glowna: ";
        for(long long i = 0; i < n; i++) {
            cin >> low >> up; mat.diagonal[i] = Interval<mpreal>(low, up);
            cout << "[" << low << "," << up << "] ";
        }
        ClearInputZone();

        gotoxy(60, 24); cout << "> Gorna przekatna (" << n - 1 << " par): ";
        gotoxy(60, 6); cout << "Gorna: ";
        for(long long i = 0; i < n - 1; i++) {
            cin >> low >> up; mat.upper_diagonal[i] = Interval<mpreal>(low, up);
            cout << "[" << low << "," << up << "] ";
        }
        ClearInputZone();

        gotoxy(60, 24); cout << "> Dolna przekatna (" << n - 1 << " par): ";
        gotoxy(60, 7); cout << "Dolna: ";
        for(long long i = 0; i < n - 1; i++) {
            cin >> low >> up; mat.lower_diagonal[i] = Interval<mpreal>(low, up);
            cout << "[" << low << "," << up << "] ";
        }
        ClearInputZone();

        gotoxy(60, 24); cout << "> Wektor d (" << n << " par): ";
        gotoxy(60, 8); cout << "Wektor d: ";
        for(long long i = 0; i < n; i++) {
            cin >> low >> up; d[i] = Interval<mpreal>(low, up);
            cout << "[" << low << "," << up << "] ";
        }
        ClearInputZone();

        gotoxy(60, 10); cout << "Trwa obliczanie (Crout)... ";
        vector<Interval<mpreal>> result = Crout_Tridiagonal(mat, d);
        
        gotoxy(60, 12); cout << "--- WYNIKI ---";
        cout << scientific << uppercase << setprecision(16); // WŁĄCZENIE PRECYZJI MPREAL
        for(long long i = 0; i < n; i++) {
            gotoxy(60, 13 + i); cout << "d[" << i + 1 << "] = [" << result[i].a << " ; " << result[i].b << "],";
        }
        cout << defaultfloat << nouppercase << setprecision(6);
    } else {
        Symmetric_Matrix_Univ<Interval<mpreal>> mat(n);
        vector<Interval<mpreal>> d(n);

        for(long long i = 0; i < n; i++) {
            gotoxy(60, 24); cout << "> Wiersz " << i << " (" << n << " par): ";
            gotoxy(60, 5 + i); cout << "Wiersz " << i << ": ";
            for(long long j = 0; j < n; j++) {
                cin >> low >> up;
                cout << "[" << low << "," << up << "] ";
                if (j >= i) { 
                    long long idx = i * n - (i * (i - 1)) / 2 + (j - i);
                    mat.upper_triangle[idx] = Interval<mpreal>(low, up);
                }
            }
            ClearInputZone();
        }

        long long d_row = 5 + n + 1;
        gotoxy(60, 24); cout << "> Wektor d (" << n << " par): ";
        gotoxy(60, d_row); cout << "Wektor d: ";
        for(long long i = 0; i < n; i++) {
            cin >> low >> up; d[i] = Interval<mpreal>(low, up);
            cout << "[" << low << "," << up << "] ";
        }
        ClearInputZone();

        gotoxy(60, d_row + 2); cout << "Trwa obliczanie (LDL^T)... ";
        vector<Interval<mpreal>> result = Crout_Symmetric_Full_LDL(mat, d);
        
        gotoxy(60, d_row + 4); cout << "--- WYNIKI ---";
        cout << scientific << uppercase << setprecision(16); // WŁĄCZENIE PRECYZJI MPREAL
        for(long long i = 0; i < n; i++) {
            gotoxy(60, d_row + 5 + i); cout << "d[" << i + 1 << "] = [" << result[i].a << " ; " << result[i].b << "],";
        }
        cout << defaultfloat << nouppercase << setprecision(6);
    }
}

// =====================================================================
// GŁÓWNA FUNKCJA URUCHAMIAJĄCA
// =====================================================================

void RunUI() {
    SetupConsole();
    mpreal::set_default_prec(256);

    while (true) {
        system("cls");
        DrawSeparator();
        
        DrawMenu(0);
        DataTypeMode selectedMode = GetMouseSelection();
        DrawMenu(static_cast<int>(selectedMode)); 

        DrawMatrixMenu(0);
        MatrixTypeMode selectedMatrix = GetMatrixMouseSelection();
        DrawMatrixMenu(static_cast<int>(selectedMatrix)); 
        
        switch (selectedMode) {
            case DataTypeMode::LONG_DOUBLE:
                ProcessLongDouble(selectedMatrix);
                break;
            case DataTypeMode::INTERVAL_POINT:
                ProcessIntervalPoint(selectedMatrix);
                break;
            case DataTypeMode::INTERVAL_RANGE:
                ProcessIntervalRange(selectedMatrix);
                break;
            case DataTypeMode::EXIT:
                return;
        }

        cin.clear();
        gotoxy(60, 27); cout << "[Wcisnij dowolny klawisz, aby wrocic...]";
        system("pause > nul"); 
    }
}