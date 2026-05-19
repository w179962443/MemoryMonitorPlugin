#pragma once
#include "PluginInterface.h"
#include "MemoryItems.h"

class CMemoryMonitorPlugin : public ITMPlugin
{
private:
    CMemoryMonitorPlugin();

public:
    static CMemoryMonitorPlugin& Instance();

    virtual IPluginItem* GetItem(int index) override;
    virtual void DataRequired() override;
    virtual const wchar_t* GetInfo(PluginInfoIndex index) override;
    virtual void OnExtenedInfo(ExtendedInfoIndex index, const wchar_t* data) override;
    virtual void OnInitialize(ITrafficMonitor* pApp) override;

private:
    CVSCodeMemoryItem m_vscode_item;
    CChromeMemoryItem m_chrome_item;
    CVirtualMemoryItem m_virtual_memory_item;
    ITrafficMonitor* m_app{};

    static CMemoryMonitorPlugin m_instance;
};

#ifdef __cplusplus
extern "C" {
#endif
    __declspec(dllexport) ITMPlugin* TMPluginGetInstance();
#ifdef __cplusplus
}
#endif
