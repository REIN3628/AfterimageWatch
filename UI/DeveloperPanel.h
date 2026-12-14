// 【このファイルの役割】画面表示と開発用調整。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../Gameplay/AnomalySystem.h"
#include "../ThirdParty/imgui/imgui.h"
#include "../ThirdParty/imgui/imgui_impl_dx11.h"
#include "../ThirdParty/imgui/imgui_impl_win32.h"
#include "../Gameplay/TensionSettings.h"
#include <filesystem>
#include <fstream>
// F1で開く開発用画面。変更値は現在の実行中に反映される。
class DeveloperPanel
{
  public:
    std::string saveStatus;
    // exeと同じ場所へ保存するため、Visual Studio起動でも保存先がぶれない。
    std::filesystem::path SettingsPath() const
    {
        wchar_t path[32768]{};
        GetModuleFileNameW(nullptr, path, 32768);
        return std::filesystem::path(path).parent_path() / L"game-settings.txt";
    }
    void Save(const AnomalySystem &a, const NightShift &n)
    {
        auto target = SettingsPath();
        auto temporary = target;
        // temporaryを、右辺の値だけ増やす。
        temporary += L".tmp";
        std::ofstream out(temporary);
        out << a.enabledTypes << ' ' << a.maxActive << ' ' << a.quietSeconds << ' ' << a.neglectSeconds
            << ' '
            << n.explorationFear << ' ' << brightness << ' ' << vsync << ' ' << freeze
            << ' ' << fogDistance << ' ' << exposure << ' ' << TensionSettings::PlayerWalkSpeed
            << ' ' << TensionSettings::PlayerSprintSpeed << ' ' << showPerformance;
        out.close();
        if (out &&
            MoveFileExW(temporary.c_str(), target.c_str(),
                        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            saveStatus = "保存しました";
        // 直前の条件が成立しなかった場合の処理を行う。
        else
            saveStatus = "保存できません。書き込み可能なフォルダーへ展開してください";
    }
    void Load(AnomalySystem &a, NightShift &n)
    {
        std::ifstream in(SettingsPath());
        int types, limit, sync, stop;
        float quiet, neglect, rate, light;
        if (!(in >> types >> limit >> quiet >> neglect >> rate >> light >> sync >> stop))
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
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
        vsync = sync != 0;
        freeze = stop != 0;
        // 旧設定は先頭8項目だけでも読み込める 追加項目が不正なら既定値を使う
        float fog, exp, walk, run; int stats;
        if (in >> fog >> exp >> walk >> run >> stats && std::isfinite(fog) && std::isfinite(exp) && std::isfinite(walk) && std::isfinite(run)) {
            fogDistance = std::clamp(fog, 5.f, 30.f); exposure = std::clamp(exp, .3f, 3.f);
            TensionSettings::PlayerWalkSpeed = std::clamp(walk, 1.f, 5.f);
            TensionSettings::PlayerSprintSpeed = std::clamp(run, TensionSettings::PlayerWalkSpeed, 8.f);
            showPerformance = stats != 0;
        }
    }
    bool visible = false;
    bool freeze = true; // 調整中に襲われないよう、初期設定ではゲーム進行を止める。
    bool vsync = true;
    float brightness = .5f;
    float fogDistance = 12.f; // この距離で暗闇に溶け込む 5mは強い暗闇
    float exposure = 1.2f; // トーンマッピング前の露出
    // ポストエフェクト（Graphics/PostShader.h）の強さ。0で無効。チェックを外すと加工前と比較できる。
    bool postEffects = true;
    bool requestScare = false; // 「ジャンプスケアを試す」が押されたらtrue。GameAppが受け取って戻す
    bool requestEnding = false; // 「最後の演出を試す」が押されたらtrue。報告なしで朝6時にする
    float vignette = 1, filmGrain = 1, chromaticAberration = 1, fearDistortion = 1, cameraEffect = 1;
    bool showPerformance = false;
    float fps = 0;
    ~DeveloperPanel()
    {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
    }
    void Initialize(HWND window, ID3D11Device *device, ID3D11DeviceContext *context)
    {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui::StyleColorsDark();
        auto &io = ImGui::GetIO();
        // 日本語文字を読み込む。フォントは起動時に一度だけGPUへ送られる。
        io.Fonts->AddFontFromFileTTF(
            "C:/Windows/Fonts/meiryo.ttc", 20, nullptr,
            io.Fonts->GetGlyphRangesJapanese());
        ImGui_ImplWin32_Init(window);
        ImGui_ImplDX11_Init(device, context);
    }
    void Begin()
    {
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
        fps = ImGui::GetIO().Framerate;
    }
    void Draw(AnomalySystem &anomalies, NightShift &night)
    {
        if (showPerformance || visible) {
        ImGui::SetNextWindowPos({20, 105}, ImGuiCond_Always);
        // 今回の処理や画面の開始準備をする。
        ImGui::Begin("Performance", nullptr,
                     ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar |
                         ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoSavedSettings);
        ImGui::Text("%.1f FPS  /  %.2f ms    F1: Settings", fps, 1000.0f / std::max(fps, 1.0f));
        // 開始した画面の処理を閉じる。
        ImGui::End();
        }
        if (visible)
        {
            ImGui::SetNextWindowSize({470, 470}, ImGuiCond_FirstUseEver);
            // 今回の処理や画面の開始準備をする。
            ImGui::Begin("開発用調整 / F1で閉じる", &visible);
            // 真偽値を切り替えるチェック欄を表示する。
            ImGui::Checkbox("調整画面中はゲームを停止", &freeze);
            // 真偽値を切り替えるチェック欄を表示する。
            ImGui::Checkbox("垂直同期（VSync）", &vsync);
            // 小数値を変更するスライダーを表示する。
            ImGui::SliderFloat("明るさ", &brightness, .15f, 1.5f);
            ImGui::Checkbox("通常時にもFPSを表示", &showPerformance);
            ImGui::SliderFloat("暗闇になる距離 m", &fogDistance, 5, 30);
            ImGui::SliderFloat("露出", &exposure, .3f, 3);
            // 画面全体の後処理。恐怖度に合わせて強くなるので、下の「恐怖度」スライダーで変化を確認できる。
            if (ImGui::CollapsingHeader("ポストエフェクト（画面の後処理）"))
            {
                ImGui::Checkbox("ポストエフェクトを使う（外すと加工前と比較）", &postEffects);
                ImGui::SliderFloat("ビネット（四隅の暗さ）", &vignette, 0, 2);
                ImGui::SliderFloat("フィルムグレイン", &filmGrain, 0, 2);
                ImGui::SliderFloat("色収差", &chromaticAberration, 0, 2);
                ImGui::SliderFloat("恐怖のゆがみ・色抜け", &fearDistortion, 0, 2);
                ImGui::SliderFloat("監視カメラの映像効果", &cameraEffect, 0, 1);
                ImGui::TextWrapped("恐怖度が上がるほど強くなります。下の「恐怖度」スライダーで確認できます。");
            }
            if (ImGui::Button("ジャンプスケアを試す"))
                requestScare = true;
            ImGui::SameLine();
            if (ImGui::Button("最後の演出を試す"))
                requestEnding = true;
            ImGui::SliderFloat("歩行速度 m/秒", &TensionSettings::PlayerWalkSpeed, 1, 5);
            ImGui::SliderFloat("走行速度 m/秒", &TensionSettings::PlayerSprintSpeed, TensionSettings::PlayerWalkSpeed, 8);
            TensionSettings::PlayerSprintSpeed = std::max(TensionSettings::PlayerWalkSpeed, TensionSettings::PlayerSprintSpeed);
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
                "決から反映します。");
            ImGui::Separator();
            // 小数値を変更するスライダーを表示する。
            ImGui::SliderFloat("探索中の恐怖上昇 / 秒", &night.explorationFear, 0, .5f);
            // 小数値を変更するスライダーを表示する。
            ImGui::SliderFloat("恐怖度", &night.fear, 0, 100);
            // 小数値を変更するスライダーを表示する。
            ImGui::SliderFloat("異常度", &night.abnormal, 0, 100);
            if (ImGui::Button("設定を保存（次回起動にも反映）"))
                // 現在の調整値をファイルへ保存する。
                Save(anomalies, night);
            // 文章を表示領域の幅で折り返して描く。
            ImGui::TextWrapped("%s", saveStatus.c_str());
            // 文章を表示領域の幅で折り返して描く。
            ImGui::TextWrapped("恐怖度と異常度の現在値はテスト用です。新しいゲームでは0から開始します。");
            // 開始した画面の処理を閉じる。
            ImGui::End();
        }
        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    }
};
