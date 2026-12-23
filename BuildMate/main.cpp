#ifndef UNICODE
#define UNICODE
#endif

#ifndef _UNICODE
#define _UNICODE
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <commctrl.h>

#pragma comment(lib, "comctl32.lib")
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

int S(int v);
void InitFonts();
void FreeFonts();
void RegisterUiClasses(HINSTANCE hInst);
void InitializeAppState();
void LayoutChildren(HWND hwnd);
void RebuildContent();
LRESULT CALLBACK MainProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK ContentProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

extern HINSTANCE g_hInst;
extern HWND g_hMain;
extern HWND g_hSidebar;
extern HWND g_hContent;
extern HWND g_hModal;
extern int g_dpi;

static const wchar_t* kMainClass = L"BuildMateMain";
static const wchar_t* kContentClass = L"BuildMateContent";

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    (void)hPrevInstance;
    (void)lpCmdLine;

    g_hInst = hInstance;

    SetProcessDPIAware();

    HDC screenDc = GetDC(nullptr);
    g_dpi = GetDeviceCaps(screenDc, LOGPIXELSX);
    ReleaseDC(nullptr, screenDc);

    if (g_dpi <= 0)
    {
        g_dpi = 96;
    }

    INITCOMMONCONTROLSEX icc = {};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_STANDARD_CLASSES | ICC_LISTVIEW_CLASSES | ICC_BAR_CLASSES;
    InitCommonControlsEx(&icc);

    InitFonts();

    RegisterUiClasses(hInstance);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MainProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hIconSm = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kMainClass;

    if (!RegisterClassExW(&wc))
    {
        FreeFonts();
        return 1;
    }

    WNDCLASSEXW cc = {};
    cc.cbSize = sizeof(cc);
    cc.style = CS_HREDRAW | CS_VREDRAW;
    cc.lpfnWndProc = ContentProc;
    cc.hInstance = hInstance;
    cc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    cc.lpszClassName = kContentClass;

    if (!RegisterClassExW(&cc))
    {
        FreeFonts();
        return 1;
    }

    DWORD style = WS_OVERLAPPEDWINDOW;
    RECT rc = { 0, 0, S(1240), S(680) };
    AdjustWindowRectEx(&rc, style, FALSE, 0);
    int outerW = rc.right - rc.left;
    int outerH = rc.bottom - rc.top;

    RECT work = {};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    int workW = work.right - work.left;
    int workH = work.bottom - work.top;
    int posX = work.left + (workW > outerW ? (workW - outerW) / 2 : 0);
    int posY = work.top + (workH > outerH ? (workH - outerH) / 2 : 0);

    HWND hwnd = CreateWindowExW(0, kMainClass, L"BuildMate — подбор и сборка ПК",
                                style, posX, posY, outerW, outerH,
                                nullptr, nullptr, hInstance, nullptr);

    if (hwnd == nullptr)
    {
        FreeFonts();
        return 1;
    }

    g_hMain = hwnd;

    InitializeAppState();

    g_hSidebar = CreateWindowExW(0, L"BuildMateSidebar", L"",
                                 WS_CHILD | WS_VISIBLE,
                                 0, 0, 0, 0, hwnd, nullptr, hInstance, nullptr);

    g_hContent = CreateWindowExW(WS_EX_CONTROLPARENT, kContentClass, L"",
                                 WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
                                 0, 0, 0, 0, hwnd, nullptr, hInstance, nullptr);

    LayoutChildren(hwnd);
    RebuildContent();

    ShowWindow(hwnd, nCmdShow == 0 ? SW_SHOWDEFAULT : nCmdShow);
    UpdateWindow(hwnd);
    SetFocus(g_hContent);

    MSG msg;

    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        if (g_hModal != nullptr && IsWindow(g_hModal) && IsDialogMessageW(g_hModal, &msg))
        {
            continue;
        }

        if (g_hModal == nullptr && IsWindow(g_hMain) && IsDialogMessageW(g_hMain, &msg))
        {
            continue;
        }

        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    FreeFonts();
    return 0;
}
