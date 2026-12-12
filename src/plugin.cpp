#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>

#include <pulse/app.hpp>
#include <pulse/kit.hpp>

#include <array>
#include <string>
#include <utility>
#include <vector>

using namespace pulse::sdk;

namespace {
std::wstring Utf8ToWide(const std::string& value) {
    if (value.empty()) return {};
    const int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
        value.data(), static_cast<int>(value.size()), nullptr, 0);
    if (count <= 0) return {};
    std::wstring result(static_cast<size_t>(count), L'\0');
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.data(),
        static_cast<int>(value.size()), result.data(), count)) return {};
    return result;
}

class QuickLaunch final : public App {
public:
    using App::App;

    LocalText Name() const override {
        return Tr("快捷启动", "快捷啟動", "QuickLaunch");
    }

    PulseStatus OnStart() override {
        for (size_t i = 0; i < kSlots; ++i) {
            const auto id = CommandId(i);
            const auto title = Tr(
                "启动快捷方式 " + TwoDigits(i + 1),
                "啟動快捷方式 " + TwoDigits(i + 1),
                "Launch shortcut " + TwoDigits(i + 1));
            // Keep the command registered for SDK interoperability, but hidden from
            // the generic file context menu. The settings page remains the fallback
            // entry point until Pulse exposes a public custom-toolbar container.
            const auto commandStatus = Command(id, title)
                .Icon("default")
                .Background()
                .Hidden()
                .Run([this, i](const Selection&) { Launch(i); });
            if (commandStatus != PULSE_OK) return commandStatus;

            const auto settingsStatus = OnSettingsCommand(SettingsCommandId(i), [this, i] { Launch(i); });
            if (settingsStatus != PULSE_OK) return settingsStatus;
        }

        std::vector<std::pair<std::string, std::string>> keys;
        keys.reserve(kSlots * 2);
        for (size_t i = 0; i < kSlots; ++i) {
            keys.emplace_back(NameKey(i), "");
            keys.emplace_back(TargetKey(i), "");
        }
        const auto pageStatus = SettingsPage({
            Name(),
            [this] { return SettingsTree(); },
            std::move(keys),
            {}
        });
        return pageStatus;
    }

private:
    static constexpr size_t kSlots = 10;

    static std::string TwoDigits(size_t value) {
        return value < 10 ? "0" + std::to_string(value) : std::to_string(value);
    }
    static std::string NameKey(size_t i) { return "name" + TwoDigits(i + 1); }
    static std::string TargetKey(size_t i) { return "target" + TwoDigits(i + 1); }
    static std::string CommandId(size_t i) { return "launch-" + TwoDigits(i + 1); }
    static std::string SettingsCommandId(size_t i) { return "launch-setting-" + TwoDigits(i + 1); }

    ModelTree SettingsTree() {
        using namespace kit;
        std::vector<ModelNode> rows;
        rows.emplace_back(Notice("intro", "informational",
            Text(Tr("最多配置 10 个快捷方式。填写名称和目标后会自动保存。支持 EXE、URL、文件和文件夹。",
                    "最多設定 10 個快捷方式。填寫名稱和目標後會自動儲存。支援 EXE、URL、檔案和資料夾。",
                    "Configure up to 10 shortcuts. Changes save automatically. Supports EXE, URL, files and folders."))));

        for (size_t i = 0; i < kSlots; ++i) {
            const auto suffix = TwoDigits(i + 1);
            rows.emplace_back(kit::Section("slot-" + suffix,
                Text(Tr("快捷方式 " + suffix, "快捷方式 " + suffix, "Shortcut " + suffix)), {
                    TextField("name-field-" + suffix,
                        Text(Tr("显示名称", "顯示名稱", "Display name")), NameKey(i),
                        Text(Tr("例如：ComfyUI", "例如：ComfyUI", "e.g. ComfyUI"))),
                    TextField("target-field-" + suffix,
                        Text(Tr("目标路径或 URL", "目標路徑或 URL", "Target path or URL")), TargetKey(i),
                        Text(Tr("例如：D:\\Apps\\Tool.exe 或 https://example.com",
                                "例如：D:\\Apps\\Tool.exe 或 https://example.com",
                                "e.g. D:\\Apps\\Tool.exe or https://example.com"))),
                    Button("launch-button-" + suffix,
                        Text(Tr("启动", "啟動", "Launch")), SettingsCommandId(i), "default")
                }));
        }
        return ModelTree(Page("quicklaunch-page", std::move(rows)));
    }

    void Launch(size_t index) {
        if (index >= kSlots) return;
        const auto target = Settings().Get(TargetKey(index));
        if (target.empty()) {
            (void)Toast(Text(Tr("请先填写目标路径或 URL。", "請先填寫目標路徑或 URL。", "Enter a target path or URL first.")), Tone::Warning);
            return;
        }
        const auto wide = Utf8ToWide(target);
        if (wide.empty()) {
            (void)Toast(Text(Tr("目标不是有效的 UTF-8 文本。", "目標不是有效的 UTF-8 文字。", "Target is not valid UTF-8.")), Tone::Error);
            return;
        }
        const auto result = reinterpret_cast<INT_PTR>(
            ShellExecuteW(nullptr, L"open", wide.c_str(), nullptr, nullptr, SW_SHOWNORMAL));
        if (result <= 32) {
            (void)Toast(Text(Tr("启动失败，请检查路径或文件关联。", "啟動失敗，請檢查路徑或檔案關聯。", "Launch failed. Check the path or file association.")),
                Tone::Error, "ShellExecute: " + std::to_string(result));
        } else {
            const auto name = Settings().Get(NameKey(index));
            (void)Toast(Text(Tr("已提交启动请求", "已提交啟動請求", "Launch request submitted")),
                Tone::Success, name.empty() ? target : name);
        }
    }
};
} // namespace

PULSE_APP(QuickLaunch)
