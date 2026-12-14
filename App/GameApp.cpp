// 【このファイルの役割】ウィンドウとゲーム全体の更新。
#include "GameApp.h"
#include "../Gameplay/GuardDuty.h"
#include "../Audio/AudioSystem.h"
#include "../Enemy/EnemyController.h"
#include "../Gameplay/AnomalySystem.h"
#include "../Gameplay/Apparition.h"
#include "../Graphics/TextOverlay.h"
#include "../Player/PlayerController.h"
#include "../Input/Gamepad.h"
#include "../UI/DeveloperPanel.h"
#include "../UI/StartScreen.h"
#include "GameWindow.h"
#include <cassert>
#include <chrono>
#include <sstream>
#include <string_view>

namespace
{
// 押した瞬間だけ反応する操作と、押している間の移動を分ける。
bool Held(int key)
{
    // キーボードに加え、そのキーに割り当てたコントローラーのボタンも押下として扱う（Input/Gamepad.h）。
    return (GetAsyncKeyState(key) & 0x8000) != 0 || Gamepad::HeldAs(key);
}
class Input
{
    std::array<bool, 256> previous{};

  public:
    bool Press(int key, bool active)
    {
        bool now = active && Held(key);
        bool pressed = now && !previous[key];
        previous[key] = now;
        return pressed;
    }
};
} // namespace
int RunGame(HINSTANCE instance, PWSTR command, int showCommand)
{
    HWND window = nullptr;
    const bool capture = std::wstring_view(command).find(L"--capture") != std::wstring_view::npos;
    // 失敗時の例外を捕捉できる範囲で処理を開始する。
    try
    {
        WindowState state;
        WNDCLASSW wc{};
        wc.lpfnWndProc = WindowProcedure;
        wc.hInstance = instance;
        wc.lpszClassName = L"AfterimageWatchV4";
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        RegisterClassW(&wc);
        RECT rect{0, 0, 1280, 720};
        AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
        window =
            // ゲーム表示用のWindowsウィンドウを作る。
            CreateWindowW(
                wc.lpszClassName, L"残像監視室", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                rect.right - rect.left, rect.bottom - rect.top, nullptr, nullptr, instance, &state);
        if (!window)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Window creation failed");
        Apparition apparition;
        Stage stage;
        BuildingSystems building;
        NightShift night;
        GuardDuty duty;
        int repairTarget = -1;
        float flickerTimer = 0, flickerLight = .12f;
        AnomalySystem anomalies;
        Navigation navigation;
        EnemyController ghost;
        std::mt19937 random(capture ? 19u : std::random_device{}());
        DirectX::XMFLOAT3 eye = stage.Spawn();
        float yaw = 3.14159f, pitch = 0;
        bool flashlight = true, monitor = false, hidden = false, looking = false, ghostActive = false,
            ghostSeen = false;
        int camera = 0, encounters = 0, previousSound = -1;
        bool assault = false;
        float hauntingSound = 0;
        float presenceDim = 0; // 物音と同期する短い照明の揺らぎ 秒単位
        float scareTimer = -1, nextScare = 0; // ジャンプスケアの経過秒（負なら停止中）と次に起こす時刻
        float monitorScareWait = 0; // 監視カメラ中のジャンプスケアまでの残り秒
        float endingTimer = -1; // 異変を残したまま朝を迎えた時の最後の演出の経過秒（負なら未開始）
        float ghostLife = 0, stun = 0, flashCooldown = 0, contactCooldown = 0, nextGhost = 185, ambient = TensionSettings::AmbientFirst,
            breath = 0, step = 0, repair = 0, animationTick = 0, doorPulse = 5;
        auto reset = [&] {
            // 状態を開始時の値へ戻す。
            apparition.Reset(random());
            duty = GuardDuty();
            repairTarget = -1;
            flickerTimer = 0;
            stage = Stage();
            // 初期配置や経路など、後から利用するデータを構築する。
            building.Build(stage);
            // 初期配置や経路など、後から利用するデータを構築する。
            anomalies.Build(stage, random);
            // 初期配置や経路など、後から利用するデータを構築する。
            navigation.Build(stage);
            float fearRate = night.explorationFear;
            night = NightShift();
            night.explorationFear = fearRate;
            // 状態を開始時の値へ戻す。
            ghost.Reset();
            eye = stage.Spawn();
            yaw = 3.14159f;
            pitch = 0;
            monitor = hidden = ghostActive = ghostSeen = false;
            assault = false;
            hauntingSound = 0;
            presenceDim = 0;
            scareTimer = -1;
            endingTimer = -1;
            monitorScareWait = TensionSettings::MonitorScareWait + static_cast<float>(random() % (TensionSettings::MonitorScareRandom + 1));
            nextScare = NightShift::GameSeconds(TensionSettings::JumpScareFirstMinutes + static_cast<float>(random() % 61));
            encounters = 0;
            ghostLife = stun = flashCooldown = contactCooldown = repair = step = 0;
            nextGhost = 185;
            ambient = TensionSettings::AmbientFirst;
            flashlight = true;
        };
        reset();
        Renderer renderer;
        // 使用するリソースや初期状態を準備する。
        renderer.Initialize(window, stage, capture);
        DeveloperPanel panel;
        // 使用するリソースや初期状態を準備する。
        panel.Initialize(window, renderer.Device(), renderer.Context());
        if (!capture)
            // 保存した調整値を読み込む。
            panel.Load(anomalies, night);
        TextOverlay hud;
        // 使用するリソースや初期状態を準備する。
        hud.Initialize(renderer.Device());
        AudioSystem audio;
        if (!capture && !StartScreen::Show(window, showCommand, renderer))
        {
            DestroyWindow(window);
            return 0;
        }
        Input input;
        POINT previousMouse{};
        // ジャンプスケアを始める。悲鳴・振動・恐怖度の上昇をまとめて行い、次の時刻をランダムに決める
        auto startScare = [&] {
            scareTimer = 0;
            audio.Play(AudioSystem::Cue::Scream, eye, eye, yaw);
            Gamepad::Rumble(1.0f, 1.0f, .7f);
            night.AddFear(TensionSettings::JumpScareFear);
            nextScare = night.elapsed + NightShift::GameSeconds(TensionSettings::JumpScareGapMinutes + static_cast<float>(random() % 61));
        };
        auto draw = [&](const std::wstring &prompt) {
            // 今回の処理や画面の開始準備をする。
            panel.Begin();
            auto viewEye = eye;
            float viewYaw = yaw, viewPitch = pitch;
            if (monitor)
            {
                auto c = building.cameras[camera];
                viewEye = c.eye;
                viewYaw = c.yaw;
                viewPitch = c.pitch;
            }
            const float shake =
                // 角度から正弦を求め、向きを移動方向へ変換する。
                night.fear >= 50 ? std::sin(night.elapsed * 13) * .003f * (night.fear / 50) : 0;
            renderer.roomLight =
                // 角度から正弦を求め、向きを移動方向へ変換する。
                anomalies.PowerOut() ? flickerLight : 1;
            // renderer.roomLightを、右辺の値で乗算する。
            renderer.roomLight *= panel.brightness;
            // 安全地帯の外だけ短く暗くなる 人影が現れた後は明るさを戻し視認させる
            if (presenceDim > 0 && !BuildingSystems::InSecurityRoom(viewEye))
                renderer.roomLight *= .65f;
            renderer.fogDistance = BuildingSystems::InSecurityRoom(viewEye) ? 30.f : panel.fogDistance;
            renderer.exposure = panel.exposure;
            // ポストエフェクトの設定。強さは開発用調整パネル（F1）で変更・比較できる。
            renderer.post.enabled = panel.postEffects;
            renderer.post.vignette = panel.vignette;
            renderer.post.grain = panel.filmGrain;
            renderer.post.aberration = panel.chromaticAberration;
            renderer.post.distortion = panel.fearDistortion;
            renderer.post.fear = night.fear / 100.0f;
            renderer.post.camera = monitor ? panel.cameraEffect : 0.0f;
            renderer.post.scare = scareTimer >= 0 ? scareTimer / TensionSettings::JumpScareSeconds : -1.0f;
            // 現在の状態を画面に描く。
            bool torch = flashlight && !monitor;
            // 最後の演出：停電で真っ暗になり、明滅するライトの中を幽霊が正面から近づいてくる
            if (endingTimer >= 0)
            {
                const float t = endingTimer;
                renderer.roomLight = t < 1.6f ? (std::fmod(t * 7.3f, 1.0f) < .35f ? .5f : .03f) * (1 - t / 1.6f) : .02f;
                torch = (t < 1.6f || std::fmod(t * 9.1f, 1.0f) < .7f) && t < TensionSettings::EndingScareAt + .2f;
                renderer.post.fear = 1.0f;
            }
            renderer.Draw(viewEye, viewYaw + shake, viewPitch, torch);
            if (endingTimer >= TensionSettings::EndingGhostAt && endingTimer < TensionSettings::EndingScareAt)
            {
                // 4.5m先から1.2m先まで、少しずつ近づく
                float k = (endingTimer - TensionSettings::EndingGhostAt) / (TensionSettings::EndingScareAt - TensionSettings::EndingGhostAt);
                float d = 4.5f - 3.3f * k;
                renderer.DrawEnemy({viewEye.x + std::sin(viewYaw) * d, 0, viewEye.z + std::cos(viewYaw) * d}, viewYaw + 3.14159f);
            }
            if (ghostActive)
                // 人影の頂点を指定位置と向きで描く。
                renderer.DrawEnemy(ghost.position, ghost.yaw);
            if (apparition.Visible() && !monitor && !night.Finished())
                // 人影の頂点を指定位置と向きで描く。
                renderer.DrawEnemy(apparition.position, apparition.facing);
            if (anomalies.events[4].active && !BuildingSystems::InSecurityRoom(anomalies.events[4].position))
            {
                auto point = anomalies.events[4].position;
                point.y = 0;
                // 人影の頂点を指定位置と向きで描く。
                renderer.DrawEnemy(point, 3.14159f);
            }
            if (!BuildingSystems::InSecurityRoom(viewEye) && monitor && anomalies.CameraFault() &&
                static_cast<int>(night.elapsed * 3) % 5 == 0)
                // 人影の頂点を指定位置と向きで描く。
                renderer.DrawEnemy(
                    {viewEye.x + std::sin(viewYaw) * 3, 0, viewEye.z + std::cos(viewYaw) * 3},
                    viewYaw + 3.14f);
            // 3Dの描画はここまで。画面全体に効果をかけてから、HUDと文字を上に重ねる。
            renderer.PostProcess();
            std::wostringstream top;
            if (monitor)
                top << L"CAM 0" << camera + 1 << L" / " << building.cameras[camera].name
                    << L"    左右キーで切替 / Eで戻る" << L"  （パッド 十字・LB/RB で切替 / Aで戻る）";
            // 点検プレートは近づいた時だけ位置を案内する
            if (!monitor && !night.Finished()) for (int i = 0; i < 3; ++i) {
                DirectX::XMFLOAT2 label;
                auto p = GuardDuty::Points[i]; p.y = 1.5f;
                if (!duty.checked[i] && BuildingSystems::Distance(eye,p) < 7 && ClearSight(stage,eye,p) && renderer.Project(p,label))
                    ImGui::GetBackgroundDrawList()->AddText({label.x-20,label.y}, IM_COL32(160,200,180,230), ("CHECK 0" + std::to_string(i+1)).c_str());
            }
            // 数値は開発画面で確認 プレイ画面から時計と恐怖パーセントを外す
            if (!monitor && BuildingSystems::InSecurityRoom(eye)) {
                DirectX::XMFLOAT2 clockScreen;
                DirectX::XMFLOAT3 clockPoint{17.3f, 2.45f, 1.8f};
                if (BuildingSystems::Distance(eye, clockPoint) < 8 && ClearSight(stage, eye, clockPoint) && renderer.Project(clockPoint, clockScreen)) {
                    const auto clock = night.Clock();
                    std::string text;
                    for (wchar_t c : clock) text.push_back(static_cast<char>(c)); // ClockはAMと数字だけのASCII表記
                    ImGui::GetBackgroundDrawList()->AddText({clockScreen.x-35,clockScreen.y+20}, IM_COL32(225,235,220,255), text.c_str());
                }
            }
            std::wstring center;
            if (night.Won())
                center = L"勤務終了  AM 6:00\n生存成功\n\nR：再挑戦   T：タイトル\n（パッド  A：再挑戦   Y：タイトル）";
            // 前の条件が不成立の場合に、次の条件を確認する。
            else if (night.Failed() && !(endingTimer >= 0 && endingTimer < TensionSettings::EndingSeconds))
                center = night.attacked ? L"GAME OVER\n\nR：再挑戦   T：タイトル\n（パッド  A：再挑戦   Y：タイトル）" : L"勤務終了\n点検報告が未完了\n\nR：再挑戦   T：タイトル\n（パッド  A：再挑戦   Y：タイトル）";
            // 前の条件が不成立の場合に、次の条件を確認する。
            else if (night.paused)
                center = L"一時停止\nEsc：再開\nT：タイトル   Q：終了\n（パッド  Start：再開   Y：タイトル   Back：終了）";
            // 前の条件が不成立の場合に、次の条件を確認する。
            else if (monitor && anomalies.CameraFault() && static_cast<int>(night.elapsed) % 6 < 2)
                center = L"映像障害\n現場で通信装置を調査してください";
            if (center.empty() && Held(VK_TAB) && !panel.visible)
                center = duty.Journal(anomalies.ActiveCount(), night.dutyFiled);
            std::wstring bottom = prompt;
            if (night.paused) center += L"\nWASD 移動 / 右ドラッグ 視点 / F ライト\nShift 走る / Tab 巡回記録 / G 端末で報告";
            // コントローラーの操作説明を追加で表示する。
            if (night.paused) center += L"\n\nコントローラー\n左スティック 移動 / 右スティック 視点 / LB 走る / B しゃがむ\nA 調べる・長押しで点検 / X ライト / RT ひるませる / Y 巡回記録 / Back 報告";
            hud.Draw(renderer.Context(), top.str(), bottom, center, night.fear, monitor, night.elapsed, repair);
            panel.Draw(anomalies, night);
        };
        if (capture)
        {
            // 初期配置や経路など、後から利用するデータを構築する。
            navigation.Build(stage, true);
            // 業務をしない放置クリアと 壁越しの点検を防ぐ回帰チェック
            NightShift idleDuty; idleDuty.elapsed = NightShift::Duration;
            if (idleDuty.Won() || !idleDuty.Failed()) throw std::runtime_error("Idle clear allowed");
            GuardDuty dutyCheck;
            for (int i = 0; i < 3; ++i) {
                auto p = GuardDuty::Points[i];
                if (!stage.CanStand(p.x,p.z) || navigation.Route({16.5f,0,13},p).empty())
                    throw std::runtime_error("Patrol point unreachable");
                if (dutyCheck.Focus(stage,p) != i) throw std::runtime_error("Patrol focus failed");
                dutyCheck.checked[i] = true;
            }
            if (!dutyCheck.Ready()) throw std::runtime_error("Patrol completion failed");

            // 扉から1m離れれば閉められ、開口部にいる場合は閉じないことを確認。
            {
                auto doorPoint = building.doors[0].closed;
                auto outside = doorPoint;
                // outside.xを、右辺の値だけ増やす。
                outside.x += 1;
                // 扉の開閉状態と描画・衝突に使う位置を切り替える。
                building.Toggle(stage, 0, outside, {-100, 0, -100});
                if (!building.Toggle(stage, 0, outside, {-100, 0, -100}))
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Door cannot close at usable distance");
                if (!BuildingSystems::InSecurityRoom(stage.Spawn()) ||
                    BuildingSystems::InSecurityRoom({16, 0, 12}))
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Safe room boundary failed");
            }

            NightShift fearCheck;
            // 経過時間を使って状態を1フレーム分進める。
            fearCheck.Update(1, false, 0);
            if (fearCheck.fear <= 0)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Exploration fear did not increase");
            fearCheck.paused = true;
            float heldFear = fearCheck.fear;
            // 経過時間を使って状態を1フレーム分進める。
            fearCheck.Update(1, false, 0);
            if (fearCheck.fear != heldFear)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Paused fear changed");
            // 更新を固定刻みで回して、ポーズ・終了境界・再開始を検証する。
            Apparition probe;
            // 状態を開始時の値へ戻す。
            probe.Reset(1);
            DirectX::XMFLOAT3 corridor{15.75f, 1.65f, 16};
            // 経過時間を使って状態を1フレーム分進める。
            probe.Update(stage, TensionSettings::ApparitionStart - 1, 0, .05f, corridor, 0, 0, true);
            if (probe.Visible())
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Apparition before opening grace");
            // 経過時間を使って状態を1フレーム分進める。
            probe.Update(stage, TensionSettings::ApparitionStart, 0, .05f, corridor, 0, 0, true);
            probe.Update(stage, TensionSettings::ApparitionStart + 7, 0, .05f, corridor, 0, 0, true);
            if (!probe.Visible() || std::abs(probe.position.x - corridor.x) > 2.f)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Forward apparition missing");
            auto fixedPoint = probe.position;
            // 経過時間を使って状態を1フレーム分進める。
            probe.Update(stage, TensionSettings::ApparitionStart + 7.1f, 0, .1f, corridor, 1, 0, true);
            if (probe.position.x != fixedPoint.x || probe.position.z != fixedPoint.z)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Apparition follows view");
            // 経過時間を使って状態を1フレーム分進める。
            probe.Update(stage, TensionSettings::ApparitionStart + 9, 0, 2, corridor, 0, 0, true);
            if (probe.Visible()) throw std::runtime_error("Apparition lifetime");
            probe.Update(stage, TensionSettings::ApparitionStart + 10, 90, .05f, corridor, 0, 0, true);
            if (probe.Visible()) throw std::runtime_error("High fear bypassed apparition cooldown");
            probe.Update(stage, 100, 90, .05f, corridor, 0, 0, false);
            if (probe.Visible()) throw std::runtime_error("Disabled apparition remained visible");
            // 5分の巡回を模擬し 単発で終わらず間隔を空けて再発することを確認する
            probe.Reset(9);
            int sightings = 0; float lastSighting = -100;
            for (float t = 0; t < 300; t += .1f)
            {
                bool before = probe.Visible();
                probe.Update(stage, t, 0, .1f, corridor, 0, 0, true);
                if (!before && probe.Visible())
                {
                    if (t - lastSighting < TensionSettings::ApparitionInterval)
                        throw std::runtime_error("Apparition repeated too soon");
                    lastSighting = t; ++sightings;
                    if (BuildingSystems::InSecurityRoom(probe.position))
                        throw std::runtime_error("Apparition entered safe room");
                }
            }
            // 間隔の設定から、5分間で出るべき回数の範囲を求める
            const int fewest = static_cast<int>(300 / (TensionSettings::ApparitionInterval + TensionSettings::ApparitionJitter + 2));
            const int most = static_cast<int>(300 / TensionSettings::ApparitionInterval) + 1;
            if (sightings < fewest || sightings > most)
                throw std::runtime_error("Apparition pacing check failed");
            // 設定が実際の発生数へ反映されることを検証する。
            {
                Stage testStage;
                NightShift testNight;
                AnomalySystem testEvents;
                std::mt19937 seed(3);
                // 初期配置や経路など、後から利用するデータを構築する。
                testEvents.Build(testStage, seed);
                testNight.elapsed = NightShift::Duration * 2 / 3;
                testEvents.enabledTypes = 0;
                // 経過時間を使って状態を1フレーム分進める。
                testEvents.Update(testStage, testNight, {-100, 0, -100});
                if (testEvents.ActiveCount() != 0)
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Disabled anomaly settings failed");
                testEvents.enabledTypes = 6;
                testEvents.maxActive = 3;
                // 経過時間を使って状態を1フレーム分進める。
                testEvents.Update(testStage, testNight, {-100, 0, -100});
                if (testEvents.ActiveCount() != 3)
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Concurrent anomaly settings failed");
            }
            NightShift check;
            check.paused = true;
            // 経過時間を使って状態を1フレーム分進める。
            check.Update(20, true, 0);
            if (check.elapsed != 0)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Pause failed");
            check.paused = false;
            check.dutyFiled = true;
            for (int i = 0; i < 7200; ++i)
                // 経過時間を使って状態を1フレーム分進める。
                check.Update(.05f, false, 0);
            // 経過時間を使って状態を1フレーム分進める。
            check.Update(.1f, false, 0);
            if (!check.Won())
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Shift duration failed");
            check = NightShift();
            // 恐怖度を増減し、0〜100に収める。
            check.AddFear(120);
            if (check.Failed() || check.fear != 100)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Fear clamp failed");
            check.attacked = true;
            if (!check.Failed())
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Assault contact defeat failed");
            // 各異変を発生させて現場解決し、時間切れまで一夜を固定刻みで進める。
            {
                Stage testStage;
                AnomalySystem events;
                NightShift shift;
                shift.dutyFiled = true;
                std::mt19937 seed(7);
                // 初期配置や経路など、後から利用するデータを構築する。
                events.Build(testStage, seed);
                for (int i = 0; i < 7202; ++i)
                {
                    // 経過時間を使って状態を1フレーム分進める。
                    shift.Update(.05f, false, events.Neglected(shift.elapsed));
                    // 経過時間を使って状態を1フレーム分進める。
                    events.Update(testStage, shift, {-100, 1, -100});
                    for (int e = 0; e < 6; ++e)
                        if (events.events[e].active && shift.elapsed > events.events[e].start + 5)
                            // 異変を解決済みにして回復と次回発生時刻を更新する。
                        { events.Resolve(testStage, shift, e); }
                    if (events.ActiveCount() == 0) shift.dutyFiled = true;
                }
                if (!shift.Won() || shift.resolved < 2 || shift.resolved > 7)
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Full shift event resolution failed");
                NightShift idle;
                for (int i = 0; i < 3000; ++i)
                    // 経過時間を使って状態を1フレーム分進める。
                    idle.Update(.05f, true, 1);
                if (idle.Failed() || idle.fear < 100)
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Neglect in security room failed");
            }
            for (auto &d : building.doors)
            {
                if (stage.CanStand(d.closed.x, d.closed.z))
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Door collision failed");
            }
            if (!building.Toggle(stage, 0, eye, {-100, 0, -100}) ||
                // その座標で人物が壁や家具に重ならず立てるかを調べる。
                !stage.CanStand(building.doors[0].closed.x, building.doors[0].closed.z))
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Open door passability failed");
            if (building.Toggle(stage, 0, building.doors[0].closed, {-100, 0, -100}))
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Door closed on player");
            // 扉の開閉状態と描画・衝突に使う位置を切り替える。
            building.Toggle(stage, 0, eye, {-100, 0, -100});
            // 変更した配置からステージの描画用頂点を作り直す。
            renderer.RefreshStage(stage);
            panel.visible = true;
            draw(L"F1で調整画面を開閉");
            draw(L"F1で調整画面を開閉");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v43-settings.bmp");
            panel.visible = false;
            draw(L"E：監視端末を操作");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v4-player.bmp");
            repair = 1; draw(L"E長押し：点検"); renderer.SavePreview("repair-preview.bmp"); repair = 0;
            auto savedEye = eye; eye = {15.75f,1.65f,20}; yaw = 0;
            draw(L"E長押し：中央廊下の施錠確認"); renderer.SavePreview("patrol-preview.bmp"); eye = savedEye;
            StartScreen::ValidateAndCapture(window, renderer);
            for (float x : {14.2f, 15.2f, 17.9f})
                if (stage.CanStand(x, 10.5f))
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Security room wall gap");
            eye = {15.75f, 1.65f, 16};
            yaw = 0;
            night.elapsed = NightShift::GameSeconds(270); // AM 4:30
            // 経過時間を使って状態を1フレーム分進める。
            apparition.Update(stage, night.elapsed, 0, .05f, eye, yaw, 0, true);
            apparition.Update(stage, night.elapsed + 7, 0, .05f, eye, yaw, 0, true);
            draw(L"AM 4:30 視線の先に現れる人影");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v42-apparition.bmp");
            // ジャンプスケアの途中の1枚を保存する
            scareTimer = TensionSettings::JumpScareSeconds * .55f;
            draw(L"");
            renderer.SavePreview("v44-jumpscare.bmp");
            scareTimer = -1;
            // 状態を開始時の値へ戻す。
            apparition.Reset(19);
            night.elapsed = 0;
            eye = stage.Spawn();
            yaw = 3.14159f;
            yaw = .6f;
            draw(L"警備室の入口と家具");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v41-room.bmp");
            yaw = 3.14159f;
            eye = {16.5f, 1.65f, 13};
            draw(L"閉じた警備室の入口");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v42-room-outside.bmp");
            eye = stage.Spawn();
            monitor = true;
            for (camera = 0; camera < 6; ++camera)
            {
                draw(L"監視中も時間が進みます");
                std::string name = "v4-camera-" + std::to_string(camera) + ".bmp";
                // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
                renderer.SavePreview(name.c_str());
            }
            camera = 0;
            night.fear = 80;
            night.elapsed = 100;
            monitor = false;
            draw(L"恐怖80%：人影の予兆");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v41-fear80.bmp");
            night.fear = 0;
            night.elapsed = NightShift::Duration;
            night.dutyFiled = true;
            draw(L"");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v4-clear.bmp");
            night.elapsed = NightShift::Duration;
            night.fear = 100;
            night.attacked = true;
            draw(L"");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v4-failed.bmp");
            std::ofstream("verification-v4.txt")
                << "PASS: Release render, 6 camera views, pause timer, 360-second clear, fear clamp and "
                   "loss, closed/open door collision, occupied door safety, full shift events/resolution, "
                   "fear100 survives until contact, 4-7 spaced events per simulated shift, room wall gaps "
                   "blocked, apparition time/forward placement/fixed position/lifetime, result HUD.\n";
            // ウィンドウを破棄して終了メッセージを発生させる。
            DestroyWindow(window);
            return 0;
        }
        ShowWindow(window, showCommand);
        auto previousTime = std::chrono::steady_clock::now();
        bool running = true;
        MSG msg{};
        while (running)
        {
            while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
            {
                if (msg.message == WM_QUIT)
                {
                    running = false;
                    break;
                }
                // キー入力から文字入力用のメッセージを生成する。
                TranslateMessage(&msg);
                // 受け取ったメッセージをウィンドウ処理へ渡す。
                DispatchMessage(&msg);
            }
            if (!running)
                break;
            auto now = std::chrono::steady_clock::now();
            float dt = std::min(.05f, std::chrono::duration<float>(now - previousTime).count());
            previousTime = now;
            if (state.minimized)
            {
                // 再生中の音を停止する。
                audio.Stop();
                WaitMessage();
                continue;
            }
            if (state.resized)
            {
                renderer.Resize(state.width, state.height);
                state.resized = false;
            }
            // コントローラーの状態を1フレームに1回読み込む。以降の Held / Press はこの状態を使う。
            Gamepad::Poll();
            bool active = GetForegroundWindow() == window;
            bool escape = input.Press(VK_ESCAPE, active), use = input.Press('E', active),
                restart = input.Press('R', active), title = input.Press('T', active),
                quit = input.Press('Q', active);
            bool report = input.Press('G', active);
            bool light = input.Press('F', active), left = input.Press(VK_LEFT, active),
                right = input.Press(VK_RIGHT, active), click = input.Press(VK_LBUTTON, active);
            // コントローラー：RTでライトを向けて幽霊をひるませる（左クリックと同じ効果）。
            // 監視カメラ中のクリックはマウス位置で左右を決めるため、RTはclickとは別に扱う。
            bool padFlash = active && Gamepad::Pressed(Gamepad::RT);
            // コントローラー：監視カメラ中は十字キーに加え、左スティック左右・LB/RBでも切り替える。
            if (active && monitor)
            {
                left = left || Gamepad::Pressed(Gamepad::StickLeft | Gamepad::LB);
                right = right || Gamepad::Pressed(Gamepad::StickRight | Gamepad::RB);
            }
            // 最後の演出中は再挑戦・タイトル・終了を受け付けない
            if (endingTimer >= 0 && endingTimer < TensionSettings::EndingSeconds)
                restart = title = quit = false;
            if (escape && !night.Finished())
            {
                night.paused = !night.paused;
                // 再生中の音を停止する。
                audio.Stop();
                // 一時停止中にコントローラーの振動が続かないよう止める。
                Gamepad::StopRumble();
                looking = false;
            }
            if ((night.Finished() || night.paused) && quit)
            {
                // ウィンドウを破棄して終了メッセージを発生させる。
                DestroyWindow(window);
                continue;
            }
            if (night.Finished() && restart)
            {
                reset();
                // 変更した配置からステージの描画用頂点を作り直す。
                renderer.RefreshStage(stage);
                // 再生中の音を停止する。
                audio.Stop();
            }
            if ((night.Finished() || night.paused) && title)
            {
                // 再生中の音を停止する。
                audio.Stop();
                if (!StartScreen::Show(window, showCommand, renderer))
                {
                    // ウィンドウを破棄して終了メッセージを発生させる。
                    DestroyWindow(window);
                    continue;
                }
                reset();
                // 変更した配置からステージの描画用頂点を作り直す。
                renderer.RefreshStage(stage);
                previousTime = std::chrono::steady_clock::now();
            }
            if (input.Press(VK_F1, active))
                panel.visible = !panel.visible;
            bool safeRoom = BuildingSystems::InSecurityRoom(eye);
            bool playing = active && !night.paused && !night.Finished() && !(panel.visible && panel.freeze);
            std::wstring prompt;
            if (playing)
            {
                if (panel.visible)
                {
                    use = left = right = click = report = false;
                    padFlash = false;
                }
                safeRoom = BuildingSystems::InSecurityRoom(eye);
                if (safeRoom)
                {
                    ghostActive = false;
                    assault = false;
                    ghost.caught = false;
                }
                if (light)
                    flashlight = !flashlight;
                if (monitor && (left || right || click))
                {
                    int direction = left ? -1 : 1;
                    if (click)
                    {
                        POINT mouse;
                        // マウスの画面上の座標を取得する。
                        GetCursorPos(&mouse);
                        // 画面全体の座標をウィンドウ内座標へ変換する。
                        ScreenToClient(window, &mouse);
                        direction = mouse.x < static_cast<int>(state.width) / 2 ? -1 : 1;
                    }
                    camera = (camera + direction + 6) % 6;
                }
                if (!monitor)
                {
                    POINT mouse;
                    // マウスの画面上の座標を取得する。
                    GetCursorPos(&mouse);
                    bool drag = !panel.visible && Held(VK_RBUTTON);
                    if (drag)
                    {
                        if (looking)
                        {
                            // 左右の向き（ラジアン）を、右辺の値だけ増やす。
                            yaw += (mouse.x - previousMouse.x) * .003f;
                            // 値を指定した最小値から最大値の範囲へ収める。
                            pitch = std::clamp(pitch - (mouse.y - previousMouse.y) * .003f, -1.35f, 1.35f);
                        }
                        RECT client;
                        // ウィンドウの描画可能な内側の大きさを取得する。
                        GetClientRect(window, &client);
                        POINT center{client.right / 2, client.bottom / 2};
                        // ウィンドウ内座標を画面全体の座標へ変換する。
                        ClientToScreen(window, &center);
                        // マウス位置を指定座標へ移動する。
                        SetCursorPos(center.x, center.y);
                        previousMouse = center;
                    }
                    looking = drag;
                    // コントローラー：右スティックで視点を回す（右ドラッグと同じ向きの変化）。
                    if (!panel.visible)
                    {
                        yaw += Gamepad::RightX() * Gamepad::LookSpeedX * dt;
                        pitch = std::clamp(pitch + Gamepad::RightY() * Gamepad::LookSpeedY * dt, -1.35f, 1.35f);
                    }
                    auto before = eye;
                    if (!hidden && !panel.visible)
                        PlayerController::Move(stage, eye, yaw, dt * (Held(VK_CONTROL) ? .5f : 1));
                    eye.y = hidden ? .85f : Held(VK_CONTROL) ? 1.0f : 1.65f;
                    // stepを、右辺の値だけ増やす。
                    step += BuildingSystems::Distance(before, eye);
                    if (step > 1)
                    {
                        step = 0;
                        // 指定した効果音を位置と音量条件に合わせて再生する。
                        audio.Play(AudioSystem::Cue::PlayerStep, eye, eye, yaw);
                        if (ghostActive && !hidden)
                            // 音源の位置を敵へ知らせ、調査する条件を判定する。
                            ghost.Hear(eye, Held(VK_SHIFT) ? 5.0f : 2.0f);
                    }
                }
                // 直前の条件が成立しなかった場合の処理を行う。
                else
                    looking = false;
                bool nearMonitor = BuildingSystems::Distance(eye, {15, 0, 3.8f}) < 2.6f;
                int door = building.NearbyDoor(eye), focus = anomalies.Focus(stage, eye);
                int checkpoint = duty.Focus(stage, eye);
                // 対象を切り替えても長押し進捗を引き継がない
                int target = hidden || monitor || nearMonitor || panel.visible ? -1 : focus >= 0 ? focus : checkpoint >= 0 ? 10 + checkpoint : -1;
                if (target != repairTarget || target < 0) repair = 0;
                repairTarget = target;
                if (report && nearMonitor && duty.Ready() && anomalies.ActiveCount() == 0)
                    night.dutyFiled = true;
                bool nearHide = false;
                for (auto pos : building.hiding)
                    if (BuildingSystems::Distance(eye, pos) < 1.8f)
                        nearHide = true;
                if (hidden)
                {
                    prompt = L"隠れています / E：外へ出る";
                    if (use)
                        hidden = false;
                }
                // 前の条件が不成立の場合に、次の条件を確認する。
                else if (monitor)
                {
                    prompt = duty.Ready() && !night.dutyFiled ? L"G：点検報告 / Tab：巡回記録" : L"Tab：巡回記録";
                    if (use)
                        monitor = false;
                }
                // 前の条件が不成立の場合に、次の条件を確認する。
                else if (nearMonitor)
                {
                    prompt = night.dutyFiled ? L"報告済 / E：監視 / Tab：巡回記録" : duty.Ready() && anomalies.ActiveCount() == 0 ? L"G：点検結果を報告 / E：監視" : L"E：監視 / Tab：巡回記録";
                    if (use)
                        monitor = true;
                }
                // 前の条件が不成立の場合に、次の条件を確認する。
                else if (focus >= 0)
                {
                    prompt = L"E長押し：" + std::wstring(anomalies.Name(focus));
                    if (!panel.visible && Held('E'))
                        // repairを、右辺の値だけ増やす。
                        repair += dt;
                    // 直前の条件が成立しなかった場合の処理を行う。
                    else
                        repair = 0;
                    // promptを、右辺の値だけ増やす。

                    // 作業音は敵に位置を知らせる 長押し中は周囲の気配を聞く判断が必要
                    if (repair > 0 && ghostActive) ghost.Hear(eye, TensionSettings::RepairNoiseRange);
                    if (repair >= 2)
                    {
                        // 異変を解決済みにして回復と次回発生時刻を更新する。
                        anomalies.Resolve(stage, night, focus);
                        // 変更した配置からステージの描画用頂点を作り直す。
                        renderer.RefreshStage(stage);
                        repair = 0;
                    }
                }
                // 前の条件が不成立の場合に、次の条件を確認する。
                else if (checkpoint >= 0) {
                    prompt = L"E長押し：" + std::wstring(GuardDuty::Names[checkpoint]);
                    repair = !panel.visible && Held('E') ? repair + dt : 0;
                    if (repair >= 2) { duty.checked[checkpoint] = true; repair = 0; }
                }
                else if (door >= 0)
                {
                    prompt = L"E：ドアを開閉";
                    if (use &&
                        // 扉の開閉状態と描画・衝突に使う位置を切り替える。
                        building.Toggle(
                            stage, door, eye,
                            ghostActive ? ghost.position : DirectX::XMFLOAT3{-100, 0, -100}))
                    {
                        // 変更した配置からステージの描画用頂点を作り直す。
                        renderer.RefreshStage(stage);
                        // 初期配置や経路など、後から利用するデータを構築する。
                        navigation.Build(stage);
                        // 指定した効果音を位置と音量条件に合わせて再生する。
                        audio.Play(AudioSystem::Cue::Repair, building.doors[door].closed, eye, yaw);
                    }
                }
                // 前の条件が不成立の場合に、次の条件を確認する。
                else if (nearHide)
                {
                    bool watched = ghostActive && ghost.state == EnemyController::State::Chase &&
                                   // 始点と終点の間を遮る壁・家具があるか調べる。
                                   ClearSight(stage, {ghost.position.x, 1.65f, ghost.position.z}, eye);
                    prompt = watched ? L"見られています。視線を切ってから隠れてください" : L"E：物陰に隠れる";
                    if (use && !watched)
                        hidden = true;
                }
                // 直前の条件が成立しなかった場合の処理を行う。
                else
                    repair = 0;
                // ジャンプスケア：起こす時刻はランダムに決め、予測されないようにする
                // 安全な監視室・監視カメラ中・隠れている間は起こさない
                if (scareTimer < 0 && !panel.visible && !monitor && !hidden && !BuildingSystems::InSecurityRoom(eye) &&
                    night.elapsed >= nextScare && !night.Finished())
                    startScare();
                // 監視カメラのジャンプスケア：恐怖度70%超かつAM 3:00以降、カメラ映像を見ている間にランダムで起こす
                if (monitor && scareTimer < 0 && !panel.visible && night.fear > TensionSettings::MonitorScareFear &&
                    night.elapsed >= NightShift::GameSeconds(TensionSettings::MonitorScareFromMinutes))
                {
                    monitorScareWait -= dt;
                    if (monitorScareWait <= 0)
                    {
                        startScare();
                        monitorScareWait = TensionSettings::MonitorScareWait + static_cast<float>(random() % (TensionSettings::MonitorScareRandom + 1));
                    }
                }
                bool wasVisible = apparition.Visible();
                // 経過時間を使って状態を1フレーム分進める。
                apparition.Update(
                    stage, night.elapsed, night.fear, dt, eye, yaw, pitch,
                    !monitor && !hidden && !BuildingSystems::InSecurityRoom(eye));
                // 人影が現れた瞬間に一度だけ加算。毎フレーム重複して増やさない。
                if (!wasVisible && apparition.Visible())
                {
                    // 見逃しにくいよう出現位置から短い音を鳴らす 頻度増加分だけ恐怖加算を抑える
                    audio.Play(AudioSystem::Cue::Presence, apparition.position, eye, yaw);
                    // コントローラー：人影の出現を弱い振動でも知らせる。
                    Gamepad::Rumble(.25f, .15f, .25f);
                    night.AddFear(3);
                }
                safeRoom = BuildingSystems::InSecurityRoom(eye);
                if (safeRoom)
                {
                    ghostActive = false;
                    assault = false;
                    ghost.caught = false;
                }
                // 経過時間を使って状態を1フレーム分進める。
                night.Update(dt, safeRoom, safeRoom ? 0 : anomalies.Neglected(night.elapsed));
                float safeFear = night.fear;
                if (anomalies.Update(stage, night, monitor ? building.cameras[camera].eye : eye))
                    // 変更した配置からステージの描画用頂点を作り直す。
                    renderer.RefreshStage(stage);
                if (safeRoom)
                    night.fear = safeFear;
                // doorPulseを、右辺の値だけ減らす。
                // 停電の点滅は等間隔にせず 短い明転と長めの暗転を混ぜる
                flickerTimer -= dt;
                if (flickerTimer <= 0) {
                    flickerTimer = .3f + (random() % 150) * .01f;
                    flickerLight = random() % 4 == 0 ? .55f : .06f;
                }
                doorPulse -= dt;
                if (anomalies.events[1].active && doorPulse <= 0)
                {
                    doorPulse = 7 + static_cast<float>(random() % 12);
                    // 異変の発生地点に近い扉だけが自動開閉する。
                    size_t nearest = 0;
                    float best = 1000;
                    for (size_t i = 0; i < building.doors.size(); ++i)
                    {
                        float d =
                            BuildingSystems::Distance(building.doors[i].closed, anomalies.events[1].position);
                        if (d < best)
                        {
                            best = d;
                            nearest = i;
                        }
                    }
                    if (building.Toggle(
                            stage, nearest, eye,
                            ghostActive ? ghost.position : DirectX::XMFLOAT3{-100, 0, -100}))
                    {
                        // 変更した配置からステージの描画用頂点を作り直す。
                        renderer.RefreshStage(stage);
                        // 初期配置や経路など、後から利用するデータを構築する。
                        navigation.Build(stage);
                        // 指定した効果音を位置と音量条件に合わせて再生する。
                        audio.Play(AudioSystem::Cue::Repair, building.doors[nearest].closed, eye, yaw);
                    }
                }
                // 聞こえない遠方を抽選せず 3〜5m先の空間から気配を鳴らす
                // 修理タスクは増やさないため 監視室へ帰る余裕は維持できる
                presenceDim = std::max(0.f, presenceDim - dt);
                ambient -= dt;
                if (ambient <= 0)
                {
                    ambient = TensionSettings::AmbientInterval + static_cast<float>(random() % 8);
                    if (!safeRoom && !monitor && !ghostActive && !apparition.Visible())
                    {
                        float angle = yaw + (random() % 2 ? 1.4f : -1.4f);
                        float distance = 3.f + float(random() % 3);
                        DirectX::XMFLOAT3 source{eye.x + std::sin(angle)*distance, eye.y,
                                                eye.z + std::cos(angle)*distance};
                        int sound = static_cast<int>(random() % 2);
                        if (sound == previousSound) sound = 1 - sound;
                        previousSound = sound;
                        audio.Play(sound == 0 ? AudioSystem::Cue::Footstep : AudioSystem::Cue::Presence,
                                   source, eye, yaw, !ClearSight(stage, eye, source));
                        presenceDim = .3f; // 激しい連続点滅にせず 一度だけ照度を落とす
                    }
                }
                flashCooldown = std::max(0.0f, flashCooldown - dt);
                contactCooldown = std::max(0.0f, contactCooldown - dt);
                stun = std::max(0.0f, stun - dt);
                // 3分以降に2回出現。放置で異常度が高いと追加遭遇が発生する。
                if (night.fear >= 100 && !assault && !safeRoom)
                {
                    assault = true;
                    ghostActive = true;
                    ghostSeen = true;
                    ghostLife = 0;
                    // 状態を開始時の値へ戻す。
                    ghost.Reset();
                    // 同じ歩行領域の到達可能な地点を選び、壁内や目前への出現を避ける。
                    float best = 10000;
                    for (const auto &point : EnemyController::PatrolPoints)
                    {
                        float distance = BuildingSystems::Distance(point, eye);
                        auto route = navigation.Route(point, eye);
                        if (!BuildingSystems::InSecurityRoom(point) && distance >= 6 && !route.empty() &&
                            BuildingSystems::Distance(route.back(), eye) < 1.5f && distance < best)
                        {
                            ghost.position = point;
                            best = distance;
                        }
                    }
                    monitor = false;
                    hidden = false;
                    // 指定した効果音を位置と音量条件に合わせて再生する。
                    audio.Play(AudioSystem::Cue::Alert, ghost.position, eye, yaw);
                }
                if (ghostActive)
                {
                    if (assault)
                        // 音源の位置を敵へ知らせ、調査する条件を判定する。
                        ghost.Hear(eye, 1000);
                    // ghostLifeを、右辺の値だけ増やす。
                    ghostLife += dt;
                    auto ghostEye = ghost.position;
                    ghostEye.y = 1.65f;
                    float distance = BuildingSystems::Distance(eye, ghost.position);
                    // 始点と終点の間を遮る壁・家具があるか調べる。
                    bool sight = ClearSight(stage, eye, ghostEye);
                    // 角度から正弦を求め、向きを移動方向へ変換する。
                    float alignment = (std::sin(yaw) * (ghost.position.x - eye.x) +
                                       // 角度から余弦を求め、向きを移動方向へ変換する。
                                       std::cos(yaw) * (ghost.position.z - eye.z)) /
                                      std::max(.01f, distance);
                    if (!ghostSeen && sight && distance < 12 && alignment > .4f && !monitor)
                    {
                        // 恐怖度を増減し、0〜100に収める。
                        night.AddFear(15);
                        ghostSeen = true;
                    }
                    if ((click || padFlash) && !monitor && flashlight && flashCooldown <= 0 && distance < 8 &&
                        alignment > .85f && sight)
                    {
                        stun = 2;
                        flashCooldown = 12;
                        // 指定した効果音を位置と音量条件に合わせて再生する。
                        audio.Play(AudioSystem::Cue::Alert, ghost.position, eye, yaw);
                    }
                    // 隠れた位置はAIに渡さない。最後に見た地点からの探索を継続させる。
                    auto beforeGhost = ghost.position;
                    if (stun <= 0 && ghostLife > 2)
                        // 経過時間を使って状態を1フレーム分進める。
                        ghost.Update(stage, navigation, hidden ? DirectX::XMFLOAT3{-100, 1, -100} : eye, dt);
                    if (BuildingSystems::InSecurityRoom(ghost.position))
                        ghost.position = beforeGhost;
                    if (ghost.state == EnemyController::State::Chase && !hidden)
                        // 恐怖度を増減し、0〜100に収める。
                        night.AddFear(4 * dt);
                    if (ghost.caught)
                    {
                        ghost.caught = false;
                        if (contactCooldown <= 0)
                        {
                            if (assault)
                                night.attacked = true;
                            // 直前の条件が成立しなかった場合の処理を行う。
                            else
                                // 恐怖度を増減し、0〜100に収める。
                                night.AddFear(35);
                            contactCooldown = 5;
                            // コントローラー：幽霊に触れられた瞬間に強く振動させる。
                            Gamepad::Rumble(1.0f, .8f, .6f);
                            // 触れられた瞬間も幽霊の顔を見せる
                            startScare();
                            stun = 1.5f;
                        }
                    }
                    if (ghost.footstep)
                        // 指定した効果音を位置と音量条件に合わせて再生する。
                        audio.Play(AudioSystem::Cue::Footstep, ghost.position, eye, yaw, !sight);
                    // 探索終了・遭遇上限時間で消失。次の出現まで十分な間を空ける。
                    if (!assault &&
                        (ghostLife > 55 || (ghostLife > 20 && ghost.state == EnemyController::State::Patrol)))
                    {
                        ghostActive = false;
                        nextGhost = night.elapsed + 45;
                    }
                    // 幽霊が扉の前に来た場合は開ける。経路も更新する。
                    int gd = building.NearbyDoor(ghost.position);
                    if (gd >= 0 && !building.doors[gd].open &&
                        // 扉の開閉状態と描画・衝突に使う位置を切り替える。
                        building.Toggle(stage, gd, eye, ghost.position))
                    {
                        // 変更した配置からステージの描画用頂点を作り直す。
                        renderer.RefreshStage(stage);
                        // 初期配置や経路など、後から利用するデータを構築する。
                        navigation.Build(stage);
                    }
                }
                if (assault && night.fear < 80)
                {
                    assault = false;
                    ghostActive = false;
                    nextGhost = night.elapsed + 45;
                }
                // hauntingSoundを、右辺の値だけ減らす。
                hauntingSound -= dt;
                if (anomalies.events[5].active && hauntingSound <= 0)
                {
                    // 指定した効果音を位置と音量条件に合わせて再生する。
                    audio.Play(AudioSystem::Cue::Presence, anomalies.events[5].position, eye, yaw);
                    hauntingSound = 4.5f;
                }
                // breathを、右辺の値だけ減らす。
                breath -= dt;
                if (night.fear >= 50 && breath <= 0)
                {
                    // 指定した効果音を位置と音量条件に合わせて再生する。
                    audio.Play(AudioSystem::Cue::Presence, eye, eye, yaw);
                    breath = night.fear >= 80 ? 1 : 2.4f;
                }
                // 動く物体は非衝突の異変用オブジェクト。静的な部屋の壁は移動しない。
                // animationTickを、右辺の値だけ増やす。
                animationTick += dt;
                if (animationTick > .2f)
                {
                    animationTick = 0;
                    auto &e = anomalies.events[2];
                    if (e.active)
                    {
                        // 角度から正弦を求め、向きを移動方向へ変換する。
                        stage.boxes[e.box].position.x = e.position.x + std::sin(night.elapsed * 2) * .5f;
                        // 変更した配置からステージの描画用頂点を作り直す。
                        renderer.RefreshStage(stage);
                    }
                }
                if (night.Finished())
                    // 再生中の音を停止する。
                    audio.Stop();
            }
            // 直前の条件が成立しなかった場合の処理を行う。
            else
            {
                looking = false;
                // ジャンプスケアと最後の演出の音・振動は途中で切らない
                if (scareTimer < 0 && (endingTimer < 0 || endingTimer >= TensionSettings::EndingSeconds))
                {
                    // 再生中の音を停止する。
                    audio.Stop();
                    // 一時停止・結果画面ではコントローラーの振動を止める。
                    Gamepad::StopRumble();
                }
            }
            // 開発用調整画面（F1）の「最後の演出を試す」：報告していない状態で朝6時にする
            if (panel.requestEnding)
            {
                panel.requestEnding = false;
                if (!night.Finished())
                {
                    night.dutyFiled = false;
                    night.elapsed = NightShift::Duration;
                    panel.visible = false;
                }
            }
            // 異変を修正できないまま朝6時を迎えた（襲撃での敗北は除く）：最後の演出を始める
            if (endingTimer < 0 && night.Failed() && !night.attacked)
            {
                endingTimer = 0;
                monitor = false;
                scareTimer = -1;
                night.fear = 100;
                audio.Stop();
                Gamepad::Rumble(.4f, .2f, 1.2f);
            }
            if (endingTimer >= 0 && endingTimer < TensionSettings::EndingSeconds)
            {
                const float before = endingTimer;
                endingTimer = std::min(TensionSettings::EndingSeconds, endingTimer + dt);
                // 幽霊が現れる瞬間に、正面から息遣いを鳴らす
                if (before < TensionSettings::EndingGhostAt && endingTimer >= TensionSettings::EndingGhostAt)
                    audio.Play(AudioSystem::Cue::Presence, {eye.x + std::sin(yaw) * 3, eye.y, eye.z + std::cos(yaw) * 3}, eye, yaw);
                if (before < TensionSettings::EndingScareAt && endingTimer >= TensionSettings::EndingScareAt)
                    startScare();
            }
            // ジャンプスケアの進行。一時停止したら消す
            if (scareTimer >= 0)
            {
                scareTimer = night.paused ? -1.0f : scareTimer + dt;
                if (scareTimer > TensionSettings::JumpScareSeconds)
                    scareTimer = -1;
            }
            // 開発用調整画面（F1）の「ジャンプスケアを試す」
            if (panel.requestScare)
            {
                panel.requestScare = false;
                startScare();
            }
            draw(prompt);
            // 描画した画像をウィンドウへ表示する。
            renderer.Present(panel.vsync);
        }
        return 0;
    }
    // 発生した例外を受け取り、エラー表示や後片付けを行う。
    catch (const std::exception &error)
    {
        if (capture)
            std::ofstream("capture-error.txt") << error.what();
        // 直前の条件が成立しなかった場合の処理を行う。
        else
            MessageBoxA(window, error.what(), "AfterimageWatch", MB_ICONERROR);
        if (IsWindow(window))
            // ウィンドウを破棄して終了メッセージを発生させる。
            DestroyWindow(window);
        return 1;
    }
}
