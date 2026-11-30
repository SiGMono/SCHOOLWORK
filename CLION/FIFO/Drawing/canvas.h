#ifndef CANVAS_H
#define CANVAS_H

#include <windows.h>

class Canvas {
    friend LRESULT CALLBACK CanvasWndProc(HWND, UINT, WPARAM, LPARAM);
public:
    Canvas(int width, int height, const wchar_t* title);
    ~Canvas();

    void begin();
    void end();

    void putpixel(int x, int y, COLORREF color);
    void line(int x1, int y1, int x2, int y2, COLORREF color);
    void circle(int x, int y, int radius, COLORREF color);
    void lineto(int x, int y, COLORREF color);
    void clearScreen(COLORREF color);
    void delay(int ms);
    void flush();

private:
    HWND hwnd;
    HDC hdcMem;
    HBITMAP hbmMem;
    HBITMAP hbmOld;
    int width;
    int height;
    int lastX;
    int lastY;
    bool hasLastPoint;
};

#endif
