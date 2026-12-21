#include <iostream>

// Zamienia wartości dwóch zmiennych za pomocą wskaźników.
void swapWsk(int *a, int *b) {
    // Zapamiętanie pierwszej wartości pozwala uniknąć utraty danych.
    int tmp = *a;
    // Zapisanie wartości zmiennej wskazywanej przez b pod adresem a.
    *a = *b;
    // Przeniesienie zapamiętanej wartości pod adres b.
    *b = tmp;
}

// Zamienia wartości dwóch zmiennych za pomocą referencji.
void swapRef(int &a, int &b) {
    // Tymczasowa zmienna przechowuje pierwszą wartość.
    int tmp = a;
    // Referencje działają bezpośrednio na przekazanych zmiennych.
    a = b;
    b = tmp;
}

// Testy
bool testWSK(){
    int a1 = 10;
    int a2 = 20;
    swapWsk(&a1, &a2);
    if(a1 == 20 && a2 == 10) return true; else return false;
}

bool testREF(){
    int a1 = 10;
    int a2 = 20;
    swapRef(a1, a2);
    if(a1 == 20 && a2 == 10) return true; else return false;
}

int main() {/*
    // Początkowe wartości zmiennych.
    int x = 1, y = 2;

    // Przekazanie adresów zmiennych do funkcji używającej wskaźników.
    swapWsk(&x, &y);

    // Przekazanie zmiennych bezpośrednio do funkcji używającej referencji.
    swapRef(x, y);

    // Wyświetlenie końcowych wartości obu zmiennych.
    printf("x=%d y=%d\n", x, y);
    */
    if(testWSK()) std::cout<<"Test OK"; else std::cout<<"Test FAIL";
    std::cout<<"\n";
    if(testREF()) std::cout<<"Test OK"; else std::cout<<"Test FAIL";
    return 0;
}