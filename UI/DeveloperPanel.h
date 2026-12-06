// 【このファイルの役割】画面表示と開発用調整。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../Gameplay/AnomalySystem.h" から読み込む。
#include "../Gameplay/AnomalySystem.h"
// このファイルで使用する宣言を "../ThirdParty/imgui/imgui.h" から読み込む。
#include "../ThirdParty/imgui/imgui.h"
// このファイルで使用する宣言を "../ThirdParty/imgui/imgui_impl_dx11.h" から読み込む。
#include "../ThirdParty/imgui/imgui_impl_dx11.h"
// このファイルで使用する宣言を "../ThirdParty/imgui/imgui_impl_win32.h" から読み込む。
#include "../ThirdParty/imgui/imgui_impl_win32.h"
// このファイルで使用する宣言を <filesystem> から読み込む。
#include <filesystem>
// このファイルで使用する宣言を <fstream> から読み込む。
#include <fstream>
// F1で開く開発用画面。変更値は現在の実行中に反映される。
// 関連する値や処理、状態の名前をひとつの型として定義する。
class DeveloperPanel
// ここから処理・データのまとまりを開始する。
{
    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // saveStatusという名前の作業用データを用意する。後続の処理でこの値を利用する。
    std::string saveStatus;
    // exeと同じ場所へ保存するため、Visual Studio起動でも保存先がぶれない。
    // SettingsPathを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    std::filesystem::path SettingsPath() const
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        wchar_t path[32768]{};
        // GetModuleFileNameWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        GetModuleFileNameW(nullptr, path, 32768);
        // 計算した std::filesystem::path(path).parent_path() / L"game-settings.txt" を呼び出し元へ返す。
        return std::filesystem::path(path).parent_path() / L"game-settings.txt";
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Save関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Save(const AnomalySystem &a, const NightShift &n)
    // ここから処理・データのまとまりを開始する。
    {
        // 操作や描画の対象を用意する。右辺の値を初期値として設定する。
        auto target = SettingsPath();
        // temporaryという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto temporary = target;
        // temporaryを、右辺の値だけ増やす。
        temporary += L".tmp";
        // outを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        std::ofstream out(temporary);
        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
        out << a.enabledTypes << ' ' << a.maxActive << ' ' << a.quietSeconds << ' ' << a.neglectSeconds
            << ' '
            // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
            << n.explorationFear << ' ' << brightness << ' ' << vsync << ' ' << freeze;
        // closeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        out.close();
        // 条件 (out && MoveFileExW(temporary.c_str(), target.c_str(), が成立すると、続く処理へ進む。
        if (out &&
            MoveFileExW(temporary.c_str(), target.c_str(),
                        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            // saveStatusを、右辺の値へ更新する。
            saveStatus = "保存しました";
        // 直前の条件が成立しなかった場合の処理を行う。
        else
            // saveStatusを、右辺の値へ更新する。
            saveStatus = "保存できません。書き込み可能なフォルダーへ展開してください";
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Load関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Load(AnomalySystem &a, NightShift &n)
    // ここから処理・データのまとまりを開始する。
    {
        // inを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        std::ifstream in(SettingsPath());
        // typesという名前の作業用データを用意する。後続の処理でこの値を利用する。
        int types, limit, sync, stop;
        // quietという名前の作業用データを用意する。後続の処理でこの値を利用する。
        float quiet, neglect, rate, light;
        // 条件 (!(in >> types >> limit >> quiet >> neglect >> rate >> light >> sync >> stop)) が成立すると、続く処理へ進む。
        if (!(in >> types >> limit >> quiet >> neglect >> rate >> light >> sync >> stop))
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        // 条件 (!std::isfinite(quiet) || !std::isfinite(neglect) || !std::isfinite(rate) || !std::isfinite(light)) が成立すると、続く処理へ進む。
        if (!std::isfinite(quiet) || !std::isfinite(neglect) || !std::isfinite(rate) || !std::isfinite(light))
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        // 値を指定した最小値から最大値の範囲へ収める。
        a.enabledTypes = std::clamp(types, 0, 6);
        // 値を指定した最小値から最大値の範囲へ収める。
        a.maxActive = std::clamp(limit, 1, 6);
        // 値を指定した最小値から最大値の範囲へ収める。
        a.quietSeconds = std::clamp(quiet, 0.0f, 120.0f);
        // 値を指定した最小値から最大値の範囲へ収める。
        a.neglectSeconds = std::clamp(neglect, 10.0f, 180.0f);
        // 値を指定した最小値から最大値の範囲へ収める。
        n.explorationFear = std::clamp(rate, 0.0f, .5f);
        // 値を指定した最小値から最大値の範囲へ収める。
        brightness = std::clamp(light, .15f, 1.5f);
        // 垂直同期を使うかを、右辺の値へ更新する。
        vsync = sync != 0;
        // 開発画面中に進行を止めるかを、右辺の値へ更新する。
        freeze = stop != 0;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 見えているかの判定を用意する。右辺の値を初期値として設定する。
    bool visible = false;
    // 開発画面中に進行を止めるかを用意する。右辺の値を初期値として設定する。
    bool freeze = true; // 調整中に襲われないよう、初期設定ではゲーム進行を止める。
    // 垂直同期を使うかを用意する。右辺の値を初期値として設定する。
    bool vsync = true;
    // 画面の明るさ倍率を用意する。右辺の値を初期値として設定する。
    float brightness = 1;
    // 1秒あたりの描画フレーム数を用意する。右辺の値を初期値として設定する。
    float fps = 0;
    // DeveloperPanelを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    ~DeveloperPanel()
    // ここから処理・データのまとまりを開始する。
    {
        // ImGui_ImplDX11_Shutdownを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui_ImplDX11_Shutdown();
        // ImGui_ImplWin32_Shutdownを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui_ImplWin32_Shutdown();
        // ImGui::DestroyContextを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui::DestroyContext();
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Initialize関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Initialize(HWND window, ID3D11Device *device, ID3D11DeviceContext *context)
    // ここから処理・データのまとまりを開始する。
    {
        // IMGUI_CHECKVERSIONを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        IMGUI_CHECKVERSION();
        // ImGui::CreateContextを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui::CreateContext();
        // ImGui::StyleColorsDarkを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui::StyleColorsDark();
        // ioという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto &io = ImGui::GetIO();
        // 日本語文字を読み込む。フォントは起動時に一度だけGPUへ送られる。
        // AddFontFromFileTTFを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        io.Fonts->AddFontFromFileTTF(
            "C:/Windows/Fonts/meiryo.ttc", 20, nullptr,
            // GetGlyphRangesJapaneseを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            io.Fonts->GetGlyphRangesJapanese());
        // ImGui_ImplWin32_Initを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui_ImplWin32_Init(window);
        // ImGui_ImplDX11_Initを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui_ImplDX11_Init(device, context);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Begin関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Begin()
    // ここから処理・データのまとまりを開始する。
    {
        // ImGui_ImplDX11_NewFrameを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui_ImplDX11_NewFrame();
        // ImGui_ImplWin32_NewFrameを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui_ImplWin32_NewFrame();
        // ImGui::NewFrameを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui::NewFrame();
        // 1秒あたりの描画フレーム数を、右辺の値へ更新する。
        fps = ImGui::GetIO().Framerate;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Draw関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Draw(AnomalySystem &anomalies, NightShift &night)
    // ここから処理・データのまとまりを開始する。
    {
        // ImGui::SetNextWindowPosを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui::SetNextWindowPos({20, 105}, ImGuiCond_Always);
        // 今回の処理や画面の開始準備をする。
        ImGui::Begin("Performance", nullptr,
                     // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                     ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar |
                         // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                         ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings);
        // 2つの値の大きい方を選ぶ。
        ImGui::Text("%.1f FPS  /  %.2f ms    F1: Settings", fps, 1000.0f / std::max(fps, 1.0f));
        // 開始した画面の処理を閉じる。
        ImGui::End();
        // 条件 (visible) が成立すると、続く処理へ進む。
        if (visible)
        // ここから処理・データのまとまりを開始する。
        {
            // ImGui::SetNextWindowSizeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            ImGui::SetNextWindowSize({470, 470}, ImGuiCond_FirstUseEver);
            // 今回の処理や画面の開始準備をする。
            ImGui::Begin("開発用調整 / F1で閉じる", &visible);
            // 真偽値を切り替えるチェック欄を表示する。
            ImGui::Checkbox("調整画面中はゲームを停止", &freeze);
            // 真偽値を切り替えるチェック欄を表示する。
            ImGui::Checkbox("垂直同期（VSync）", &vsync);
            // 小数値を変更するスライダーを表示する。
            ImGui::SliderFloat("明るさ", &brightness, .15f, 1.5f);
            // ImGui::Separatorを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            ImGui::Separator();
            // 整数値を変更するスライダーを表示する。
            ImGui::SliderInt("有効な異変の種類数", &anomalies.enabledTypes, 0, 6);
            // 整数値を変更するスライダーを表示する。
            ImGui::SliderInt("異変の同時発生上限", &anomalies.maxActive, 1, 6);
            // 小数値を変更するスライダーを表示する。
            ImGui::SliderFloat("解決後の休憩（秒）", &anomalies.quietSeconds, 0, 120);
            // 小数値を変更するスライダーを表示する。
            ImGui::SliderFloat("放置の猶予（秒）", &anomalies.neglectSeconds, 10, 180);
            // 文章を表示領域の幅で折り返して描く。
            ImGui::TextWrapped(
                "種類数を減らしても、発生済みの異変は解決するまで残ります。休憩の変更は次の解"
                // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                "決から反映します。");
            // ImGui::Separatorを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            ImGui::Separator();
            // 小数値を変更するスライダーを表示する。
            ImGui::SliderFloat("探索中の恐怖上昇 / 秒", &night.explorationFear, 0, .5f);
            // 小数値を変更するスライダーを表示する。
            ImGui::SliderFloat("恐怖度", &night.fear, 0, 100);
            // 小数値を変更するスライダーを表示する。
            ImGui::SliderFloat("異常度", &night.abnormal, 0, 100);
            // 条件 (ImGui::Button("設定を保存（次回起動にも反映）")) が成立すると、続く処理へ進む。
            if (ImGui::Button("設定を保存（次回起動にも反映）"))
                // 現在の調整値をファイルへ保存する。
                Save(anomalies, night);
            // 文章を表示領域の幅で折り返して描く。
            ImGui::TextWrapped("%s", saveStatus.c_str());
            // 文章を表示領域の幅で折り返して描く。
            ImGui::TextWrapped("恐怖度と異常度の現在値はテスト用です。新しいゲームでは0から開始します。");
            // 開始した画面の処理を閉じる。
            ImGui::End();
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ImGui::Renderを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui::Render();
        // ImGui_ImplDX11_RenderDrawDataを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
};
