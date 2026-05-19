#include "pch.h"
#include "MemoryItems.h"
#include "DataManager.h"

///////////////////////////////////////////////////////////////////////////////
// VSCode Memory Item
///////////////////////////////////////////////////////////////////////////////
const wchar_t* CVSCodeMemoryItem::GetItemName() const
{
    return L"VSCode\u5185\u5b58";   // "VSCode内存"
}

const wchar_t* CVSCodeMemoryItem::GetItemId() const
{
    return L"mMpVscMem1";
}

const wchar_t* CVSCodeMemoryItem::GetItemLableText() const
{
    return L"VSCode";
}

const wchar_t* CVSCodeMemoryItem::GetItemValueText() const
{
    return CDataManager::Instance().m_vscode_memory_str.c_str();
}

const wchar_t* CVSCodeMemoryItem::GetItemValueSampleText() const
{
    return L"8888.8 MB";
}

///////////////////////////////////////////////////////////////////////////////
// Chrome Memory Item
///////////////////////////////////////////////////////////////////////////////
const wchar_t* CChromeMemoryItem::GetItemName() const
{
    return L"Chrome\u5185\u5b58";   // "Chrome内存"
}

const wchar_t* CChromeMemoryItem::GetItemId() const
{
    return L"mMpChrMem1";
}

const wchar_t* CChromeMemoryItem::GetItemLableText() const
{
    return L"Chrome";
}

const wchar_t* CChromeMemoryItem::GetItemValueText() const
{
    return CDataManager::Instance().m_chrome_memory_str.c_str();
}

const wchar_t* CChromeMemoryItem::GetItemValueSampleText() const
{
    return L"8888.8 MB";
}

///////////////////////////////////////////////////////////////////////////////
// Virtual Memory Item
///////////////////////////////////////////////////////////////////////////////
const wchar_t* CVirtualMemoryItem::GetItemName() const
{
    return L"\u865a\u62df\u5185\u5b58";   // "虚拟内存"
}

const wchar_t* CVirtualMemoryItem::GetItemId() const
{
    return L"mMpVirMem1";
}

const wchar_t* CVirtualMemoryItem::GetItemLableText() const
{
    return L"\u865a\u62df\u5185\u5b58";   // "虚拟内存"
}

const wchar_t* CVirtualMemoryItem::GetItemValueText() const
{
    return CDataManager::Instance().m_virtual_memory_str.c_str();
}

const wchar_t* CVirtualMemoryItem::GetItemValueSampleText() const
{
    return L"88% (88888/88888 MB)";
}

float CVirtualMemoryItem::GetResourceUsageGraphValue() const
{
    return static_cast<float>(CDataManager::Instance().m_virtual_memory_percent) / 100.0f;
}
