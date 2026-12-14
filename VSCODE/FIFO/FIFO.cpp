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
