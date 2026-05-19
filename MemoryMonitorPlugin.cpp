#include "pch.h"
#include "MemoryMonitorPlugin.h"
#include "DataManager.h"
#include "MainWindowSkinInstaller.h"
#include "MemoryHelper.h"
#include <cstdio>

CMemoryMonitorPlugin CMemoryMonitorPlugin::m_instance;

CMemoryMonitorPlugin::CMemoryMonitorPlugin()
{
}

CMemoryMonitorPlugin& CMemoryMonitorPlugin::Instance()
{
    return m_instance;
}

IPluginItem* CMemoryMonitorPlugin::GetItem(int index)
{
    switch (index)
    {
    case 0: return &m_vscode_item;
    case 1: return &m_chrome_item;
    case 2: return &m_virtual_memory_item;
    default: break;
    }
    return nullptr;
}

void CMemoryMonitorPlugin::DataRequired()
{
    auto& data = CDataManager::Instance();
    wchar_t buff[128];

    // Collect VSCode (Code.exe) memory usage.
    data.m_vscode_memory_mb = CProcessMemoryHelper::GetProcessMemoryMB(L"Code.exe");
    if (data.m_vscode_memory_mb < 0.1)
    {
        data.m_vscode_memory_str = L"N/A";
    }
    else if (data.m_vscode_memory_mb >= 1024.0)
    {
        swprintf_s(buff, L"%.2f GB", data.m_vscode_memory_mb / 1024.0);
        data.m_vscode_memory_str = buff;
    }
    else
    {
        swprintf_s(buff, L"%.1f MB", data.m_vscode_memory_mb);
        data.m_vscode_memory_str = buff;
    }

    // Collect Chrome (chrome.exe) memory usage.
    data.m_chrome_memory_mb = CProcessMemoryHelper::GetProcessMemoryMB(L"chrome.exe");
    if (data.m_chrome_memory_mb < 0.1)
    {
        data.m_chrome_memory_str = L"N/A";
    }
    else if (data.m_chrome_memory_mb >= 1024.0)
    {
        swprintf_s(buff, L"%.2f GB", data.m_chrome_memory_mb / 1024.0);
        data.m_chrome_memory_str = buff;
    }
    else
    {
        swprintf_s(buff, L"%.1f MB", data.m_chrome_memory_mb);
        data.m_chrome_memory_str = buff;
    }

    // Collect virtual memory usage.
    data.m_virtual_memory_percent = CVirtualMemoryHelper::GetVirtualMemoryUsagePercent();
    data.m_virtual_memory_used_mb = CVirtualMemoryHelper::GetVirtualMemoryUsedMB();
    data.m_virtual_memory_total_mb = CVirtualMemoryHelper::GetVirtualMemoryTotalMB();

    int used_display = static_cast<int>(data.m_virtual_memory_used_mb);
    int total_display = static_cast<int>(data.m_virtual_memory_total_mb);

    if (data.m_virtual_memory_total_mb >= 1024.0)
    {
        swprintf_s(buff, L"%d%% (%.1f/%.1f GB)",
            data.m_virtual_memory_percent,
            data.m_virtual_memory_used_mb / 1024.0,
            data.m_virtual_memory_total_mb / 1024.0);
    }
    else
    {
        swprintf_s(buff, L"%d%% (%d/%d MB)",
            data.m_virtual_memory_percent,
            used_display,
            total_display);
    }
    data.m_virtual_memory_str = buff;
}

const wchar_t* CMemoryMonitorPlugin::GetInfo(PluginInfoIndex index)
{
    switch (index)
    {
    case TMI_NAME:
        return L"\u5185\u5b58\u76d1\u63a7\u63d2\u4ef6";
    case TMI_DESCRIPTION:
        return L"\u76d1\u63a7VSCode\u3001Chrome\u5185\u5b58\u5360\u7528\u53ca\u865a\u62df\u5185\u5b58\u4f7f\u7528\u60c5\u51b5";
    case TMI_AUTHOR:
        return L"TrafficMonitor Plugin";
    case TMI_COPYRIGHT:
        return L"Copyright (C) 2026";
    case TMI_VERSION:
        return L"1.1";
    case TMI_URL:
        return L"";
    default:
        break;
    }
    return L"";
}

void CMemoryMonitorPlugin::OnExtenedInfo(ExtendedInfoIndex index, const wchar_t* data)
{
    switch (index)
    {
    case ITMPlugin::EI_CONFIG_DIR:
        CDataManager::Instance().LoadConfig(std::wstring(data));
        break;
    default:
        break;
    }
}

void CMemoryMonitorPlugin::OnInitialize(ITrafficMonitor* pApp)
{
    m_app = pApp;
    CMainWindowSkinInstaller::EnsureInstalled();
}

ITMPlugin* TMPluginGetInstance()
{
    return &CMemoryMonitorPlugin::Instance();
}
