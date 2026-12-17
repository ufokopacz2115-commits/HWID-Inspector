#include "hwid.h"
#include <Windows.h>
#include <Wbemidl.h>
#include <comdef.h>
#include <sstream>
#include <iomanip>
#include <random>

#pragma comment(lib, "wbemuuid.lib")

namespace {
class ComInit {
public:
    HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    ~ComInit() { if (SUCCEEDED(hr)) CoUninitialize(); }
};

std::wstring GetProp(IWbemClassObject* obj, const wchar_t* name) {
    VARIANT value;
    VariantInit(&value);
    std::wstring result;
    if (SUCCEEDED(obj->Get(name, 0, &value, nullptr, nullptr))) {
        if (value.vt == VT_BSTR && value.bstrVal) result = value.bstrVal;
        else if (value.vt == (VT_BSTR | VT_BYREF) && value.pbstrVal && *value.pbstrVal)
            result = *value.pbstrVal;
    }
    VariantClear(&value);
    return result;
}

std::vector<IWbemClassObject*> Query(IWbemServices* services, const wchar_t* query) {
    std::vector<IWbemClassObject*> rows;
    IEnumWbemClassObject* enumerator = nullptr;
    HRESULT hr = services->ExecQuery(
        _bstr_t(L"WQL"), _bstr_t(query),
        WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
        nullptr, &enumerator);
    if (FAILED(hr) || !enumerator) return rows;

    IWbemClassObject* object = nullptr;
    ULONG returned = 0;
    while (enumerator->Next(WBEM_INFINITE, 1, &object, &returned) == S_OK && returned) {
        rows.push_back(object);
        object = nullptr;
    }
    enumerator->Release();
    return rows;
}
}

HardwareInfo ReadHardwareInfo() {
    HardwareInfo info;
    ComInit com;
    if (FAILED(com.hr) && com.hr != RPC_E_CHANGED_MODE) {
        info.error = L"Nie udało się zainicjalizować COM.";
        return info;
    }

    HRESULT hr = CoInitializeSecurity(nullptr, -1, nullptr, nullptr,
        RPC_C_AUTHN_LEVEL_DEFAULT, RPC_C_IMP_LEVEL_IMPERSONATE,
        nullptr, EOAC_NONE, nullptr);
    (void)hr; // Może zwrócić RPC_E_TOO_LATE, jeśli zabezpieczenia ustawiono wcześniej.

    IWbemLocator* locator = nullptr;
    hr = CoCreateInstance(CLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER,
        IID_IWbemLocator, reinterpret_cast<void**>(&locator));
    if (FAILED(hr) || !locator) {
        info.error = L"Nie można utworzyć połączenia WMI.";
        return info;
    }

    IWbemServices* services = nullptr;
    hr = locator->ConnectServer(_bstr_t(L"ROOT\\CIMV2"), nullptr, nullptr, nullptr,
        0, nullptr, nullptr, &services);
    locator->Release();
    if (FAILED(hr) || !services) {
        info.error = L"Nie można połączyć się z przestrzenią WMI ROOT\\CIMV2.";
        return info;
    }

    CoSetProxyBlanket(services, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr,
        RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);

    auto cs = Query(services, L"SELECT Manufacturer, Model FROM Win32_ComputerSystem");
    if (!cs.empty()) {
        info.manufacturer = GetProp(cs[0], L"Manufacturer");
        info.model = GetProp(cs[0], L"Model");
    }
    for (auto* p : cs) p->Release();

    auto product = Query(services, L"SELECT UUID FROM Win32_ComputerSystemProduct");
    if (!product.empty()) info.computerUuid = GetProp(product[0], L"UUID");
    for (auto* p : product) p->Release();

    auto bios = Query(services, L"SELECT Manufacturer, SMBIOSBIOSVersion, ReleaseDate FROM Win32_BIOS");
    if (!bios.empty()) {
        info.biosManufacturer = GetProp(bios[0], L"Manufacturer");
        info.biosVersion = GetProp(bios[0], L"SMBIOSBIOSVersion");
        info.biosDate = GetProp(bios[0], L"ReleaseDate");
    }
    for (auto* p : bios) p->Release();

    // Celowo pomijamy numery seryjne dysków.
    auto disks = Query(services, L"SELECT Model, Size FROM Win32_DiskDrive");
    for (auto* disk : disks) {
        std::wstring model = GetProp(disk, L"Model");
        std::wstring size = GetProp(disk, L"Size");
        info.disks.push_back(model + (size.empty() ? L"" : L" — " + size + L" bytes"));
        disk->Release();
    }

    services->Release();
    return info;
}

std::wstring GenerateTestId() {
    static constexpr wchar_t alphabet[] = L"0123456789ABCDEF";
    std::random_device rd;
    std::mt19937_64 rng(rd());
    std::uniform_int_distribution<int> dist(0, 15);
    std::wstring id = L"TEST-";
    for (int i = 0; i < 4; ++i) {
        if (i) id += L'-';
        for (int j = 0; j < 4; ++j) id += alphabet[dist(rng)];
    }
    return id;
}

std::wstring BuildReport(const HardwareInfo& i, const std::wstring& testId) {
    std::wostringstream out;
    out << L"HWID Inspector & Simulator\n"
        << L"==========================\n"
        << L"Tryb: tylko odczyt / symulacja\n\n"
        << L"UUID komputera: " << i.computerUuid << L"\n"
        << L"Producent: " << i.manufacturer << L"\n"
        << L"Model: " << i.model << L"\n"
        << L"Producent BIOS: " << i.biosManufacturer << L"\n"
        << L"Wersja BIOS: " << i.biosVersion << L"\n"
        << L"Data BIOS: " << i.biosDate << L"\n\n"
        << L"Dyski:\n";
    for (const auto& d : i.disks) out << L" - " << d << L"\n";
    out << L"\nTestowe ID (fikcyjne): " << testId << L"\n"
        << L"\nProgram nie modyfikuje HWID ani zabezpieczeń antycheat.\n";
    if (!i.error.empty()) out << L"\nBłąd: " << i.error << L"\n";
    return out.str();
}
