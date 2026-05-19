#pragma once
#include "framework.h"
#include <string>

class CMainWindowSkinInstaller
{
public:
    static void EnsureInstalled();

private:
    static std::wstring GetTrafficMonitorDir();
    static bool EnsureDirectory(const std::wstring& path);
    static bool WriteTextFileIfMissing(const std::wstring& path, const char* content);
    static bool WriteBackgroundBmpIfMissing(const std::wstring& path, int width, int height, COLORREF top_color, COLORREF bottom_color);
};