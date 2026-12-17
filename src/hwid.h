#pragma once
#include <string>
#include <vector>

struct HardwareInfo {
    std::wstring computerUuid;
    std::wstring manufacturer;
    std::wstring model;
    std::wstring biosManufacturer;
    std::wstring biosVersion;
    std::wstring biosDate;
    std::vector<std::wstring> disks;
    std::wstring error;
};

HardwareInfo ReadHardwareInfo();
std::wstring GenerateTestId();
std::wstring BuildReport(const HardwareInfo& info, const std::wstring& testId);
