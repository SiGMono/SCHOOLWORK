#include "canvas.h"

int main() {
    Canvas c(800, 600, L"Moja Biblioteka Canvas");
    c.begin();

    // Punkt w (10, 10) — czerwony
    c.putpixel(10, 10, RGB(255, 0, 0));
    c.delay(500);

    // Linia od (50, 50) do (200, 150) — niebieska
    c.line(50, 50, 200, 150, RGB(0, 0, 255));
    c.delay(500);

    // Okrąg o środku (400, 300) i promieniu 100 — zielony
    c.circle(400, 300, 100, RGB(0, 255, 0));
    c.delay(500);

    // Lineto — rysuje od ostatniego punktu do nowego
    c.lineto(300, 200, RGB(255, 255, 0));  // żółta
    c.lineto(500, 400, RGB(255, 0, 255));  // fioletowa
    c.lineto(100, 500, RGB(0, 255, 255));  // cyjan
    c.delay(500);

    // Wiele punktów — losowy wzór
    for (int i = 0; i < 50; i++) {
        c.putpixel(600 + (i * 4) % 150, 100 + (i * 7) % 200, RGB(255, 128, 0));
        c.delay(20);
    }
    c.delay(500);

    // Wyczyść ekran na niebiesko
    c.clearScreen(RGB(0, 0, 128));
    c.delay(500);

    // Rysuj coś nowego na czystym ekranie
    for (int i = 0; i < 20; i++) {
        c.circle(100 + i * 25, 300, 20 + i * 3, RGB(255, 255, 255));
        c.delay(50);
    }

    c.end();
    return 0;
}
