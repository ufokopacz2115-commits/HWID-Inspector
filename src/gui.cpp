#include "gui.h"
#include <Windows.h>
#include <commdlg.h>
#include <string>

namespace {
constexpr int ID_REFRESH = 1001;
constexpr int ID_GENERATE = 1002;
constexpr int ID_EXPORT = 1003;
constexpr int ID_INFO = 1004;

HWND g_window{}, g_info{}, g_test{}, g_status{};
HardwareInfo g_hardware;
std::wstring g_testId = L"(brak — wygeneruj ID testowe)";

void SetText(HWND control, const std::wstring& value) {
    SetWindowTextW(control, value.c_str());
}
void Refresh() {
    g_hardware = ReadHardwareInfo();
    std::wstring text =
        L"INFORMACJE O SYSTEMIE\n\n"
        L"UUID komputera:\n" + (g_hardware.computerUuid.empty() ? L"Nieudostępniony" : g_hardware.computerUuid) +
        L"\n\nProducent: " + g_hardware.manufacturer +
        L"\nModel: " + g_hardware.model +
        L"\n\nBIOS\nProducent: " + g_hardware.biosManufacturer +
        L"\nWersja: " + g_hardware.biosVersion +
        L"\nData: " + g_hardware.biosDate +
        L"\n\nDYSKI (bez numerów seryjnych)\n";
    if (g_hardware.disks.empty()) text += L"Brak danych dysków.\n";
    for (const auto& d : g_hardware.disks) text += L"• " + d + L"\n";
    if (!g_hardware.error.empty()) text += L"\nBŁĄD: " + g_hardware.error;
    SetText(g_info, text);
    SetText(g_status, L"Gotowe. Odczyt zakończony.");
}
void ExportReport() {
    OPENFILENAMEW ofn{};
    wchar_t path[MAX_PATH] = L"hwid_report.txt";
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_window;
    ofn.lpstrFilter = L"Pliki tekstowe (*.txt)\0*.txt\0Wszystkie pliki (*.*)\0*.*\0";
    ofn.lpstrFile = path;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
    ofn.lpstrDefExt = L"txt";
    if (!GetSaveFileNameW(&ofn)) return;
    std::wstring report = BuildReport(g_hardware, g_testId);
    HANDLE file = CreateFileW(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        SetText(g_status, L"Nie udało się zapisać raportu.");
        return;
    }
    int bytes = WideCharToMultiByte(CP_UTF8, 0, report.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string utf8(bytes > 0 ? bytes : 0, '\0');
    if (bytes > 0) {
        WideCharToMultiByte(CP_UTF8, 0, report.c_str(), -1, utf8.data(), bytes, nullptr, nullptr);
        utf8.pop_back(); // usuń końcowy znak NUL z pliku
    }
    DWORD written = 0;
    WriteFile(file, utf8.data(), static_cast<DWORD>(utf8.size()), &written, nullptr);
    CloseHandle(file);
    SetText(g_status, L"Raport zapisany.");
}
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        HFONT font = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
        auto make = [&](DWORD style, const wchar_t* cls, const wchar_t* title,
                        int x, int y, int w, int h, int id) {
            HWND c = CreateWindowExW(0, cls, title, WS_CHILD | WS_VISIBLE | style,
                x, y, w, h, hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                GetModuleHandleW(nullptr), nullptr);
            SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
            return c;
        };
        make(BS_PUSHBUTTON, L"BUTTON", L"Odśwież odczyt", 18, 18, 140, 30, ID_REFRESH);
        make(BS_PUSHBUTTON, L"BUTTON", L"Generuj test ID", 168, 18, 140, 30, ID_GENERATE);
        make(BS_PUSHBUTTON, L"BUTTON", L"Eksportuj raport", 318, 18, 140, 30, ID_EXPORT);
        g_test = make(SS_LEFT, L"STATIC", g_testId.c_str(), 18, 60, 440, 24, 0);
        g_info = make(ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL,
            L"EDIT", L"Ładowanie...", 18, 92, 640, 350, ID_INFO);
        g_status = make(SS_LEFT, L"STATIC", L"Inicjalizacja...", 18, 452, 640, 24, 0);
        Refresh();
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_REFRESH: Refresh(); return 0;
        case ID_GENERATE:
            g_testId = GenerateTestId();
            SetText(g_test, L"Fikcyjne ID testowe: " + g_testId);
            SetText(g_status, L"Wygenerowano lokalny identyfikator symulacyjny. System nie został zmieniony.");
            return 0;
        case ID_EXPORT: ExportReport(); return 0;
        }
        break;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}
}

void RunGui(HINSTANCE instance, int show) {
    const wchar_t CLASS_NAME[] = L"HWIDInspectorWindow";
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = instance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    RegisterClassW(&wc);

    g_window = CreateWindowExW(0, CLASS_NAME, L"HWID Inspector & Simulator",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 700, 540,
        nullptr, nullptr, instance, nullptr);
    if (!g_window) return;
    ShowWindow(g_window, show);
    UpdateWindow(g_window);
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}
