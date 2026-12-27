// Desktop demo only. No hardware timing or electrical validation.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>
#include "demo_game.hpp"

static idrisi_demo::Game game;
static idris::Frame frame{};
static idris::Buttons buttons{};
static idris::byte held = 0;
static ULONGLONG last_ms = 0;
static unsigned accumulator = 0;

static idris::byte key_mask(WPARAM key) {
    return key == VK_LEFT ? idrisi_demo::Left : key == VK_RIGHT ? idrisi_demo::Right :
    key == VK_UP ? idrisi_demo::Up : key == VK_DOWN ? idrisi_demo::Down : 0;
}

static void paint(HWND hwnd) {
    PAINTSTRUCT ps; HDC dc = BeginPaint(hwnd, &ps);
    RECT client; GetClientRect(hwnd, &client);
    FillRect(dc, &client, reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1));
    game.draw(frame);
    static std::uint32_t pixels[128 * 64];
    for (int y = 0; y < 64; ++y) for (int x = 0; x < 128; ++x)
    pixels[y * 128 + x] = (frame[128 * (y / 8) + x] & (1u << (y % 8))) ? 0x00e8ffe8u : 0x00101010u;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = 128; bi.bmiHeader.biHeight = -64;
    bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
    SetStretchBltMode(dc, COLORONCOLOR);
    StretchDIBits(dc, 16, 16, 512, 256, 0, 0, 128, 64, pixels, &bi, DIB_RGB_COLORS, SRCCOPY);
    const char* hint = "Arrows: move   R: reset   (desktop demo)";
    TextOutA(dc, 16, 286, hint, lstrlenA(hint));
    EndPaint(hwnd, &ps);
}

static void advance(HWND hwnd) {
    ULONGLONG now = GetTickCount64();
    ULONGLONG delta = now - last_ms; last_ms = now;
    if (delta > 250) delta = 250;
    for (ULONGLONG i = 0; i < delta; ++i) { buttons.sample(held); accumulator += 60; if (accumulator >= 1000u) { game.tick(buttons.consume()); accumulator -= 1000u; } }
        InvalidateRect(hwnd, nullptr, FALSE);
}

static LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    if (msg == WM_CREATE) { last_ms = GetTickCount64(); return SetTimer(hwnd, 1, 10, nullptr) ? 0 : -1; }
    if (msg == WM_TIMER) { advance(hwnd); return 0; }
    if (msg == WM_KEYDOWN) {
    advance(hwnd);
        if (w == 'R' && !(l & (1LL << 30))) { game = {}; accumulator = 0; }
        held |= key_mask(w); return 0;
    }
    if (msg == WM_KEYUP) { advance(hwnd); held &= static_cast<idris::byte>(~key_mask(w)); return 0; }
    if (msg == WM_KILLFOCUS) { advance(hwnd); held = 0; return 0; }
    if (msg == WM_PAINT) { paint(hwnd); return 0; }
    if (msg == WM_DESTROY) { KillTimer(hwnd, 1); PostQuitMessage(0); return 0; }
    return DefWindowProcW(hwnd, msg, w, l);
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int show) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = wnd_proc; wc.hInstance = inst; wc.lpszClassName = L"IdrisiDemo";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    if (!RegisterClassW(&wc)) return 1;
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT r{0, 0, 544, 320};
    if (!AdjustWindowRect(&r, style, FALSE)) return 2;
    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"Idrisi demo simulator", style,
    CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top, nullptr, nullptr, inst, nullptr);
    if (!hwnd) return 3;
    ShowWindow(hwnd, show); UpdateWindow(hwnd);
    MSG msg{}; int status;
    while ((status = GetMessageW(&msg, nullptr, 0, 0)) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    return status == -1 ? 4 : static_cast<int>(msg.wParam);
}