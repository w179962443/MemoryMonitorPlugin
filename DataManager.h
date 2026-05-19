#pragma once
#include <string>

class CDataManager
{
private:
    CDataManager();
    ~CDataManager();

public:
    static CDataManager& Instance();

    void LoadConfig(const std::wstring& config_dir);
    void SaveConfig() const;

public:
    // Monitoring data
    double m_vscode_memory_mb{};        // VSCode memory usage (MB)
    double m_chrome_memory_mb{};        // Chrome memory usage (MB)
    int m_virtual_memory_percent{};     // Virtual memory usage (%)
    double m_virtual_memory_used_mb{};  // Used virtual memory (MB)
    double m_virtual_memory_total_mb{}; // Total virtual memory (MB)

    // Display strings
    std::wstring m_vscode_memory_str;
    std::wstring m_chrome_memory_str;
    std::wstring m_virtual_memory_str;

private:
    static CDataManager m_instance;
    std::wstring m_config_path;
};
