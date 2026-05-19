#include "pch.h"
#include "MainWindowSkinInstaller.h"

#include <cstring>
#include <vector>

namespace
{
    constexpr wchar_t SKIN_FOLDER_NAME[] = L"MemoryMonitor";

    const char MAIN_WINDOW_SKIN_XML[] =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?>\r\n"
        "<root>\r\n"
        "  <skin>\r\n"
        "    <text_color>16777215</text_color>\r\n"
        "    <specify_each_item_color>0</specify_each_item_color>\r\n"
        "    <skin_author>MemoryMonitorPlugin</skin_author>\r\n"
        "    <font name=\"Microsoft YaHei\" size=\"9\" style=\"0\"/>\r\n"
        "    <display_text>\r\n"
        "      <up>&#x4E0A;&#x4F20;: </up>\r\n"
        "      <down>&#x4E0B;&#x8F7D;: </down>\r\n"
        "      <cpu>CPU: </cpu>\r\n"
        "      <memory>&#x5185;&#x5B58;: </memory>\r\n"
        "      <vscode_memory>VSCode: </vscode_memory>\r\n"
        "      <chrome_memory>Chrome: </chrome_memory>\r\n"
        "      <virtual_memory>&#x865A;&#x62DF;&#x5185;&#x5B58;: </virtual_memory>\r\n"
        "    </display_text>\r\n"
        "  </skin>\r\n"
        "  <plugin_map>\r\n"
        "    <vscode_memory>mMpVscMem1</vscode_memory>\r\n"
        "    <chrome_memory>mMpChrMem1</chrome_memory>\r\n"
        "    <virtual_memory>mMpVirMem1</virtual_memory>\r\n"
        "  </plugin_map>\r\n"
        "  <layout text_height=\"20\" no_label=\"0\">\r\n"
        "    <layout_l width=\"320\" height=\"132\">\r\n"
        "      <up x=\"12\" y=\"8\" width=\"145\" align=\"3\" show=\"1\"/>\r\n"
        "      <down x=\"163\" y=\"8\" width=\"145\" align=\"3\" show=\"1\"/>\r\n"
        "      <cpu x=\"12\" y=\"32\" width=\"145\" align=\"3\" show=\"1\"/>\r\n"
        "      <memory x=\"163\" y=\"32\" width=\"145\" align=\"3\" show=\"1\"/>\r\n"
        "      <vscode_memory x=\"12\" y=\"60\" width=\"296\" align=\"3\" show=\"1\"/>\r\n"
        "      <chrome_memory x=\"12\" y=\"84\" width=\"296\" align=\"3\" show=\"1\"/>\r\n"
        "      <virtual_memory x=\"12\" y=\"108\" width=\"296\" align=\"3\" show=\"1\"/>\r\n"
        "    </layout_l>\r\n"
        "    <layout_s width=\"320\" height=\"78\">\r\n"
        "      <vscode_memory x=\"12\" y=\"8\" width=\"296\" align=\"3\" show=\"1\"/>\r\n"
        "      <chrome_memory x=\"12\" y=\"30\" width=\"296\" align=\"3\" show=\"1\"/>\r\n"
        "      <virtual_memory x=\"12\" y=\"52\" width=\"296\" align=\"3\" show=\"1\"/>\r\n"
        "    </layout_s>\r\n"
        "  </layout>\r\n"
        "  <preview width=\"340\" height=\"222\">\r\n"
        "    <l x=\"10\" y=\"10\"/>\r\n"
        "    <s x=\"10\" y=\"152\"/>\r\n"
        "  </preview>\r\n"
        "</root>\r\n";

    std::wstring CombinePath(const std::wstring& dir, const std::wstring& name)
    {
        if (dir.empty())
            return name;
        wchar_t last_char = dir.back();
        if (last_char == L'\\' || last_char == L'/')
            return dir + name;
        return dir + L"\\" + name;
    }
}

void CMainWindowSkinInstaller::EnsureInstalled()
{
    std::wstring app_dir = GetTrafficMonitorDir();
    if (app_dir.empty())
        return;

    std::wstring skins_dir = CombinePath(app_dir, L"skins");
    std::wstring skin_dir = CombinePath(skins_dir, SKIN_FOLDER_NAME);
    if (!EnsureDirectory(skins_dir) || !EnsureDirectory(skin_dir))
        return;

    WriteTextFileIfMissing(CombinePath(skin_dir, L"skin.xml"), MAIN_WINDOW_SKIN_XML);
    WriteBackgroundBmpIfMissing(CombinePath(skin_dir, L"background.bmp"), 320, 78, RGB(42, 48, 56), RGB(28, 33, 40));
    WriteBackgroundBmpIfMissing(CombinePath(skin_dir, L"background_l.bmp"), 320, 132, RGB(42, 48, 56), RGB(28, 33, 40));
}

std::wstring CMainWindowSkinInstaller::GetTrafficMonitorDir()
{
    wchar_t module_path[MAX_PATH]{};
    DWORD length = GetModuleFileNameW(nullptr, module_path, MAX_PATH);
    if (length == 0 || length >= MAX_PATH)
        return std::wstring();

    std::wstring path(module_path, length);
    size_t pos = path.find_last_of(L"\\/");
    if (pos == std::wstring::npos)
        return std::wstring();
    return path.substr(0, pos);
}

bool CMainWindowSkinInstaller::EnsureDirectory(const std::wstring& path)
{
    DWORD attributes = GetFileAttributesW(path.c_str());
    if (attributes != INVALID_FILE_ATTRIBUTES)
        return (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0;

    if (CreateDirectoryW(path.c_str(), nullptr))
        return true;
    return GetLastError() == ERROR_ALREADY_EXISTS;
}

bool CMainWindowSkinInstaller::WriteTextFileIfMissing(const std::wstring& path, const char* content)
{
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return GetLastError() == ERROR_FILE_EXISTS;

    DWORD bytes_written{};
    DWORD bytes_to_write = static_cast<DWORD>(std::strlen(content));
    BOOL succeeded = WriteFile(file, content, bytes_to_write, &bytes_written, nullptr);
    CloseHandle(file);
    return succeeded && bytes_written == bytes_to_write;
}

bool CMainWindowSkinInstaller::WriteBackgroundBmpIfMissing(const std::wstring& path, int width, int height, COLORREF top_color, COLORREF bottom_color)
{
    const int bytes_per_pixel = 3;
    int row_stride = ((width * bytes_per_pixel + 3) / 4) * 4;
    DWORD pixel_data_size = static_cast<DWORD>(row_stride * height);
    DWORD file_size = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + pixel_data_size;

    BITMAPFILEHEADER file_header{};
    file_header.bfType = 0x4D42;
    file_header.bfSize = file_size;
    file_header.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);

    BITMAPINFOHEADER info_header{};
    info_header.biSize = sizeof(BITMAPINFOHEADER);
    info_header.biWidth = width;
    info_header.biHeight = height;
    info_header.biPlanes = 1;
    info_header.biBitCount = 24;
    info_header.biCompression = BI_RGB;
    info_header.biSizeImage = pixel_data_size;

    std::vector<BYTE> buffer(file_size);
    BYTE* cursor = buffer.data();
    std::memcpy(cursor, &file_header, sizeof(file_header));
    cursor += sizeof(file_header);
    std::memcpy(cursor, &info_header, sizeof(info_header));
    cursor += sizeof(info_header);

    BYTE top_r = GetRValue(top_color);
    BYTE top_g = GetGValue(top_color);
    BYTE top_b = GetBValue(top_color);
    BYTE bottom_r = GetRValue(bottom_color);
    BYTE bottom_g = GetGValue(bottom_color);
    BYTE bottom_b = GetBValue(bottom_color);

    for (int y = height - 1; y >= 0; --y)
    {
        int visual_y = height - 1 - y;
        int denominator = (height > 1) ? (height - 1) : 1;
        BYTE r = static_cast<BYTE>((top_r * (denominator - visual_y) + bottom_r * visual_y) / denominator);
        BYTE g = static_cast<BYTE>((top_g * (denominator - visual_y) + bottom_g * visual_y) / denominator);
        BYTE b = static_cast<BYTE>((top_b * (denominator - visual_y) + bottom_b * visual_y) / denominator);

        BYTE* row = cursor + y * row_stride;
        for (int x = 0; x < width; ++x)
        {
            bool border = x == 0 || x == width - 1 || visual_y == 0 || visual_y == height - 1;
            row[x * bytes_per_pixel] = border ? 76 : b;
            row[x * bytes_per_pixel + 1] = border ? 86 : g;
            row[x * bytes_per_pixel + 2] = border ? 98 : r;
        }
    }

    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return GetLastError() == ERROR_FILE_EXISTS;

    DWORD bytes_written{};
    BOOL succeeded = WriteFile(file, buffer.data(), static_cast<DWORD>(buffer.size()), &bytes_written, nullptr);
    CloseHandle(file);
    return succeeded && bytes_written == static_cast<DWORD>(buffer.size());
}