# Pulse QuickLaunch

QuickLaunch 是一个独立的 Pulse Native Extension，目标是提供 10 个可配置快捷启动项。

## 当前第一版功能

- 10 个快捷方式槽位。
- 每项可设置显示名称和目标。
- 支持通过 Windows Shell 打开 EXE、URL、文件和文件夹。
- 在 Pulse「设置 → 扩展 → QuickLaunch」页面配置；控件由 Pulse 设置服务自动持久化。
- 每个槽位同时注册一个背景命令，可从 Pulse 的背景命令入口启动。
- 不修改 Pulse 主程序；插件独立安装、启用和禁用。

> 当前版本不支持 EXE 启动参数、独立工作目录、自定义图标和拖动排序。BAT/CMD/PS1 等脚本依赖 Windows 文件关联；PowerShell 脚本建议后续增加专用启动参数支持。

## GitHub Actions 云端构建

本仓库已包含 `.github/workflows/build.yml`。上传仓库后：

1. 推送到 `main` / `master` 会自动触发构建；也可以在 GitHub 仓库的 **Actions → Build Pulse QuickLaunch → Run workflow** 手动触发。
2. Actions 使用 Windows 2022、MSVC x64、Python 3.12 和随仓库提供的 Pulse Native SDK 1.0.62。
3. 自动编译 DLL、运行 SDK headless smoke test、生成 manifest、打包并验证 `.pulse-ext`。
4. 在本次 Actions 运行页面底部的 **Artifacts** 下载 `Pulse-QuickLaunch-<commit>`。
5. 在 Pulse 扩展商店选择本地安装包安装。

## 上传到 GitHub 前

`vendor/Pulse-NativeSDK-1.0.62-windows-x64.zip` 是你提供的官方 SDK 压缩包，工作流依赖它进行离线构建。SDK 的再分发许可需要遵守作者条款；如果尚未确认公开再分发许可，建议把仓库设为 **Private**，不要公开发布包含 SDK 的仓库。

## 兼容性

该项目针对 Pulse 1.0.62 / Native SDK Preview 3 / Windows x64。SDK 的设置页和命令服务用于本扩展；实际安装和交互仍需在你的 Pulse 1.0.62 中验收。GitHub Actions 的成功只证明编译、静态/无界面测试及安装包结构验证通过，不等于真实 Pulse GUI 中的完整交互已验收。

## 本地构建（可选）

先解压 `vendor/Pulse-NativeSDK-1.0.62-windows-x64.zip` 到项目根目录的 `_sdk`，然后在 Windows PowerShell 执行：

```powershell
.\build.ps1
```

