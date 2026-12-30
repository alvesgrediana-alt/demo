#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <vector>
#include <cmath>

struct Player {
    const wchar_t* name;
    int x, y;
    int hp;
};

static const wchar_t CLASS_NAME[] = L"ESPTrainingWindow";

void line(HDC dc, int x1, int y1, int x2, int y2, COLORREF color, int width = 2) {
    HPEN pen = CreatePen(PS_SOLID, width, color);
    HGDIOBJ old = SelectObject(dc, pen);
    MoveToEx(dc, x1, y1, nullptr);
    LineTo(dc, x2, y2);
    SelectObject(dc, old);
    DeleteObject(pen);
}

void text(HDC dc, int x, int y, const std::wstring& s, COLORREF color) {
    SetTextColor(dc, color);
    SetBkMode(dc, TRANSPARENT);
    TextOutW(dc, x, y, s.c_str(), (int)s.size());
}

void drawPlayer(HDC dc, const Player& p, int index) {
    const COLORREF green = RGB(70, 235, 150);
    int x = p.x, y = p.y;

    // Bounding box
    HPEN boxPen = CreatePen(PS_SOLID, 2, green);
    HGDIOBJ oldPen = SelectObject(dc, boxPen);
    HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(HOLLOW_BRUSH));
    Rectangle(dc, x - 34, y - 84, x + 34, y + 74);
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(boxPen);

    // Skeleton
    int headY = y - 68;
    Ellipse(dc, x - 10, headY - 10, x + 10, headY + 10);
    line(dc, x, headY + 10, x, y - 10, green);
    line(dc, x, y - 10, x - 23, y + 24, green);
    line(dc, x, y - 10, x + 23, y + 24, green);
    line(dc, x, y - 10, x - 18, y + 66, green);
    line(dc, x, y - 10, x + 18, y + 66, green);
    line(dc, x, y - 42, x - 28, y - 4, green);
    line(dc, x, y - 42, x + 28, y - 4, green);

    // Health bar
    RECT bg{ x - 34, y - 96, x + 34, y - 89 };
    HBRUSH dark = CreateSolidBrush(RGB(55, 55, 65));
    FillRect(dc, &bg, dark);
    DeleteObject(dark);
    RECT fg{ x - 34, y - 96, x - 34 + (68 * p.hp / 100), y - 89 };
    HBRUSH hp = CreateSolidBrush(p.hp > 50 ? RGB(70, 220, 120) : RGB(245, 175, 65));
    FillRect(dc, &fg, hp);
    DeleteObject(hp);

    text(dc, x - 34, y - 119, p.name, RGB(245, 245, 250));
    text(dc, x - 34, y + 82, L"Treino  |  " + std::to_wstring(12 + index * 7) + L" m", RGB(160, 210, 255));
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT r; GetClientRect(hwnd, &r);
        HBRUSH bg = CreateSolidBrush(RGB(16, 18, 25));
        FillRect(dc, &r, bg); DeleteObject(bg);

        text(dc, 24, 18, L"CROSSFIRE BR - SIMULADOR DE TREINAMENTO ESP", RGB(100, 220, 255));
        text(dc, 24, 42, L"DEMONSTRACAO INDEPENDENTE | PERSONAGENS FICTICIOS", RGB(150, 155, 170));
        text(dc, 24, r.bottom - 34, L"F1: ajuda   |   ESC: sair", RGB(130, 140, 155));

        std::vector<Player> players{
            {L"ALVO_01", r.right / 2 - 190, r.bottom / 2 - 5, 100},
            {L"ALVO_02", r.right / 2 + 5, r.bottom / 2 + 15, 72},
            {L"ALVO_03", r.right / 2 + 205, r.bottom / 2 - 25, 38}
        };
        for (int i = 0; i < (int)players.size(); ++i) drawPlayer(dc, players[i], i);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) DestroyWindow(hwnd);
        if (wp == VK_F1) MessageBoxW(hwnd,
            L"Este programa e um simulador visual independente.\\n"
            L"Os alvos sao ficticios e nao representam jogadores reais.\\n"
            L"Nao le memoria, nao injeta codigo e nao se conecta ao CrossFire.",
            L"Ajuda - Treinamento ESP", MB_OK | MB_ICONINFORMATION);
        return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int nCmdShow) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(0, CLASS_NAME,
        L"CrossFire BR - Treinamento ESP (Demo)",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1050, 700,
        nullptr, nullptr, hInst, nullptr);
    if (!hwnd) return 1;
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
