#pragma once
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>

#pragma comment(lib, "Psapi.lib")

class CProcessMemoryHelper
{
public:
    // Return the sum of private committed bytes for all processes with the given name, in MB.
    static double GetProcessMemoryMB(const wchar_t* processName)
    {
        SIZE_T totalMemory = 0;
        HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (hSnapshot == INVALID_HANDLE_VALUE)
            return 0.0;

        PROCESSENTRY32W pe32;
        pe32.dwSize = sizeof(PROCESSENTRY32W);
        if (Process32FirstW(hSnapshot, &pe32))
        {
            do
            {
                if (_wcsicmp(pe32.szExeFile, processName) == 0)
                {
                    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pe32.th32ProcessID);
                    if (hProcess != NULL)
                    {
                        PROCESS_MEMORY_COUNTERS_EX pmc;
                        pmc.cb = sizeof(pmc);
                        if (GetProcessMemoryInfo(hProcess, (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc)))
                        {
                            totalMemory += pmc.PrivateUsage;
                        }
                        CloseHandle(hProcess);
                    }
                }
            } while (Process32NextW(hSnapshot, &pe32));
        }
        CloseHandle(hSnapshot);
        return static_cast<double>(totalMemory) / (1024.0 * 1024.0);
    }
};

class CVirtualMemoryHelper
{
public:
    // Return virtual memory (page file) usage percentage.
    static int GetVirtualMemoryUsagePercent()
    {
        MEMORYSTATUSEX statex;
        statex.dwLength = sizeof(statex);
        if (GlobalMemoryStatusEx(&statex))
        {
            if (statex.ullTotalPageFile == 0)
                return 0;
            ULONGLONG usedPageFile = statex.ullTotalPageFile - statex.ullAvailPageFile;
            return static_cast<int>(usedPageFile * 100 / statex.ullTotalPageFile);
        }
        return 0;
    }

    // Return used virtual memory in MB.
    static double GetVirtualMemoryUsedMB()
    {
        MEMORYSTATUSEX statex;
        statex.dwLength = sizeof(statex);
        if (GlobalMemoryStatusEx(&statex))
        {
            ULONGLONG usedPageFile = statex.ullTotalPageFile - statex.ullAvailPageFile;
            return static_cast<double>(usedPageFile) / (1024.0 * 1024.0);
        }
        return 0.0;
    }

    // Return total virtual memory in MB.
    static double GetVirtualMemoryTotalMB()
    {
        MEMORYSTATUSEX statex;
        statex.dwLength = sizeof(statex);
        if (GlobalMemoryStatusEx(&statex))
        {
            return static_cast<double>(statex.ullTotalPageFile) / (1024.0 * 1024.0);
        }
        return 0.0;
    }
};
