# Zadanie laboratoryjne

[![C++ Documentation](https://img.shields.io/badge/Dokumentacja-C%2B%2B-00599C?logo=c%2B%2B&logoColor=white)](https://en.cppreference.com/w/)
[![doctest](https://img.shields.io/badge/Testy-doctest-2ea44f?logo=github&logoColor=white)](https://github.com/doctest/doctest)
[![GoogleTest](https://img.shields.io/badge/Testy-GoogleTest-4285F4?logo=google&logoColor=white)](https://github.com/google/googletest)
[![Visual Studio](https://img.shields.io/badge/IDE-Visual%20Studio-5C2D91?logo=visual-studio&logoColor=white)](https://visualstudio.microsoft.com/)
[![VS Code](https://img.shields.io/badge/IDE-VS%20Code-007ACC?logo=visualstudiocode&logoColor=white)](https://code.visualstudio.com/)
[![CLion](https://img.shields.io/badge/IDE-CLion-000000?logo=jetbrains&logoColor=white)](https://www.jetbrains.com/clion/)
[![GitHub Markdown](https://img.shields.io/badge/Format-GitHub%20Markdown-181717?logo=github&logoColor=white)](https://docs.github.com/en/get-started/writing-on-github/getting-started-with-writing-and-formatting-on-github/basic-writing-and-formatting-syntax)

**Przedmiot:** _Algorytmy i struktury danych_  

## Dane studenta

| Pole | Wartość |
| --- | --- |
| Imię i nazwisko | Szymon Zeller |
| Numer albumu | 10149 |
| Kierunek / specjalność | Informatyka |
| Rok/Semestr | II/III |
| Grupa laboratoryjna | grupa 1 |
| Rok akademicki | 2026/2027 |
| Prowadzący | mgr inż. Artur Pelo |

## Informacje o zadaniu

| Pole | Wartość |
| --- | --- |
| Numer laboratorium | 6 |
| Temat laboratorium | Referencje do zmiennych i problemy pamięciowe |
| Data realizacji | 2026.12.21 |
| Data oddania | +7d |
| Język / technologia | CPP |
| Środowisko / narzędzie | VSC |

## Treść zadania

Krótki opis zadania:

Napisz program w C++ z wykorzystaniem referencji do zmiennych. Program powinien zawierać funkcje, które modyfikują wartości przekazywanych zmiennych poprzez referencje. 
Stwórz dowolną funkcję i napisz do niej testy jednostkowe. 


## Wymagania funkcjonalne

| ID | Opis wymagania | Poziom |
| --- | --- | --- |
| WF-01 | Program powinien wykorzystywać referencje do zmiennych. | Wysoki |
| WF-02 | Program powinien zawierać funkcje, które modyfikują wartości przekazywanych zmiennych poprzez referencje. | Wysoki |
| WF-03 | Program powinien zawierać testy jednostkowe dla funkcji. | Wysoki |
| WF-04 | Program powinien obsługiwać różne przypadki brzegowe (np. przekazywanie pustych zmiennych, zmiennych o różnych typach). | Średni |



## Wymagania niefunkcjonalne

| ID | Opis wymagania | Poziom |
| --- | --- | --- |
| WN-01 | Program kompiluje się bez błędów i ostrzeżeń kompilatora. | Wysoki |
| WN-02 | Kod źródłowy jest czytelny i odpowiednio skomentowany. | Wysoki |
| WN-03 | Implementacja jest zgodna z zasadami programowania w C++. | Średni |
| WN-04 | Program powinien być napisany zgodnie z zasadmami `czystego kodu`. | Średni |
| WN-05 | Testy jednostkowe powinny być kompletne i pokrywać różne scenariusze użycia funkcji. | Średni |


### Kod źródłowy programu
```CPP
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
```
## Przesłanie pliku do oceny:

[![Upload ZIP](https://img.shields.io/badge/Upload-AISD_KowalskiJan_Lab6.zip-2ea44f?logo=icloud&logoColor=white)](https://upload2.pelo.com.pl) [zawartość, uzupełniony TEN plik w podfolderze LAB6 z plikami źródłowymi]

## Ocena prowadzącego

ocena: ................................................................

Uwagi prowadzącego:

................................................................................

................................................................................

Podpis prowadzącego: ........................................................
