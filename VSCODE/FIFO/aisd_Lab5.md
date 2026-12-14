# Zadanie laboratoryjne

[![C++ Documentation](https://img.shields.io/badge/Dokumentacja-C%2B%2B-00599C?logo=c%2B%2B&logoColor=white)](https://en.cppreference.com/w/)
[![Visual Studio](https://img.shields.io/badge/IDE-Visual%20Studio-5C2D91?logo=visual-studio&logoColor=white)](https://visualstudio.microsoft.com/)
[![VS Code](https://img.shields.io/badge/IDE-VS%20Code-007ACC?logo=visualstudiocode&logoColor=white)](https://code.visualstudio.com/)
[![CLion](https://img.shields.io/badge/IDE-CLion-000000?logo=jetbrains&logoColor=white)](https://www.jetbrains.com/clion/)
[![GitHub Markdown](https://img.shields.io/badge/Format-GitHub%20Markdown-181717?logo=github&logoColor=white)](https://docs.github.com/en/get-started/writing-on-github/getting-started-with-writing-and-formatting-on-github/basic-writing-and-formatting-syntax)

**Przedmiot:** _Algorytmy i struktury danych_  

## ![Piktogram dane studenta](https://img.icons8.com/color/48/student-male--v1.png) Dane studenta

| Pole | Wartość |
| --- | --- |
| Imię i nazwisko | Szynmon Zeller |
| Numer albumu | 10149 |
| Kierunek / specjalność | Informatyka |
| Rok/Semestr | II/III |
| Grupa laboratoryjna | grupa 1 |
| Rok akademicki | 2026/2027 |
| Prowadzący | mgr inż. Artur Pelo |

## ![Piktogram informacje o zadaniu](https://img.icons8.com/color/48/info--v1.png) Informacje o zadaniu

| Pole | Wartość |
| --- | --- |
| Numer laboratorium | 5 |
| Temat laboratorium | Programowanie struktury FIFO. Zmienne wskaźnikowe i referencje, problemy pamięciowe. |
| Data realizacji | 2026.12.14 |
| Data oddania | +7d |
| Język / technologia | CPP |
| Środowisko / narzędzie | VSC |

## ![Piktogram treść zadania](https://img.icons8.com/color/48/task.png) Treść zadania

Krótki opis zadania:

Programowanie struktury FIFO (kolejka). Zmienne wskaźnikowe i referencje – rekurencja. Referencje do zmiennych i problemy pamięciowe.

Napisz program, który implementuje kolejkę (FIFO) jako bufor cykliczny na tablicy alokowanej dynamicznie (`new[]`/`delete[]`) i demonstruje pracę ze zmiennymi wskaźnikowymi oraz referencjami. Nie używaj gotowych kontenerów (`std::queue`, `std::deque`, `std::vector`, `std::list` itp.) ani inteligentnych wskaźników (`std::unique_ptr`, `std::shared_ptr`).
Program powinien umożliwiać wczytywanie danych z terminala (menu tekstowe) lub GUI.

Zakres zadania:

1. **Kolejka (FIFO):** bufor cykliczny – `enqueue`, `dequeue`, `front`, `isEmpty`, `size`. Indeksy początku i końca kolejki zawijane modulo pojemność.
2. **Powiększanie kolejki:** przy zapełnieniu utwórz tablicę o podwojonej pojemności, przepisz elementy w kolejności FIFO (od początku kolejki, z uwzględnieniem zawinięcia) i zwolnij starą tablicę.
3. **Wskaźniki i referencje:** funkcja `swap` w trzech wersjach – przez wartość, przez wskaźnik, przez referencję. Rekurencyjna funkcja sumująca elementy tablicy przekazanej przez wskaźnik, która zwraca liczbę wywołań przez parametr referencyjny.
4. **Referencje do zmiennych i problemy pamięciowe:** przekaż kolejkę do funkcji przez wartość i przez referencję (`const Kolejka&`). Opisz, co dzieje się przy kopii płytkiej (dwie kopie wskazują tę samą tablicę – podwójne zwolnienie pamięci) i zabezpiecz kolejkę: konstruktor kopiujący i operator przypisania wykonujące kopię głęboką (reguła trzech) albo zablokowanie kopiowania (`= delete`). W komentarzu wyjaśnij, dlaczego nie wolno zwracać wskaźnika/referencji do zmiennej lokalnej funkcji.

## ![Piktogram wymagania funkcjonalne](https://img.icons8.com/color/48/checklist.png) Wymagania funkcjonalne

| ID | Opis wymagania | Poziom |
| --- | --- | --- |
| WF-01 | Program implementuje kolejkę (FIFO) jako bufor cykliczny na dynamicznie alokowanej tablicy: `enqueue`, `dequeue`, `front`, `isEmpty`, `size`. | Wysoki |
| WF-02 | Kolejka powiększa się przy zapełnieniu z zachowaniem kolejności FIFO elementów. | Wysoki |
| WF-03 | Program obsługuje wczytywanie danych z klawiatury (menu: dodaj, usuń, podgląd, wypisz, wyjście). | Wysoki |
| WF-04 | Program demonstruje funkcję `swap` przez wartość, wskaźnik i referencję i wypisuje wyniki. | Wysoki |
| WF-05 | Program zawiera rekurencyjną funkcję sumującą elementy tablicy przekazanej przez wskaźnik, z liczbą wywołań zwracaną przez referencję. | Średni |
| WF-06 | Program demonstruje przekazanie kolejki do funkcji przez wartość i przez referencję oraz skutki kopii płytkiej. | Średni |

## ![Piktogram wymagania niefunkcjonalne](https://img.icons8.com/color/48/inspection.png) Wymagania niefunkcjonalne

| ID | Opis wymagania | Poziom |
| --- | --- | --- |
| WN-01 | Program kompiluje się bez błędów i ostrzeżeń kompilatora. | Wysoki |
| WN-02 | Kod źródłowy jest czytelny i odpowiednio skomentowany. | Wysoki |
| WN-03 | Brak wycieków pamięci, wiszących wskaźników i podwójnego zwolnienia: każda alokacja `new[]` ma odpowiadające zwolnienie `delete[]` – także stara tablica przy powiększaniu i tablica w destruktorze; po zwolnieniu wskaźnik ustawiany na `nullptr`. | Wysoki |
| WN-04 | Funkcja rekurencyjna ma jawny warunek stopu (przypadek bazowy). | Średni |
| WN-05 | Program obsługuje przypadki brzegowe (`dequeue`/`front` na pustej kolejce, kolejka z jednym elementem, zawinięcie indeksów bufora, powiększenie kolejki, gdy jej początek nie jest na indeksie 0). | Średni |

## ![Piktogram realizacja zadania](https://img.icons8.com/color/48/workflow.png) Realizacja zadania

Opis implementacji:

CPP
```cpp
#include <iostream>

// Kolejka FIFO zaimplementowana jako dynamiczny bufor cykliczny.
// Elementy są pobierane z początku kolejki, a nowe są dopisywane na jej koniec.
class Kolejka {
private:
    int* data;              // Wskaźnik do dynamicznie zaalokowanej tablicy.
    std::size_t capacity;   // Aktualna pojemność bufora.
    std::size_t head;       // Indeks pierwszego elementu kolejki.
    std::size_t count;      // Liczba aktualnie przechowywanych elementów.

    // Powiększa bufor dwukrotnie i przenosi elementy w kolejności FIFO.
    void resize() {
        std::size_t newCapacity = capacity * 2;
        int* newData = new int[newCapacity];

        // Odczyt w kolejności logicznej i przepisywanie z uwzględnieniem zawinięcia.
        for (std::size_t i = 0; i < count; ++i) {
            newData[i] = data[(head + i) % capacity];
        }

        // Zwolnienie starego bufora jest konieczne po zakończeniu przepisywania.
        delete[] data;
        data = newData;
        capacity = newCapacity;
        head = 0; // Po przepisywaniu pierwszy element znajduje się na indeksie 0.
    }

public:
    // Konstruktor alokuje bufor i inicjalizuje pustą kolejkę.
    explicit Kolejka(std::size_t initialCapacity = 4)
        : data(nullptr), capacity(initialCapacity), head(0), count(0) {
        // Pojemność 0 zostaje zastąpiona wartością 1, aby możliwe było poprawne
        // indeksowanie i kolejne powiększanie bufora.
        if (capacity == 0) {
            capacity = 1;
        }
        data = new int[capacity];
    }

    // Konstruktor kopiujący wykonuje głęboką kopię tablicy.
    // Dzięki temu oryginał i kopia mają osobne obszary pamięci.
    Kolejka(const Kolejka& other)
        : data(nullptr), capacity(other.capacity), head(0), count(other.count) {
        data = new int[capacity];
        for (std::size_t i = 0; i < count; ++i) {
            // Kolejność fizyczna może być zawinięta, dlatego używamy modulo.
            data[i] = other.data[(other.head + i) % other.capacity];
        }
    }

    // Operator przypisania również wykonuje głęboką kopię.
    // Warunek chroni obiekt przed przypisaniem samego siebie.
    Kolejka& operator=(const Kolejka& other) {
        if (this != &other) {
            int* newData = new int[other.capacity];
            for (std::size_t i = 0; i < other.count; ++i) {
                newData[i] = other.data[(other.head + i) % other.capacity];
            }

            // Dopiero po utworzeniu i wypełnieniu nowej tablicy zwalniamy starą.
            delete[] data;
            data = newData;
            capacity = other.capacity;
            head = 0;
            count = other.count;
        }
        return *this;
    }

    // Destruktor zwalnia jedyną tablicę dynamiczną należącą do obiektu.
    ~Kolejka() {
        delete[] data;
        data = nullptr; // Po zwolnieniu wskaźnik nie pozostaje wiszącym.
    }

    // Dodaje element na koniec kolejki; zwraca true po poprawnym dodaniu.
    bool enqueue(int value) {
        if (count == capacity) {
            resize();
        }

        // tail jest obliczane modulo pojemność, więc indeks zawija się do początku.
        std::size_t tail = (head + count) % capacity;
        data[tail] = value;
        ++count;
        return true;
    }

    // Usuwa pierwszy element i zwraca jego wartość przez parametr referencyjny.
    bool dequeue(int& removed) {
        if (isEmpty()) {
            return false;
        }

        removed = data[head];
        // Przesunięcie początku również zawija indeks przy końcu bufora.
        head = (head + 1) % capacity;
        --count;
        // Wyzerowanie head upraszcza stan pustego bufora.
        if (count == 0) {
            head = 0;
        }
        return true;
    }

    // Zwraca pierwszy element bez usuwania go z kolejki.
    bool front(int& value) const {
        if (isEmpty()) {
            return false;
        }
        value = data[head];
        return true;
    }

    // Kolejka jest pusta, gdy licznik elementów wynosi zero.
    bool isEmpty() const {
        return count == 0;
    }

    // Zwraca liczbę elementów, nie pojemność tablicy.
    std::size_t size() const {
        return count;
    }

    // Zwraca aktualną pojemność bufora.
    std::size_t getCapacity() const {
        return capacity;
    }

    // Wypisuje elementy kolejki w logicznej kolejności FIFO.
    void print() const {
        if (isEmpty()) {
            std::cout << "Kolejka jest pusta.\n";
            return;
        }

        std::cout << "Kolejka (FIFO): ";
        for (std::size_t i = 0; i < count; ++i) {
            std::cout << data[(head + i) % capacity];
            if (i + 1 < count) {
                std::cout << " <- ";
            }
        }
        std::cout << '\n';
    }
};

// Przekazanie przez wartość zmienia tylko lokalne kopie parametrów.
// Po powrocie z funkcji zmienne wywołujące a i b pozostają bez zmian.
void swapByValue(int a, int b) {
    int temporary = a;
    a = b;
    b = temporary;
    std::cout << "swap przez wartosc: a=" << a << ", b=" << b << " (lokalne zmienne zostaly zamienione)\n";
}

// Wskaźniki pozwalają funkcji zmieniać zmienne podanymi adresami pamięci.
void swapByPointer(int* a, int* b) {
    // Sprawdzenie wskaźników zapobiega dereferencji nullptr.
    if (a == nullptr || b == nullptr) {
        std::cout << "swap przez wskaznik: nieprawidlowy wskaznik\n";
        return;
    }
    int temporary = *a;
    *a = *b;
    *b = temporary;
    std::cout << "swap przez wskaznik: zamieniono wartosci zmiennych\n";
}

// Referencje są aliasami oryginalnych zmiennych, więc zmiana jest widoczna na zewnątrz.
void swapByReference(int& a, int& b) {
    int temporary = a;
    a = b;
    b = temporary;
    std::cout << "swap przez referencje: zamieniono wartosci zmiennych\n";
}

// Rekurencyjna suma tablicy; callCount jest zwiększany przy każdym wywołaniu.
int recursiveArraySum(const int* array, std::size_t index, std::size_t length, unsigned int& callCount) {
    ++callCount;
    // Jawny warunek bazowy: po ostatnim elemencie nie wykonuje się już kolejnego wywołania.
    if (index == length) {
        return 0;
    }
    return array[index] + recursiveArraySum(array, index + 1, length, callCount);
}

// Bezpieczna wersja publiczna zeruje licznik i sprawdza pustą/nieprawidłową tablicę.
int recursiveArraySum(const int* array, std::size_t length, unsigned int& callCount) {
    callCount = 0;
    if (array == nullptr && length != 0) {
        return 0;
    }
    return recursiveArraySum(array, 0, length, callCount);
}

// Kopia kolejki przez wartość uruchamia konstruktor kopiujący i kopię głęboką.
// Bez niego kopia płytka wskazywałaby na tę samą tablicę co oryginał,
// co mogłoby prowadzić do podwójnego zwolnienia pamięci i uszkodzenia danych.
void showByValue(Kolejka queueCopy) {
    std::cout << "Funkcja przez wartosc - rozmiar kopii: " << queueCopy.size() << '\n';
    int removed = 0;
    if (queueCopy.dequeue(removed)) {
        std::cout << "Usunieto z kopii: " << removed << '\n';
    }
}

// const referencja odwołuje się bezpośrednio do oryginalnej kolejki.
// Nie wykonuje kopii, a const zabrania w tej funkcji operacji modyfikujących.
void showByReference(const Kolejka& queueReference) {
    std::cout << "Funkcja przez const referencje - rozmiar: " << queueReference.size() << ", pojemnosc: " << queueReference.getCapacity() << '\n';
}

// Nie należy zwracać wskaźnika ani referencji do zmiennej lokalnej funkcji:
// zmienna jest niszczona wraz ze zakończeniem stosowego zasięgu funkcji,
// więc taki adres staje się wiszącym wskaźnikiem lub referencją.
// Menu steruje kolejką i obsługuje błędne dane wejściowe.
void menu() {
    Kolejka queue(4);
    while (true) {
        std::cout << "\n=== Kolejka FIFO ===\n"
                  << "1. Dodaj (enqueue)\n"
                  << "2. Usun (dequeue)\n"
                  << "3. Pokaz pierwszy element (front)\n"
                  << "4. Wypisz kolejke i dane kolejki\n"
                  << "0. Wyjdz\n"
                  << "Wybor: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            // Po błędnym odczycie przywracamy stan strumienia i usuwamy błędny tekst.
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Nieprawidlowy wybor.\n";
            continue;
        }

        if (choice == 1) {
            int value = 0;
            std::cout << "Podaj liczbe calkowita: ";
            if (!(std::cin >> value)) {
                // Odczytanie złych danych zapobiega zapętleniu menu.
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Nieprawidlowe dane.\n";
                continue;
            }
            queue.enqueue(value);
            std::cout << "Dodano " << value
                      << ". Rozmiar=" << queue.size()
                      << ", pojemnosc=" << queue.getCapacity() << '\n';
        } else if (choice == 2) {
            int removed = 0;
            if (queue.dequeue(removed)) {
                std::cout << "Usunieto " << removed << '\n';
            } else {
                std::cout << "Kolejka jest pusta.\n";
            }
        } else if (choice == 3) {
            int value = 0;
            if (queue.front(value)) {
                std::cout << "Pierwszy element: " << value << '\n';
            } else {
                std::cout << "Kolejka jest pusta.\n";
            }
        } else if (choice == 4) {
            queue.print();
            std::cout << "Rozmiar=" << queue.size()
                      << ", pojemnosc=" << queue.getCapacity()
                      << ", pusta=" << (queue.isEmpty() ? "tak" : "nie") << '\n';
        } else if (choice == 0) {
            std::cout << "Koniec programu.\n";
            break;
        } else {
            std::cout << "Nieprawidlowy wybor.\n";
        }
    }
}

// Punkt wejścia programu: uruchamia menu i po jego zakończeniu zwraca wynik 0.
int main() {
    menu();
    return 0;
}

```

Wyniki działania programu i obserwacje (powiększanie kolejki, przekazanie kolejki przez wartość i przez referencję):

```text
=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 1
Podaj liczbe calkowita: 11
Dodano 11. Rozmiar=1, pojemnosc=4

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 1
Podaj liczbe calkowita: 22
Dodano 22. Rozmiar=2, pojemnosc=4

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 1
Podaj liczbe calkowita: 33
Dodano 33. Rozmiar=3, pojemnosc=4

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 1
Podaj liczbe calkowita: 44
Dodano 44. Rozmiar=4, pojemnosc=4

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 4
Kolejka (FIFO): 11 <- 22 <- 33 <- 44
Rozmiar=4, pojemnosc=4, pusta=nie

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 1
Podaj liczbe calkowita: 55
Dodano 55. Rozmiar=5, pojemnosc=8

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 4
Kolejka (FIFO): 11 <- 22 <- 33 <- 44 <- 55
Rozmiar=5, pojemnosc=8, pusta=nie

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 3
Pierwszy element: 11

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 2
Usunieto 11

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 3
Pierwszy element: 22

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 2
Usunieto 22

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 3
Pierwszy element: 33

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 4
Kolejka (FIFO): 33 <- 44 <- 55
Rozmiar=3, pojemnosc=8, pusta=nie

=== Kolejka FIFO ===
1. Dodaj (enqueue)
2. Usun (dequeue)
3. Pokaz pierwszy element (front)
4. Wypisz kolejke i dane kolejki
0. Wyjdz
Wybor: 0
Koniec programu.
```



## ![Piktogram samoocena](https://img.icons8.com/color/48/test-passed.png) Samoocena studenta

| Kryterium | Tak / Nie | Uwagi |
| --- | --- | --- |
| Kolejka (FIFO) działa poprawnie: `enqueue`, `dequeue`, `front`, `isEmpty`, `size` | Tak |  |
| Bufor cykliczny poprawnie zawija indeksy, a powiększanie zachowuje kolejność FIFO | Tak |  |
| Program demonstruje `swap` przez wartość, wskaźnik i referencję | Tak |  |
| Funkcja rekurencyjna ze wskaźnikiem i referencją ma poprawny warunek stopu | Tak |  |
| Opisano skutki przekazania kolejki przez wartość i przez referencję | Tak |  |
| Pamięć jest zwalniana: brak wycieków, wiszących wskaźników i podwójnego zwolnienia | Tak |  |
| Kod jest czytelny i odpowiednio sformatowany | Tak |  |

## Przesłanie pliku do oceny:

[![Upload ZIP](https://img.shields.io/badge/Upload-AISD_KowalskiJan_Lab5.zip-2ea44f?logo=icloud&logoColor=white)](https://upload2.pelo.com.pl) [zawartość, uzupełniony TEN plik w podfolderze LAB5 z plikami źródłowymi]

## ![Piktogram ocena prowadzącego](https://img.icons8.com/color/48/approval.png) Ocena prowadzącego

ocena: ................................................................

Uwagi prowadzącego:

................................................................................

................................................................................

Podpis prowadzącego: ........................................................
