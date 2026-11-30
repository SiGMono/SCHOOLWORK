#define UNICODE
#define _UNICODE
#include "canvas.h"
#include <stdexcept>

static Canvas* g_canvas = nullptr;

LRESULT CALLBACK CanvasWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        if (g_canvas && g_canvas->hdcMem) {
            BitBlt(hdc, 0, 0, g_canvas->width, g_canvas->height,
                   g_canvas->hdcMem, 0, 0, SRCCOPY);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

Canvas::Canvas(int width, int height, const wchar_t* title)
    : width(width), height(height), lastX(0), lastY(0), hasLastPoint(false)
{
    const wchar_t CLASS_NAME[] = L"CanvasWindowClass";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = CanvasWndProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassW(&wc);

    hwnd = CreateWindowExW(0, CLASS_NAME, title,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, width, height,
        nullptr, nullptr, GetModuleHandle(nullptr), nullptr);

    if (!hwnd) throw std::runtime_error("Failed to create window");
}

Canvas::~Canvas() {
    if (hdcMem) {
        SelectObject(hdcMem, hbmOld);
        DeleteObject(hbmMem);
        DeleteDC(hdcMem);
    }
    if (hwnd) DestroyWindow(hwnd);
}

void Canvas::begin() {
    g_canvas = this;
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    HDC hdc = GetDC(hwnd);
    hdcMem = CreateCompatibleDC(hdc);
    hbmMem = CreateCompatibleBitmap(hdc, width, height);
    hbmOld = (HBITMAP)SelectObject(hdcMem, hbmMem);
    ReleaseDC(hwnd, hdc);

    clearScreen(RGB(255, 255, 255));
}

void Canvas::end() {
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    g_canvas = nullptr;
}

void Canvas::putpixel(int x, int y, COLORREF color) {
    if (x < 0 || x >= width || y < 0 || y >= height) return;
    SetPixel(hdcMem, x, y, color);
}

void Canvas::line(int x1, int y1, int x2, int y2, COLORREF color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    int x = x1, y = y1;
    while (true) {
        putpixel(x, y, color);
        if (x == x2 && y == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x += sx; }
        if (e2 < dx) { err += dx; y += sy; }
    }
}

void Canvas::circle(int x, int y, int radius, COLORREF color) {
    int cx = 0, cy = radius;
    int d = 3 - 2 * radius;

    auto drawSymmetric = [&](int px, int py) {
        putpixel(x + px, y + py, color);
        putpixel(x - px, y + py, color);
        putpixel(x + px, y - py, color);
        putpixel(x - px, y - py, color);
        putpixel(x + py, y + px, color);
        putpixel(x - py, y + px, color);
        putpixel(x + py, y - px, color);
        putpixel(x - py, y - px, color);
    };

    drawSymmetric(cx, cy);

    while (cx <= cy) {
        cx++;
        if (d > 0) {
            cy--;
            d = d + 4 * (cx - cy) + 10;
        } else {
            d = d + 4 * cx + 6;
        }
        drawSymmetric(cx, cy);
    }
}

void Canvas::lineto(int x, int y, COLORREF color) {
    if (!hasLastPoint) {
        lastX = x;
        lastY = y;
        hasLastPoint = true;
        return;
    }
    line(lastX, lastY, x, y, color);
    lastX = x;
    lastY = y;
}

void Canvas::clearScreen(COLORREF color) {
    HBRUSH hBrush = CreateSolidBrush(color);
    RECT rect = { 0, 0, width, height };
    FillRect(hdcMem, &rect, hBrush);
    DeleteObject(hBrush);
    flush();
}

void Canvas::flush() {
    if (!hwnd || !hdcMem) return;
    HDC hdc = GetDC(hwnd);
    BitBlt(hdc, 0, 0, width, height, hdcMem, 0, 0, SRCCOPY);
    ReleaseDC(hwnd, hdc);
}

void Canvas::delay(int ms) {
    auto start = GetTickCount();
    while (GetTickCount() - start < ms) {
        MSG msg;
        if (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        Sleep(1);
    }
    flush();
}
