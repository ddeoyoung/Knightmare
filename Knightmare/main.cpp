#include "App.h"

CApp g_app;

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
        if (!g_app.Initialize(hWnd))
        {

            return -1;
        }
        return 0;

    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE)
        {
            DestroyWindow(hWnd);
        }
        else if ((HIWORD(lParam) & KF_REPEAT) == 0)
        {
            g_app.OnKeyDown(wParam);
        }
        return 0;

    case WM_KEYUP:
        g_app.OnKeyUp(wParam);
        return 0;
    case WM_KILLFOCUS:
        g_app.ClearInput();
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow)
{
    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"Knightmare";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClass(&wc);

    RECT rc = {0, 0, SCREEN_WIDTH * SCREEN_SCALE, SCREEN_HEIGHT * SCREEN_SCALE};
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);

    HWND hWnd = CreateWindow(L"Knightmare", L"Knightmare", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return 1;
    }

    ShowWindow(hWnd, nCmdShow);
    MSG msg = {};
    LARGE_INTEGER freq, oldTime, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&oldTime);

    while (msg.message != WM_QUIT)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            QueryPerformanceCounter(&now);
            float dt = (float)(now.QuadPart - oldTime.QuadPart) / (float)freq.QuadPart;
            oldTime = now;
            g_app.Update(dt);
            g_app.Render();
        }
    }
    return (int)msg.wParam;
}
