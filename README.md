# MemoryMonitorPlugin 使用说明

`MemoryMonitorPlugin` 是 TrafficMonitor 的内存监控插件，用于在 TrafficMonitor 中显示 VSCode、Chrome 以及系统虚拟内存的占用情况。

## 功能介绍

插件提供 3 个显示项目：

| 显示项目   | 说明                                                                              |
| ---------- | --------------------------------------------------------------------------------- |
| VSCode内存 | 统计所有 `Code.exe` 进程的内存占用总和。                                          |
| Chrome内存 | 统计所有 `chrome.exe` 进程的内存占用总和。                                        |
| 虚拟内存   | 显示系统提交内存使用率和已用/总量，也就是任务管理器“性能 -> 内存”中的“提交”口径。 |

VSCode 和 Chrome 使用 Windows 进程快照 API 遍历进程，并累加 `PROCESS_MEMORY_COUNTERS_EX::PrivateUsage`。这个数值更接近任务管理器“详细信息”页中的“提交大小”，不一定等同于任务管理器“进程”页默认显示的“内存”列。

虚拟内存使用 `GlobalMemoryStatusEx` 获取 `ullTotalPageFile` 和 `ullAvailPageFile`，显示格式类似：

```text
45% (12.3/27.5 GB)
```

插件项目可以显示在任务栏窗口中，也可以显示在主窗口中。任务栏窗口通过显示项目勾选控制；主窗口则依赖当前皮肤布局。从插件 `1.1` 开始，插件加载时会自动创建 `MemoryMonitor` 主窗口皮肤，用于显示这 3 个插件项目。

## 编译方法

### 环境要求

- Windows
- Visual Studio 或 MSBuild
- Windows SDK
- 不需要安装 MFC 组件，本插件是普通 Win32 DLL

插件工程会自动选择本机可用的 C++ 工具集：优先使用 `v145`，如果不存在则使用 `v143`。

### 编译命令

在仓库根目录执行：

```powershell
& "C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" MemoryMonitorPlugin\MemoryMonitorPlugin.vcxproj /p:Configuration="Release (lite)" /p:Platform=x64
```

如果你的 MSBuild 路径不同，可以改成实际安装路径，或者在 Developer PowerShell 中直接执行：

```powershell
MSBuild.exe MemoryMonitorPlugin\MemoryMonitorPlugin.vcxproj /p:Configuration="Release (lite)" /p:Platform=x64
```

不要手动指定 `/p:PlatformToolset=v143`，否则在只安装新版本 Visual Studio 的环境中可能会因为找不到旧工具集而编译失败。

### 编译输出

`Release (lite)|x64` 的输出 DLL 位于：

```text
MemoryMonitorPlugin\Bin\x64\Release (lite)\plugins\MemoryMonitorPlugin.dll
```

成功编译时应看到类似结果：

```text
已成功生成。
0 个警告
0 个错误
```

## 使用方法

### 部署插件

1. 找到实际运行的 `TrafficMonitor.exe` 所在目录。
2. 在该目录下创建或打开 `plugins` 文件夹。
3. 将编译得到的 `MemoryMonitorPlugin.dll` 复制到 `plugins` 文件夹中。
4. 完全退出并重新启动 TrafficMonitor。
5. 打开“更多功能 -> 插件管理”。
6. 确认 `MemoryMonitorPlugin.dll` 状态为加载成功。

### 在任务栏窗口显示

1. 打开 TrafficMonitor 的显示项目设置。
2. 勾选以下项目：
   - `VSCode内存`
   - `Chrome内存`
   - `虚拟内存`
3. 应用设置后，这些项目会显示在任务栏窗口中。

其中 `虚拟内存` 项目支持任务栏资源占用图。

### 在主窗口显示

主窗口显示插件项目需要使用包含插件布局节点的皮肤。插件加载后会自动在 `TrafficMonitor.exe` 同级目录创建：

```text
skins\MemoryMonitor\skin.xml
skins\MemoryMonitor\background.bmp
skins\MemoryMonitor\background_l.bmp
```

使用步骤：

1. 确保插件已经加载成功。
2. 完全退出并重新启动 TrafficMonitor，让程序重新扫描皮肤目录。
3. 打开“选项设置 -> 主窗口设置 -> 更换皮肤”。
4. 选择 `MemoryMonitor` 皮肤。
5. 应用设置后，主窗口即可显示 VSCode、Chrome 和虚拟内存占用。

如果没有看到 `MemoryMonitor` 皮肤，请确认 `TrafficMonitor.exe` 所在目录是否允许写入 `skins` 子目录。没有写权限时，插件无法自动创建主窗口皮肤。

## 验证建议

- 关闭 VSCode 后，`VSCode内存` 应显示 `N/A` 或降为无占用。
- 打开 VSCode 后，`VSCode内存` 应显示 MB 或 GB 数值。
- Chrome 的验证方式相同。
- `虚拟内存` 应始终显示系统提交量使用情况。
- 对比数值时，VSCode/Chrome 更适合和任务管理器“详细信息”页的“提交大小”列对比。

## 已知限制

- 当前 VSCode 只统计进程名为 `Code.exe` 的进程。
- 当前 Chrome 只统计进程名为 `chrome.exe` 的进程。
- 暂不支持在插件选项中自定义进程名。
- 主窗口显示依赖皮肤布局，任务栏窗口中勾选项目不会自动改变主窗口皮肤。
