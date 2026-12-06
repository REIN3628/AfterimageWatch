// 【このファイルの役割】ウィンドウとゲーム全体の更新。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// このファイルで使用する宣言を "GameApp.h" から読み込む。
#include "GameApp.h"
// このファイルで使用する宣言を "../Audio/AudioSystem.h" から読み込む。
#include "../Audio/AudioSystem.h"
// このファイルで使用する宣言を "../Enemy/EnemyController.h" から読み込む。
#include "../Enemy/EnemyController.h"
// このファイルで使用する宣言を "../Gameplay/AnomalySystem.h" から読み込む。
#include "../Gameplay/AnomalySystem.h"
// このファイルで使用する宣言を "../Gameplay/Apparition.h" から読み込む。
#include "../Gameplay/Apparition.h"
// このファイルで使用する宣言を "../Graphics/TextOverlay.h" から読み込む。
#include "../Graphics/TextOverlay.h"
// このファイルで使用する宣言を "../Player/PlayerController.h" から読み込む。
#include "../Player/PlayerController.h"
// このファイルで使用する宣言を "../UI/DeveloperPanel.h" から読み込む。
#include "../UI/DeveloperPanel.h"
// このファイルで使用する宣言を "../UI/StartScreen.h" から読み込む。
#include "../UI/StartScreen.h"
// このファイルで使用する宣言を "GameWindow.h" から読み込む。
#include "GameWindow.h"
// このファイルで使用する宣言を <cassert> から読み込む。
#include <cassert>
// このファイルで使用する宣言を <chrono> から読み込む。
#include <chrono>
// このファイルで使用する宣言を <sstream> から読み込む。
#include <sstream>
// このファイルで使用する宣言を <string_view> から読み込む。
#include <string_view>

// この範囲の名前をまとめ、他の機能と名前が衝突するのを防ぐ。
namespace
// ここから処理・データのまとまりを開始する。
{
// 押した瞬間だけ反応する操作と、押している間の移動を分ける。
// Held関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
bool Held(int key)
// ここから処理・データのまとまりを開始する。
{
    // 計算した (GetAsyncKeyState(key) & 0x8000) != 0 を呼び出し元へ返す。
    return (GetAsyncKeyState(key) & 0x8000) != 0;
    // ここまでで処理・データのまとまりを閉じる。
}
// 関連する値や処理、状態の名前をひとつの型として定義する。
class Input
// ここから処理・データのまとまりを開始する。
{
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::array<bool, 256> previous{};

    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // Press関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool Press(int key, bool active)
    // ここから処理・データのまとまりを開始する。
    {
        // nowという名前の作業用データを用意する。右辺の値を初期値として設定する。
        bool now = active && Held(key);
        // pressedという名前の作業用データを用意する。右辺の値を初期値として設定する。
        bool pressed = now && !previous[key];
        // previous[key]を、右辺の値へ更新する。
        previous[key] = now;
        // 計算した pressed を呼び出し元へ返す。
        return pressed;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
};
// 直前のまとまりを閉じ、続く宣言や処理につなげる。
} // namespace
// RunGame関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
int RunGame(HINSTANCE instance, PWSTR command, int showCommand)
// ここから処理・データのまとまりを開始する。
{
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    HWND window = nullptr;
    // captureという名前の作業用データを用意する。右辺の値を初期値として設定する。
    const bool capture = std::wstring_view(command).find(L"--capture") != std::wstring_view::npos;
    // 失敗時の例外を捕捉できる範囲で処理を開始する。
    try
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        WindowState state;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        WNDCLASSW wc{};
        // wc.lpfnWndProcを、右辺の値へ更新する。
        wc.lpfnWndProc = WindowProcedure;
        // wc.hInstanceを、右辺の値へ更新する。
        wc.hInstance = instance;
        // wc.lpszClassNameを、右辺の値へ更新する。
        wc.lpszClassName = L"AfterimageWatchV4";
        // wc.hCursorを、右辺の値へ更新する。
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        // RegisterClassWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        RegisterClassW(&wc);
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        RECT rect{0, 0, 1280, 720};
        // AdjustWindowRectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
        // Windowsのウィンドウを、右辺の値へ更新する。
        window =
            // ゲーム表示用のWindowsウィンドウを作る。
            CreateWindowW(
                wc.lpszClassName, L"残像監視室", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                rect.right - rect.left, rect.bottom - rect.top, nullptr, nullptr, instance, &state);
        // 条件 (!window) が成立すると、続く処理へ進む。
        if (!window)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Window creation failed");
        // 条件 (!capture && !StartScreen::Show(window, showCommand)) が成立すると、続く処理へ進む。
        if (!capture && !StartScreen::Show(window, showCommand))
        // ここから処理・データのまとまりを開始する。
        {
            // ウィンドウを破棄して終了メッセージを発生させる。
            DestroyWindow(window);
            // 計算した 0 を呼び出し元へ返す。
            return 0;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        Apparition apparition;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        Stage stage;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        BuildingSystems building;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        NightShift night;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        AnomalySystem anomalies;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        Navigation navigation;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        EnemyController ghost;
        // randomを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        std::mt19937 random(capture ? 19u : std::random_device{}());
        // プレイヤーの視点位置を用意する。右辺の値を初期値として設定する。
        DirectX::XMFLOAT3 eye = stage.Spawn();
        // 左右の向き（ラジアン）を用意する。右辺の値を初期値として設定する。
        float yaw = 3.14159f, pitch = 0;
        // 懐中電灯の点灯状態を用意する。右辺の値を初期値として設定する。
        bool flashlight = true, monitor = false, hidden = false, looking = false, ghostActive = false,
             // ghostSeenを、右辺の値へ更新する。
            ghostSeen = false;
        // 選択中の監視カメラを用意する。右辺の値を初期値として設定する。
        int camera = 0, encounters = 0, previousSound = -1;
        // 襲撃状態を用意する。右辺の値を初期値として設定する。
        bool assault = false;
        // hauntingSoundという名前の作業用データを用意する。右辺の値を初期値として設定する。
        float hauntingSound = 0;
        // ghostLifeという名前の作業用データを用意する。右辺の値を初期値として設定する。
        float ghostLife = 0, stun = 0, flashCooldown = 0, contactCooldown = 0, nextGhost = 185, ambient = 18,
              // breathを、右辺の値へ更新する。
            breath = 0, step = 0, repair = 0, animationTick = 0, doorPulse = 5;
        // resetという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto reset = [&] {
            // 状態を開始時の値へ戻す。
            apparition.Reset(random());
            // 部屋・壁・家具の情報を、右辺の値へ更新する。
            stage = Stage();
            // 初期配置や経路など、後から利用するデータを構築する。
            building.Build(stage);
            // 初期配置や経路など、後から利用するデータを構築する。
            anomalies.Build(stage, random);
            // 初期配置や経路など、後から利用するデータを構築する。
            navigation.Build(stage);
            // fearRateという名前の作業用データを用意する。右辺の値を初期値として設定する。
            float fearRate = night.explorationFear;
            // nightを、右辺の値へ更新する。
            night = NightShift();
            // night.explorationFearを、右辺の値へ更新する。
            night.explorationFear = fearRate;
            // 状態を開始時の値へ戻す。
            ghost.Reset();
            // プレイヤーの視点位置を、右辺の値へ更新する。
            eye = stage.Spawn();
            // 左右の向き（ラジアン）を、右辺の値へ更新する。
            yaw = 3.14159f;
            // 上下の向き（ラジアン）を、右辺の値へ更新する。
            pitch = 0;
            // 監視画面を操作中かを、右辺の値へ更新する。
            monitor = hidden = ghostActive = ghostSeen = false;
            // 襲撃状態を、右辺の値へ更新する。
            assault = false;
            // hauntingSoundを、右辺の値へ更新する。
            hauntingSound = 0;
            // encountersを、右辺の値へ更新する。
            encounters = 0;
            // ghostLifeを、右辺の値へ更新する。
            ghostLife = stun = flashCooldown = contactCooldown = repair = step = 0;
            // nextGhostを、右辺の値へ更新する。
            nextGhost = 185;
            // ambientを、右辺の値へ更新する。
            ambient = 18;
            // 懐中電灯の点灯状態を、右辺の値へ更新する。
            flashlight = true;
            // ここまでで処理・データのまとまりを閉じる。
        };
        // resetを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        reset();
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        Renderer renderer;
        // 使用するリソースや初期状態を準備する。
        renderer.Initialize(window, stage, capture);
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        DeveloperPanel panel;
        // 使用するリソースや初期状態を準備する。
        panel.Initialize(window, renderer.Device(), renderer.Context());
        // 条件 (!capture) が成立すると、続く処理へ進む。
        if (!capture)
            // 保存した調整値を読み込む。
            panel.Load(anomalies, night);
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        TextOverlay hud;
        // 使用するリソースや初期状態を準備する。
        hud.Initialize(renderer.Device());
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        AudioSystem audio;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        Input input;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        POINT previousMouse{};
        // drawという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto draw = [&](const std::wstring &prompt) {
            // 今回の処理や画面の開始準備をする。
            panel.Begin();
            // viewEyeという名前の作業用データを用意する。右辺の値を初期値として設定する。
            auto viewEye = eye;
            // viewYawという名前の作業用データを用意する。右辺の値を初期値として設定する。
            float viewYaw = yaw, viewPitch = pitch;
            // 条件 (monitor) が成立すると、続く処理へ進む。
            if (monitor)
            // ここから処理・データのまとまりを開始する。
            {
                // cという名前の作業用データを用意する。右辺の値を初期値として設定する。
                auto c = building.cameras[camera];
                // viewEyeを、右辺の値へ更新する。
                viewEye = c.eye;
                // viewYawを、右辺の値へ更新する。
                viewYaw = c.yaw;
                // viewPitchを、右辺の値へ更新する。
                viewPitch = c.pitch;
                // ここまでで処理・データのまとまりを閉じる。
            }
            // shakeという名前の作業用データを用意する。右辺の値を初期値として設定する。
            const float shake =
                // 角度から正弦を求め、向きを移動方向へ変換する。
                night.fear >= 50 ? std::sin(night.elapsed * 13) * .003f * (night.fear / 50) : 0;
            // renderer.roomLightを、右辺の値へ更新する。
            renderer.roomLight =
                // 角度から正弦を求め、向きを移動方向へ変換する。
                anomalies.PowerOut() ? (std::sin(night.elapsed * 17) > 0.8f ? .6f : .06f) : 1;
            // renderer.roomLightを、右辺の値で乗算する。
            renderer.roomLight *= panel.brightness;
            // 現在の状態を画面に描く。
            renderer.Draw(viewEye, viewYaw + shake, viewPitch, flashlight && !monitor);
            // 条件 (ghostActive) が成立すると、続く処理へ進む。
            if (ghostActive)
                // 人影の頂点を指定位置と向きで描く。
                renderer.DrawEnemy(ghost.position, ghost.yaw);
            // 条件 (apparition.Visible() && !monitor && !night.Finished()) が成立すると、続く処理へ進む。
            if (apparition.Visible() && !monitor && !night.Finished())
                // 人影の頂点を指定位置と向きで描く。
                renderer.DrawEnemy(apparition.position, apparition.facing);
            // 条件 (anomalies.events[4].active && !BuildingSystems::InSecurityRoom(anomalies.events[4].position)) が成立すると、続く処理へ進む。
            if (anomalies.events[4].active && !BuildingSystems::InSecurityRoom(anomalies.events[4].position))
            // ここから処理・データのまとまりを開始する。
            {
                // pointという名前の作業用データを用意する。右辺の値を初期値として設定する。
                auto point = anomalies.events[4].position;
                // point.yを、右辺の値へ更新する。
                point.y = 0;
                // 人影の頂点を指定位置と向きで描く。
                renderer.DrawEnemy(point, 3.14159f);
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 条件 (!BuildingSystems::InSecurityRoom(viewEye) && monitor && anomalies.CameraFault() && が成立すると、続く処理へ進む。
            if (!BuildingSystems::InSecurityRoom(viewEye) && monitor && anomalies.CameraFault() &&
                // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                static_cast<int>(night.elapsed * 3) % 5 == 0)
                // 人影の頂点を指定位置と向きで描く。
                renderer.DrawEnemy(
                    {viewEye.x + std::sin(viewYaw) * 3, 0, viewEye.z + std::cos(viewYaw) * 3},
                    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                    viewYaw + 3.14f);
            // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
            std::wostringstream top;
            // Clockを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            top << night.Clock() << L"   恐怖 " << static_cast<int>(night.fear)
                << L"%   異常度 "
                // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                << static_cast<int>(night.abnormal) << L"%\n";
            // 条件 (monitor) が成立すると、続く処理へ進む。
            if (monitor)
                // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                top << L"CAM 0" << camera + 1 << L" / "
                    << building.cameras[camera].name
                    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                    << L"    左右の矢印または画面左右クリックで切替 / Eで戻る";
            // 直前の条件が成立しなかった場合の処理を行う。
            else
                // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                top << L"異変を現場で解決して、AM 6:00まで生存する    解決 "
                    << night.resolved
                    // ActiveCountを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                    << L"件   発生中 " << anomalies.ActiveCount() << L"件";
            // centerという名前の作業用データを用意する。後続の処理でこの値を利用する。
            std::wstring center;
            // 条件 (night.Won()) が成立すると、続く処理へ進む。
            if (night.Won())
                // centerを、右辺の値へ更新する。
                center = L"勤務終了  AM 6:00\n生存成功\n\nR：再挑戦   T：タイトル";
            // 前の条件が不成立の場合に、次の条件を確認する。
            else if (night.Failed())
                // centerを、右辺の値へ更新する。
                center = L"GAME OVER\n" + night.Clock() + L"\n\nR：再挑戦   T：タイトル";
            // 前の条件が不成立の場合に、次の条件を確認する。
            else if (night.paused)
                // centerを、右辺の値へ更新する。
                center = L"一時停止\nEsc：再開\nT：タイトル   Q：終了";
            // 前の条件が不成立の場合に、次の条件を確認する。
            else if (monitor && anomalies.CameraFault() && static_cast<int>(night.elapsed) % 6 < 2)
                // centerを、右辺の値へ更新する。
                center = L"映像障害\n現場で通信装置を調査してください";
            // bottomという名前の作業用データを用意する。右辺の値を初期値として設定する。
            std::wstring bottom =
                // std::wstringを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                (assault ? std::wstring(L"襲撃中！ 接触を避け、異変を解決して恐怖を80%未満へ下げる")
                         // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                         : prompt) +
                // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                L"\nShift 走る / Ctrl しゃがむ / F ライト / 左クリック ひるませる / Esc ポーズ";
            // 現在の状態を画面に描く。
            hud.Draw(renderer.Context(), top.str(), bottom, center, night.fear, monitor, night.elapsed);
            // 現在の状態を画面に描く。
            panel.Draw(anomalies, night);
            // ここまでで処理・データのまとまりを閉じる。
        };
        // 条件 (capture) が成立すると、続く処理へ進む。
        if (capture)
        // ここから処理・データのまとまりを開始する。
        {
            // 初期配置や経路など、後から利用するデータを構築する。
            navigation.Build(stage, true);
            // 扉から1m離れれば閉められ、開口部にいる場合は閉じないことを確認。
            // ここから処理・データのまとまりを開始する。
            {
                // doorPointという名前の作業用データを用意する。右辺の値を初期値として設定する。
                auto doorPoint = building.doors[0].closed;
                // outsideという名前の作業用データを用意する。右辺の値を初期値として設定する。
                auto outside = doorPoint;
                // outside.xを、右辺の値だけ増やす。
                outside.x += 1;
                // 扉の開閉状態と描画・衝突に使う位置を切り替える。
                building.Toggle(stage, 0, outside, {-100, 0, -100});
                // 条件 (!building.Toggle(stage, 0, outside, {-100, 0, -100})) が成立すると、続く処理へ進む。
                if (!building.Toggle(stage, 0, outside, {-100, 0, -100}))
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Door cannot close at usable distance");
                // 条件 (!BuildingSystems::InSecurityRoom(stage.Spawn()) || が成立すると、続く処理へ進む。
                if (!BuildingSystems::InSecurityRoom(stage.Spawn()) ||
                    // BuildingSystems::InSecurityRoomを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                    BuildingSystems::InSecurityRoom({16, 0, 12}))
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Safe room boundary failed");
                // ここまでで処理・データのまとまりを閉じる。
            }

            // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
            NightShift fearCheck;
            // 経過時間を使って状態を1フレーム分進める。
            fearCheck.Update(1, false, 0);
            // 条件 (fearCheck.fear <= 0) が成立すると、続く処理へ進む。
            if (fearCheck.fear <= 0)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Exploration fear did not increase");
            // fearCheck.pausedを、右辺の値へ更新する。
            fearCheck.paused = true;
            // heldFearという名前の作業用データを用意する。右辺の値を初期値として設定する。
            float heldFear = fearCheck.fear;
            // 経過時間を使って状態を1フレーム分進める。
            fearCheck.Update(1, false, 0);
            // 条件 (fearCheck.fear != heldFear) が成立すると、続く処理へ進む。
            if (fearCheck.fear != heldFear)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Paused fear changed");
            // 更新を固定刻みで回して、ポーズ・終了境界・再開始を検証する。
            // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
            Apparition probe;
            // 状態を開始時の値へ戻す。
            probe.Reset(1);
            // corridorという名前の作業用データを用意する。後続の処理でこの値を利用する。
            DirectX::XMFLOAT3 corridor{15.75f, 1.65f, 16};
            // 経過時間を使って状態を1フレーム分進める。
            probe.Update(stage, 269, 0, .05f, corridor, 0, 0, true);
            // 条件 (probe.Visible()) が成立すると、続く処理へ進む。
            if (probe.Visible())
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Apparition before 4:30");
            // 経過時間を使って状態を1フレーム分進める。
            probe.Update(stage, 270, 0, .05f, corridor, 0, 0, true);
            // 条件 (!probe.Visible() || std::abs(probe.position.x - corridor.x) > .1f) が成立すると、続く処理へ進む。
            if (!probe.Visible() || std::abs(probe.position.x - corridor.x) > .1f)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Forward apparition missing");
            // fixedPointという名前の作業用データを用意する。右辺の値を初期値として設定する。
            auto fixedPoint = probe.position;
            // 経過時間を使って状態を1フレーム分進める。
            probe.Update(stage, 270.1f, 0, .1f, corridor, 1, 0, true);
            // 条件 (probe.position.x != fixedPoint.x || probe.position.z != fixedPoint.z) が成立すると、続く処理へ進む。
            if (probe.position.x != fixedPoint.x || probe.position.z != fixedPoint.z)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Apparition follows view");
            // 経過時間を使って状態を1フレーム分進める。
            probe.Update(stage, 272, 0, 2, corridor, 0, 0, true);
            // 条件 (probe.Visible()) が成立すると、続く処理へ進む。
            if (probe.Visible())
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Apparition lifetime");
            // 設定が実際の発生数へ反映されることを検証する。
            // ここから処理・データのまとまりを開始する。
            {
                // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                Stage testStage;
                // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                NightShift testNight;
                // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                AnomalySystem testEvents;
                // seedを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                std::mt19937 seed(3);
                // 初期配置や経路など、後から利用するデータを構築する。
                testEvents.Build(testStage, seed);
                // testNight.elapsedを、右辺の値へ更新する。
                testNight.elapsed = 240;
                // testEvents.enabledTypesを、右辺の値へ更新する。
                testEvents.enabledTypes = 0;
                // 経過時間を使って状態を1フレーム分進める。
                testEvents.Update(testStage, testNight, {-100, 0, -100});
                // 条件 (testEvents.ActiveCount() != 0) が成立すると、続く処理へ進む。
                if (testEvents.ActiveCount() != 0)
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Disabled anomaly settings failed");
                // testEvents.enabledTypesを、右辺の値へ更新する。
                testEvents.enabledTypes = 6;
                // testEvents.maxActiveを、右辺の値へ更新する。
                testEvents.maxActive = 3;
                // 経過時間を使って状態を1フレーム分進める。
                testEvents.Update(testStage, testNight, {-100, 0, -100});
                // 条件 (testEvents.ActiveCount() != 3) が成立すると、続く処理へ進む。
                if (testEvents.ActiveCount() != 3)
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Concurrent anomaly settings failed");
                // ここまでで処理・データのまとまりを閉じる。
            }
            // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
            NightShift check;
            // check.pausedを、右辺の値へ更新する。
            check.paused = true;
            // 経過時間を使って状態を1フレーム分進める。
            check.Update(20, true, 0);
            // 条件 (check.elapsed != 0) が成立すると、続く処理へ進む。
            if (check.elapsed != 0)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Pause failed");
            // check.pausedを、右辺の値へ更新する。
            check.paused = false;
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (int i = 0; i < 7200; ++i)
                // 経過時間を使って状態を1フレーム分進める。
                check.Update(.05f, false, 0);
            // 経過時間を使って状態を1フレーム分進める。
            check.Update(.1f, false, 0);
            // 条件 (!check.Won()) が成立すると、続く処理へ進む。
            if (!check.Won())
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Shift duration failed");
            // checkを、右辺の値へ更新する。
            check = NightShift();
            // 恐怖度を増減し、0〜100に収める。
            check.AddFear(120);
            // 条件 (check.Failed() || check.fear != 100) が成立すると、続く処理へ進む。
            if (check.Failed() || check.fear != 100)
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Fear clamp failed");
            // check.attackedを、右辺の値へ更新する。
            check.attacked = true;
            // 条件 (!check.Failed()) が成立すると、続く処理へ進む。
            if (!check.Failed())
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Assault contact defeat failed");
            // 各異変を発生させて現場解決し、時間切れまで一夜を固定刻みで進める。
            // ここから処理・データのまとまりを開始する。
            {
                // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                Stage testStage;
                // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                AnomalySystem events;
                // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                NightShift shift;
                // seedを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                std::mt19937 seed(7);
                // 初期配置や経路など、後から利用するデータを構築する。
                events.Build(testStage, seed);
                // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
                for (int i = 0; i < 7202; ++i)
                // ここから処理・データのまとまりを開始する。
                {
                    // 経過時間を使って状態を1フレーム分進める。
                    shift.Update(.05f, false, events.Neglected(shift.elapsed));
                    // 経過時間を使って状態を1フレーム分進める。
                    events.Update(testStage, shift, {-100, 1, -100});
                    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
                    for (int e = 0; e < 6; ++e)
                        // 条件 (events.events[e].active && shift.elapsed > events.events[e].start + 5) が成立すると、続く処理へ進む。
                        if (events.events[e].active && shift.elapsed > events.events[e].start + 5)
                            // 異変を解決済みにして回復と次回発生時刻を更新する。
                            events.Resolve(testStage, shift, e);
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 条件 (!shift.Won() || shift.resolved < 6 || shift.resolved > 7) が成立すると、続く処理へ進む。
                if (!shift.Won() || shift.resolved < 6 || shift.resolved > 7)
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Full shift event resolution failed");
                // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                NightShift idle;
                // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
                for (int i = 0; i < 3000; ++i)
                    // 経過時間を使って状態を1フレーム分進める。
                    idle.Update(.05f, true, 1);
                // 条件 (idle.Failed() || idle.fear < 100) が成立すると、続く処理へ進む。
                if (idle.Failed() || idle.fear < 100)
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Neglect in security room failed");
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (auto &d : building.doors)
            // ここから処理・データのまとまりを開始する。
            {
                // 条件 (stage.CanStand(d.closed.x, d.closed.z)) が成立すると、続く処理へ進む。
                if (stage.CanStand(d.closed.x, d.closed.z))
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Door collision failed");
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 条件 (!building.Toggle(stage, 0, eye, {-100, 0, -100}) || が成立すると、続く処理へ進む。
            if (!building.Toggle(stage, 0, eye, {-100, 0, -100}) ||
                // その座標で人物が壁や家具に重ならず立てるかを調べる。
                !stage.CanStand(building.doors[0].closed.x, building.doors[0].closed.z))
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Open door passability failed");
            // 条件 (building.Toggle(stage, 0, building.doors[0].closed, {-100, 0, -100})) が成立すると、続く処理へ進む。
            if (building.Toggle(stage, 0, building.doors[0].closed, {-100, 0, -100}))
                // 処理の失敗を例外として通知し、通常の処理を中断する。
                throw std::runtime_error("Door closed on player");
            // 扉の開閉状態と描画・衝突に使う位置を切り替える。
            building.Toggle(stage, 0, eye, {-100, 0, -100});
            // 変更した配置からステージの描画用頂点を作り直す。
            renderer.RefreshStage(stage);
            // panel.visibleを、右辺の値へ更新する。
            panel.visible = true;
            // drawを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            draw(L"F1で調整画面を開閉");
            // drawを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            draw(L"F1で調整画面を開閉");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v43-settings.bmp");
            // panel.visibleを、右辺の値へ更新する。
            panel.visible = false;
            // drawを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            draw(L"E：監視端末を操作");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v4-player.bmp");
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (float x : {14.2f, 15.2f, 17.9f})
                // 条件 (stage.CanStand(x, 10.5f)) が成立すると、続く処理へ進む。
                if (stage.CanStand(x, 10.5f))
                    // 処理の失敗を例外として通知し、通常の処理を中断する。
                    throw std::runtime_error("Security room wall gap");
            // プレイヤーの視点位置を、右辺の値へ更新する。
            eye = {15.75f, 1.65f, 16};
            // 左右の向き（ラジアン）を、右辺の値へ更新する。
            yaw = 0;
            // night.elapsedを、右辺の値へ更新する。
            night.elapsed = 270;
            // 経過時間を使って状態を1フレーム分進める。
            apparition.Update(stage, 270, 0, .05f, eye, yaw, 0, true);
            // drawを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            draw(L"AM 4:30 視線の先に現れる人影");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v42-apparition.bmp");
            // 状態を開始時の値へ戻す。
            apparition.Reset(19);
            // night.elapsedを、右辺の値へ更新する。
            night.elapsed = 0;
            // プレイヤーの視点位置を、右辺の値へ更新する。
            eye = stage.Spawn();
            // 左右の向き（ラジアン）を、右辺の値へ更新する。
            yaw = 3.14159f;
            // 左右の向き（ラジアン）を、右辺の値へ更新する。
            yaw = .6f;
            // drawを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            draw(L"警備室の入口と家具");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v41-room.bmp");
            // 左右の向き（ラジアン）を、右辺の値へ更新する。
            yaw = 3.14159f;
            // プレイヤーの視点位置を、右辺の値へ更新する。
            eye = {16.5f, 1.65f, 13};
            // drawを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            draw(L"閉じた警備室の入口");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v42-room-outside.bmp");
            // プレイヤーの視点位置を、右辺の値へ更新する。
            eye = stage.Spawn();
            // 監視画面を操作中かを、右辺の値へ更新する。
            monitor = true;
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (camera = 0; camera < 6; ++camera)
            // ここから処理・データのまとまりを開始する。
            {
                // drawを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                draw(L"監視中も時間が進みます");
                // nameという名前の作業用データを用意する。右辺の値を初期値として設定する。
                std::string name = "v4-camera-" + std::to_string(camera) + ".bmp";
                // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
                renderer.SavePreview(name.c_str());
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 選択中の監視カメラを、右辺の値へ更新する。
            camera = 0;
            // night.fearを、右辺の値へ更新する。
            night.fear = 80;
            // night.elapsedを、右辺の値へ更新する。
            night.elapsed = 100;
            // 監視画面を操作中かを、右辺の値へ更新する。
            monitor = false;
            // drawを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            draw(L"恐怖80%：人影の予兆");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v41-fear80.bmp");
            // night.fearを、右辺の値へ更新する。
            night.fear = 0;
            // night.elapsedを、右辺の値へ更新する。
            night.elapsed = 360;
            // drawを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            draw(L"");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v4-clear.bmp");
            // night.elapsedを、右辺の値へ更新する。
            night.elapsed = 200;
            // night.fearを、右辺の値へ更新する。
            night.fear = 100;
            // night.attackedを、右辺の値へ更新する。
            night.attacked = true;
            // drawを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            draw(L"");
            // 描画結果をBMP画像として保存し、見た目を確認できるようにする。
            renderer.SavePreview("v4-failed.bmp");
            // std::ofstreamを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            std::ofstream("verification-v4.txt")
                // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                << "PASS: Release render, 6 camera views, pause timer, 360-second clear, fear clamp and "
                   // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                   "loss, closed/open door collision, occupied door safety, full shift events/resolution, "
                   // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                   "fear100 survives until contact, 6-7 spaced events per simulated shift, room wall gaps "
                   // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                   "blocked, apparition time/forward placement/fixed position/lifetime, result HUD.\n";
            // ウィンドウを破棄して終了メッセージを発生させる。
            DestroyWindow(window);
            // 計算した 0 を呼び出し元へ返す。
            return 0;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ShowWindowを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ShowWindow(window, showCommand);
        // previousTimeという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto previousTime = std::chrono::steady_clock::now();
        // runningという名前の作業用データを用意する。右辺の値を初期値として設定する。
        bool running = true;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        MSG msg{};
        // 条件が成立している間、続く処理を繰り返す。
        while (running)
        // ここから処理・データのまとまりを開始する。
        {
            // 条件が成立している間、続く処理を繰り返す。
            while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
            // ここから処理・データのまとまりを開始する。
            {
                // 条件 (msg.message == WM_QUIT) が成立すると、続く処理へ進む。
                if (msg.message == WM_QUIT)
                // ここから処理・データのまとまりを開始する。
                {
                    // runningを、右辺の値へ更新する。
                    running = false;
                    // 現在の繰り返し、またはswitchの分岐から抜ける。
                    break;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // キー入力から文字入力用のメッセージを生成する。
                TranslateMessage(&msg);
                // 受け取ったメッセージをウィンドウ処理へ渡す。
                DispatchMessage(&msg);
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 条件 (!running) が成立すると、続く処理へ進む。
            if (!running)
                // 現在の繰り返し、またはswitchの分岐から抜ける。
                break;
            // nowという名前の作業用データを用意する。右辺の値を初期値として設定する。
            auto now = std::chrono::steady_clock::now();
            // 2つの値の小さい方を選ぶ。
            float dt = std::min(.05f, std::chrono::duration<float>(now - previousTime).count());
            // previousTimeを、右辺の値へ更新する。
            previousTime = now;
            // 条件 (state.minimized) が成立すると、続く処理へ進む。
            if (state.minimized)
            // ここから処理・データのまとまりを開始する。
            {
                // 再生中の音を停止する。
                audio.Stop();
                // WaitMessageを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                WaitMessage();
                // 今回の繰り返しをここで終え、次の要素へ進む。
                continue;
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 条件 (state.resized) が成立すると、続く処理へ進む。
            if (state.resized)
            // ここから処理・データのまとまりを開始する。
            {
                // Resizeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                renderer.Resize(state.width, state.height);
                // state.resizedを、右辺の値へ更新する。
                state.resized = false;
                // ここまでで処理・データのまとまりを閉じる。
            }
            // activeという名前の作業用データを用意する。右辺の値を初期値として設定する。
            bool active = GetForegroundWindow() == window;
            // escapeという名前の作業用データを用意する。右辺の値を初期値として設定する。
            bool escape = input.Press(VK_ESCAPE, active), use = input.Press('E', active),
                 // restartを、右辺の値へ更新する。
                restart = input.Press('R', active), title = input.Press('T', active),
                 // quitを、右辺の値へ更新する。
                quit = input.Press('Q', active);
            // lightという名前の作業用データを用意する。右辺の値を初期値として設定する。
            bool light = input.Press('F', active), left = input.Press(VK_LEFT, active),
                 // 左右方向の入力を、右辺の値へ更新する。
                right = input.Press(VK_RIGHT, active), click = input.Press(VK_LBUTTON, active);
            // 条件 (escape && !night.Finished()) が成立すると、続く処理へ進む。
            if (escape && !night.Finished())
            // ここから処理・データのまとまりを開始する。
            {
                // night.pausedを、右辺の値へ更新する。
                night.paused = !night.paused;
                // 再生中の音を停止する。
                audio.Stop();
                // lookingを、右辺の値へ更新する。
                looking = false;
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 条件 ((night.Finished() || night.paused) && quit) が成立すると、続く処理へ進む。
            if ((night.Finished() || night.paused) && quit)
            // ここから処理・データのまとまりを開始する。
            {
                // ウィンドウを破棄して終了メッセージを発生させる。
                DestroyWindow(window);
                // 今回の繰り返しをここで終え、次の要素へ進む。
                continue;
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 条件 (night.Finished() && restart) が成立すると、続く処理へ進む。
            if (night.Finished() && restart)
            // ここから処理・データのまとまりを開始する。
            {
                // resetを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                reset();
                // 変更した配置からステージの描画用頂点を作り直す。
                renderer.RefreshStage(stage);
                // 再生中の音を停止する。
                audio.Stop();
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 条件 ((night.Finished() || night.paused) && title) が成立すると、続く処理へ進む。
            if ((night.Finished() || night.paused) && title)
            // ここから処理・データのまとまりを開始する。
            {
                // 再生中の音を停止する。
                audio.Stop();
                // 条件 (!StartScreen::Show(window, showCommand)) が成立すると、続く処理へ進む。
                if (!StartScreen::Show(window, showCommand))
                // ここから処理・データのまとまりを開始する。
                {
                    // ウィンドウを破棄して終了メッセージを発生させる。
                    DestroyWindow(window);
                    // 今回の繰り返しをここで終え、次の要素へ進む。
                    continue;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // resetを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                reset();
                // 変更した配置からステージの描画用頂点を作り直す。
                renderer.RefreshStage(stage);
                // previousTimeを、右辺の値へ更新する。
                previousTime = std::chrono::steady_clock::now();
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 条件 (input.Press(VK_F1, active)) が成立すると、続く処理へ進む。
            if (input.Press(VK_F1, active))
                // panel.visibleを、右辺の値へ更新する。
                panel.visible = !panel.visible;
            // 監視室の安全範囲にいるかを用意する。右辺の値を初期値として設定する。
            bool safeRoom = BuildingSystems::InSecurityRoom(eye);
            // playingという名前の作業用データを用意する。右辺の値を初期値として設定する。
            bool playing = active && !night.paused && !night.Finished() && !(panel.visible && panel.freeze);
            // promptという名前の作業用データを用意する。右辺の値を初期値として設定する。
            std::wstring prompt = L"周囲の音に注意して異変を探してください";
            // 条件 (playing) が成立すると、続く処理へ進む。
            if (playing)
            // ここから処理・データのまとまりを開始する。
            {
                // 条件 (panel.visible) が成立すると、続く処理へ進む。
                if (panel.visible)
                // ここから処理・データのまとまりを開始する。
                {
                    // useを、右辺の値へ更新する。
                    use = left = right = click = false;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 監視室の安全範囲にいるかを、右辺の値へ更新する。
                safeRoom = BuildingSystems::InSecurityRoom(eye);
                // 条件 (safeRoom) が成立すると、続く処理へ進む。
                if (safeRoom)
                // ここから処理・データのまとまりを開始する。
                {
                    // ghostActiveを、右辺の値へ更新する。
                    ghostActive = false;
                    // 襲撃状態を、右辺の値へ更新する。
                    assault = false;
                    // ghost.caughtを、右辺の値へ更新する。
                    ghost.caught = false;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 条件 (light) が成立すると、続く処理へ進む。
                if (light)
                    // 懐中電灯の点灯状態を、右辺の値へ更新する。
                    flashlight = !flashlight;
                // 条件 (monitor && (left || right || click)) が成立すると、続く処理へ進む。
                if (monitor && (left || right || click))
                // ここから処理・データのまとまりを開始する。
                {
                    // directionという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    int direction = left ? -1 : 1;
                    // 条件 (click) が成立すると、続く処理へ進む。
                    if (click)
                    // ここから処理・データのまとまりを開始する。
                    {
                        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                        POINT mouse;
                        // マウスの画面上の座標を取得する。
                        GetCursorPos(&mouse);
                        // 画面全体の座標をウィンドウ内座標へ変換する。
                        ScreenToClient(window, &mouse);
                        // directionを、右辺の値へ更新する。
                        direction = mouse.x < static_cast<int>(state.width) / 2 ? -1 : 1;
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // 選択中の監視カメラを、右辺の値へ更新する。
                    camera = (camera + direction + 6) % 6;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 条件 (!monitor) が成立すると、続く処理へ進む。
                if (!monitor)
                // ここから処理・データのまとまりを開始する。
                {
                    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                    POINT mouse;
                    // マウスの画面上の座標を取得する。
                    GetCursorPos(&mouse);
                    // dragという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    bool drag = !panel.visible && Held(VK_RBUTTON);
                    // 条件 (drag) が成立すると、続く処理へ進む。
                    if (drag)
                    // ここから処理・データのまとまりを開始する。
                    {
                        // 条件 (looking) が成立すると、続く処理へ進む。
                        if (looking)
                        // ここから処理・データのまとまりを開始する。
                        {
                            // 左右の向き（ラジアン）を、右辺の値だけ増やす。
                            yaw += (mouse.x - previousMouse.x) * .003f;
                            // 値を指定した最小値から最大値の範囲へ収める。
                            pitch = std::clamp(pitch - (mouse.y - previousMouse.y) * .003f, -1.35f, 1.35f);
                            // ここまでで処理・データのまとまりを閉じる。
                        }
                        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                        RECT client;
                        // ウィンドウの描画可能な内側の大きさを取得する。
                        GetClientRect(window, &client);
                        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                        POINT center{client.right / 2, client.bottom / 2};
                        // ウィンドウ内座標を画面全体の座標へ変換する。
                        ClientToScreen(window, &center);
                        // マウス位置を指定座標へ移動する。
                        SetCursorPos(center.x, center.y);
                        // previousMouseを、右辺の値へ更新する。
                        previousMouse = center;
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // lookingを、右辺の値へ更新する。
                    looking = drag;
                    // beforeという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    auto before = eye;
                    // 条件 (!hidden && !panel.visible) が成立すると、続く処理へ進む。
                    if (!hidden && !panel.visible)
                        // PlayerController::Moveを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                        PlayerController::Move(stage, eye, yaw, dt * (Held(VK_CONTROL) ? .5f : 1));
                    // eye.yを、右辺の値へ更新する。
                    eye.y = hidden ? .85f : Held(VK_CONTROL) ? 1.0f : 1.65f;
                    // stepを、右辺の値だけ増やす。
                    step += BuildingSystems::Distance(before, eye);
                    // 条件 (step > 1) が成立すると、続く処理へ進む。
                    if (step > 1)
                    // ここから処理・データのまとまりを開始する。
                    {
                        // stepを、右辺の値へ更新する。
                        step = 0;
                        // 指定した効果音を位置と音量条件に合わせて再生する。
                        audio.Play(AudioSystem::Cue::PlayerStep, eye, eye, yaw);
                        // 条件 (ghostActive && !hidden) が成立すると、続く処理へ進む。
                        if (ghostActive && !hidden)
                            // 音源の位置を敵へ知らせ、調査する条件を判定する。
                            ghost.Hear(eye, Held(VK_SHIFT) ? 5.0f : 2.0f);
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 直前の条件が成立しなかった場合の処理を行う。
                else
                    // lookingを、右辺の値へ更新する。
                    looking = false;
                // nearMonitorという名前の作業用データを用意する。右辺の値を初期値として設定する。
                bool nearMonitor = BuildingSystems::Distance(eye, {15, 0, 3.8f}) < 2.6f;
                // doorという名前の作業用データを用意する。右辺の値を初期値として設定する。
                int door = building.NearbyDoor(eye), focus = anomalies.Focus(stage, eye);
                // nearHideという名前の作業用データを用意する。右辺の値を初期値として設定する。
                bool nearHide = false;
                // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
                for (auto pos : building.hiding)
                    // 条件 (BuildingSystems::Distance(eye, pos) < 1.8f) が成立すると、続く処理へ進む。
                    if (BuildingSystems::Distance(eye, pos) < 1.8f)
                        // nearHideを、右辺の値へ更新する。
                        nearHide = true;
                // 条件 (hidden) が成立すると、続く処理へ進む。
                if (hidden)
                // ここから処理・データのまとまりを開始する。
                {
                    // promptを、右辺の値へ更新する。
                    prompt = L"隠れています / E：外へ出る";
                    // 条件 (use) が成立すると、続く処理へ進む。
                    if (use)
                        // 隠れているかを、右辺の値へ更新する。
                        hidden = false;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 前の条件が不成立の場合に、次の条件を確認する。
                else if (monitor)
                // ここから処理・データのまとまりを開始する。
                {
                    // promptを、右辺の値へ更新する。
                    prompt = L"監視中も建物の異変と時間は進行します";
                    // 条件 (use) が成立すると、続く処理へ進む。
                    if (use)
                        // 監視画面を操作中かを、右辺の値へ更新する。
                        monitor = false;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 前の条件が不成立の場合に、次の条件を確認する。
                else if (nearMonitor)
                // ここから処理・データのまとまりを開始する。
                {
                    // promptを、右辺の値へ更新する。
                    prompt = L"E：監視端末を操作";
                    // 条件 (use) が成立すると、続く処理へ進む。
                    if (use)
                        // 監視画面を操作中かを、右辺の値へ更新する。
                        monitor = true;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 前の条件が不成立の場合に、次の条件を確認する。
                else if (focus >= 0)
                // ここから処理・データのまとまりを開始する。
                {
                    // promptを、右辺の値へ更新する。
                    prompt = L"E長押し：" + std::wstring(anomalies.Name(focus));
                    // 条件 (Held('E')) が成立すると、続く処理へ進む。
                    if (Held('E'))
                        // repairを、右辺の値だけ増やす。
                        repair += dt;
                    // 直前の条件が成立しなかった場合の処理を行う。
                    else
                        // repairを、右辺の値へ更新する。
                        repair = 0;
                    // promptを、右辺の値だけ増やす。
                    prompt += L"  " + std::to_wstring(static_cast<int>(repair / 2 * 100)) + L"%";
                    // 条件 (repair >= 2) が成立すると、続く処理へ進む。
                    if (repair >= 2)
                    // ここから処理・データのまとまりを開始する。
                    {
                        // 異変を解決済みにして回復と次回発生時刻を更新する。
                        anomalies.Resolve(stage, night, focus);
                        // 変更した配置からステージの描画用頂点を作り直す。
                        renderer.RefreshStage(stage);
                        // repairを、右辺の値へ更新する。
                        repair = 0;
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 前の条件が不成立の場合に、次の条件を確認する。
                else if (door >= 0)
                // ここから処理・データのまとまりを開始する。
                {
                    // promptを、右辺の値へ更新する。
                    prompt = L"E：ドアを開閉";
                    // 条件 (use && が成立すると、続く処理へ進む。
                    if (use &&
                        // 扉の開閉状態と描画・衝突に使う位置を切り替える。
                        building.Toggle(
                            stage, door, eye,
                            // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                            ghostActive ? ghost.position : DirectX::XMFLOAT3{-100, 0, -100}))
                    // ここから処理・データのまとまりを開始する。
                    {
                        // 変更した配置からステージの描画用頂点を作り直す。
                        renderer.RefreshStage(stage);
                        // 初期配置や経路など、後から利用するデータを構築する。
                        navigation.Build(stage);
                        // 指定した効果音を位置と音量条件に合わせて再生する。
                        audio.Play(AudioSystem::Cue::Repair, building.doors[door].closed, eye, yaw);
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 前の条件が不成立の場合に、次の条件を確認する。
                else if (nearHide)
                // ここから処理・データのまとまりを開始する。
                {
                    // watchedという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    bool watched = ghostActive && ghost.state == EnemyController::State::Chase &&
                                   // 始点と終点の間を遮る壁・家具があるか調べる。
                                   ClearSight(stage, {ghost.position.x, 1.65f, ghost.position.z}, eye);
                    // promptを、右辺の値へ更新する。
                    prompt = watched ? L"見られています。視線を切ってから隠れてください" : L"E：物陰に隠れる";
                    // 条件 (use && !watched) が成立すると、続く処理へ進む。
                    if (use && !watched)
                        // 隠れているかを、右辺の値へ更新する。
                        hidden = true;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 直前の条件が成立しなかった場合の処理を行う。
                else
                    // repairを、右辺の値へ更新する。
                    repair = 0;
                // wasVisibleという名前の作業用データを用意する。右辺の値を初期値として設定する。
                bool wasVisible = apparition.Visible();
                // 経過時間を使って状態を1フレーム分進める。
                apparition.Update(
                    stage, night.elapsed, night.fear, dt, eye, yaw, pitch,
                    // BuildingSystems::InSecurityRoomを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                    !monitor && !hidden && !BuildingSystems::InSecurityRoom(eye));
                // 人影が現れた瞬間に一度だけ加算。毎フレーム重複して増やさない。
                // 条件 (!wasVisible && apparition.Visible()) が成立すると、続く処理へ進む。
                if (!wasVisible && apparition.Visible())
                    // 恐怖度を増減し、0〜100に収める。
                    night.AddFear(8);
                // 監視室の安全範囲にいるかを、右辺の値へ更新する。
                safeRoom = BuildingSystems::InSecurityRoom(eye);
                // 条件 (safeRoom) が成立すると、続く処理へ進む。
                if (safeRoom)
                // ここから処理・データのまとまりを開始する。
                {
                    // ghostActiveを、右辺の値へ更新する。
                    ghostActive = false;
                    // 襲撃状態を、右辺の値へ更新する。
                    assault = false;
                    // ghost.caughtを、右辺の値へ更新する。
                    ghost.caught = false;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 経過時間を使って状態を1フレーム分進める。
                night.Update(dt, safeRoom, safeRoom ? 0 : anomalies.Neglected(night.elapsed));
                // safeFearという名前の作業用データを用意する。右辺の値を初期値として設定する。
                float safeFear = night.fear;
                // 条件 (anomalies.Update(stage, night, monitor ? building.cameras[camera].eye : eye)) が成立すると、続く処理へ進む。
                if (anomalies.Update(stage, night, monitor ? building.cameras[camera].eye : eye))
                    // 変更した配置からステージの描画用頂点を作り直す。
                    renderer.RefreshStage(stage);
                // 条件 (safeRoom) が成立すると、続く処理へ進む。
                if (safeRoom)
                    // night.fearを、右辺の値へ更新する。
                    night.fear = safeFear;
                // doorPulseを、右辺の値だけ減らす。
                doorPulse -= dt;
                // 条件 (anomalies.events[1].active && doorPulse <= 0) が成立すると、続く処理へ進む。
                if (anomalies.events[1].active && doorPulse <= 0)
                // ここから処理・データのまとまりを開始する。
                {
                    // doorPulseを、右辺の値へ更新する。
                    doorPulse = 5;
                    // 異変の発生地点に近い扉だけが自動開閉する。
                    // nearestという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    size_t nearest = 0;
                    // これまでで最も近い値を用意する。右辺の値を初期値として設定する。
                    float best = 1000;
                    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
                    for (size_t i = 0; i < building.doors.size(); ++i)
                    // ここから処理・データのまとまりを開始する。
                    {
                        // dという名前の作業用データを用意する。右辺の値を初期値として設定する。
                        float d =
                            // BuildingSystems::Distanceを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                            BuildingSystems::Distance(building.doors[i].closed, anomalies.events[1].position);
                        // 条件 (d < best) が成立すると、続く処理へ進む。
                        if (d < best)
                        // ここから処理・データのまとまりを開始する。
                        {
                            // これまでで最も近い値を、右辺の値へ更新する。
                            best = d;
                            // nearestを、右辺の値へ更新する。
                            nearest = i;
                            // ここまでで処理・データのまとまりを閉じる。
                        }
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // 条件 (building.Toggle(stage, nearest, eye, が成立すると、続く処理へ進む。
                    if (building.Toggle(
                            stage, nearest, eye,
                            // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                            ghostActive ? ghost.position : DirectX::XMFLOAT3{-100, 0, -100}))
                    // ここから処理・データのまとまりを開始する。
                    {
                        // 変更した配置からステージの描画用頂点を作り直す。
                        renderer.RefreshStage(stage);
                        // 初期配置や経路など、後から利用するデータを構築する。
                        navigation.Build(stage);
                        // 指定した効果音を位置と音量条件に合わせて再生する。
                        audio.Play(AudioSystem::Cue::Repair, building.doors[nearest].closed, eye, yaw);
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 小さな物音は同じ音を連続させず、無音の抽選も含む。
                // ambientを、右辺の値だけ減らす。
                ambient -= dt;
                // 条件 (ambient <= 0) が成立すると、続く処理へ進む。
                if (ambient <= 0)
                // ここから処理・データのまとまりを開始する。
                {
                    // ambientを、右辺の値へ更新する。
                    ambient = 15 + static_cast<float>(random() % 16);
                    // soundという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    int sound = static_cast<int>(random() % 4);
                    // 条件 (sound == previousSound) が成立すると、続く処理へ進む。
                    if (sound == previousSound)
                        // soundを、右辺の値へ更新する。
                        sound = (sound + 1) % 4;
                    // previousSoundを、右辺の値へ更新する。
                    previousSound = sound;
                    // 条件 (random() % 4 != 0) が成立すると、続く処理へ進む。
                    if (random() % 4 != 0)
                    // ここから処理・データのまとまりを開始する。
                    {
                        // 処理の入力元を用意する。右辺の値を初期値として設定する。
                        auto source = EnemyController::PatrolPoints[random() % 9];
                        // 指定した効果音を位置と音量条件に合わせて再生する。
                        audio.Play(static_cast<AudioSystem::Cue>(sound), source, eye, yaw,
                                   // 始点と終点の間を遮る壁・家具があるか調べる。
                                   !ClearSight(stage, eye, {source.x, 1.65f, source.z}));
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 2つの値の大きい方を選ぶ。
                flashCooldown = std::max(0.0f, flashCooldown - dt);
                // 2つの値の大きい方を選ぶ。
                contactCooldown = std::max(0.0f, contactCooldown - dt);
                // 2つの値の大きい方を選ぶ。
                stun = std::max(0.0f, stun - dt);
                // 3分以降に2回出現。放置で異常度が高いと追加遭遇が発生する。
                // 条件 (night.fear >= 100 && !assault && !safeRoom) が成立すると、続く処理へ進む。
                if (night.fear >= 100 && !assault && !safeRoom)
                // ここから処理・データのまとまりを開始する。
                {
                    // 襲撃状態を、右辺の値へ更新する。
                    assault = true;
                    // ghostActiveを、右辺の値へ更新する。
                    ghostActive = true;
                    // ghostSeenを、右辺の値へ更新する。
                    ghostSeen = true;
                    // ghostLifeを、右辺の値へ更新する。
                    ghostLife = 0;
                    // 状態を開始時の値へ戻す。
                    ghost.Reset();
                    // 同じ歩行領域の到達可能な地点を選び、壁内や目前への出現を避ける。
                    // これまでで最も近い値を用意する。右辺の値を初期値として設定する。
                    float best = 10000;
                    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
                    for (const auto &point : EnemyController::PatrolPoints)
                    // ここから処理・データのまとまりを開始する。
                    {
                        // 対象までの距離を用意する。右辺の値を初期値として設定する。
                        float distance = BuildingSystems::Distance(point, eye);
                        // 移動経路を用意する。右辺の値を初期値として設定する。
                        auto route = navigation.Route(point, eye);
                        // 条件 (!BuildingSystems::InSecurityRoom(point) && distance >= 6 && !route.empty() && が成立すると、続く処理へ進む。
                        if (!BuildingSystems::InSecurityRoom(point) && distance >= 6 && !route.empty() &&
                            // BuildingSystems::Distanceを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                            BuildingSystems::Distance(route.back(), eye) < 1.5f && distance < best)
                        // ここから処理・データのまとまりを開始する。
                        {
                            // ghost.positionを、右辺の値へ更新する。
                            ghost.position = point;
                            // これまでで最も近い値を、右辺の値へ更新する。
                            best = distance;
                            // ここまでで処理・データのまとまりを閉じる。
                        }
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // 監視画面を操作中かを、右辺の値へ更新する。
                    monitor = false;
                    // 隠れているかを、右辺の値へ更新する。
                    hidden = false;
                    // 指定した効果音を位置と音量条件に合わせて再生する。
                    audio.Play(AudioSystem::Cue::Alert, ghost.position, eye, yaw);
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 条件 (ghostActive) が成立すると、続く処理へ進む。
                if (ghostActive)
                // ここから処理・データのまとまりを開始する。
                {
                    // 条件 (assault) が成立すると、続く処理へ進む。
                    if (assault)
                        // 音源の位置を敵へ知らせ、調査する条件を判定する。
                        ghost.Hear(eye, 1000);
                    // ghostLifeを、右辺の値だけ増やす。
                    ghostLife += dt;
                    // ghostEyeという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    auto ghostEye = ghost.position;
                    // ghostEye.yを、右辺の値へ更新する。
                    ghostEye.y = 1.65f;
                    // 対象までの距離を用意する。右辺の値を初期値として設定する。
                    float distance = BuildingSystems::Distance(eye, ghost.position);
                    // 始点と終点の間を遮る壁・家具があるか調べる。
                    bool sight = ClearSight(stage, eye, ghostEye);
                    // 角度から正弦を求め、向きを移動方向へ変換する。
                    float alignment = (std::sin(yaw) * (ghost.position.x - eye.x) +
                                       // 角度から余弦を求め、向きを移動方向へ変換する。
                                       std::cos(yaw) * (ghost.position.z - eye.z)) /
                                      // 2つの値の大きい方を選ぶ。
                                      std::max(.01f, distance);
                    // 条件 (!ghostSeen && sight && distance < 12 && alignment > .4f && !monitor) が成立すると、続く処理へ進む。
                    if (!ghostSeen && sight && distance < 12 && alignment > .4f && !monitor)
                    // ここから処理・データのまとまりを開始する。
                    {
                        // 恐怖度を増減し、0〜100に収める。
                        night.AddFear(15);
                        // ghostSeenを、右辺の値へ更新する。
                        ghostSeen = true;
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // 条件 (click && !monitor && flashlight && flashCooldown <= 0 && distance < 8 && が成立すると、続く処理へ進む。
                    if (click && !monitor && flashlight && flashCooldown <= 0 && distance < 8 &&
                        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                        alignment > .85f && sight)
                    // ここから処理・データのまとまりを開始する。
                    {
                        // ひるみの残り秒数を、右辺の値へ更新する。
                        stun = 2;
                        // ライト再使用までの待ち秒数を、右辺の値へ更新する。
                        flashCooldown = 12;
                        // 指定した効果音を位置と音量条件に合わせて再生する。
                        audio.Play(AudioSystem::Cue::Alert, ghost.position, eye, yaw);
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // 隠れた位置はAIに渡さない。最後に見た地点からの探索を継続させる。
                    // beforeGhostという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    auto beforeGhost = ghost.position;
                    // 条件 (stun <= 0 && ghostLife > 2) が成立すると、続く処理へ進む。
                    if (stun <= 0 && ghostLife > 2)
                        // 経過時間を使って状態を1フレーム分進める。
                        ghost.Update(stage, navigation, hidden ? DirectX::XMFLOAT3{-100, 1, -100} : eye, dt);
                    // 条件 (BuildingSystems::InSecurityRoom(ghost.position)) が成立すると、続く処理へ進む。
                    if (BuildingSystems::InSecurityRoom(ghost.position))
                        // ghost.positionを、右辺の値へ更新する。
                        ghost.position = beforeGhost;
                    // 条件 (ghost.state == EnemyController::State::Chase && !hidden) が成立すると、続く処理へ進む。
                    if (ghost.state == EnemyController::State::Chase && !hidden)
                        // 恐怖度を増減し、0〜100に収める。
                        night.AddFear(4 * dt);
                    // 条件 (ghost.caught) が成立すると、続く処理へ進む。
                    if (ghost.caught)
                    // ここから処理・データのまとまりを開始する。
                    {
                        // ghost.caughtを、右辺の値へ更新する。
                        ghost.caught = false;
                        // 条件 (contactCooldown <= 0) が成立すると、続く処理へ進む。
                        if (contactCooldown <= 0)
                        // ここから処理・データのまとまりを開始する。
                        {
                            // 条件 (assault) が成立すると、続く処理へ進む。
                            if (assault)
                                // night.attackedを、右辺の値へ更新する。
                                night.attacked = true;
                            // 直前の条件が成立しなかった場合の処理を行う。
                            else
                                // 恐怖度を増減し、0〜100に収める。
                                night.AddFear(35);
                            // 次の接触判定までの待ち秒数を、右辺の値へ更新する。
                            contactCooldown = 5;
                            // ひるみの残り秒数を、右辺の値へ更新する。
                            stun = 1.5f;
                            // ここまでで処理・データのまとまりを閉じる。
                        }
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // 条件 (ghost.footstep) が成立すると、続く処理へ進む。
                    if (ghost.footstep)
                        // 指定した効果音を位置と音量条件に合わせて再生する。
                        audio.Play(AudioSystem::Cue::Footstep, ghost.position, eye, yaw, !sight);
                    // 探索終了・遭遇上限時間で消失。次の出現まで十分な間を空ける。
                    // 条件 (!assault && が成立すると、続く処理へ進む。
                    if (!assault &&
                        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                        (ghostLife > 55 || (ghostLife > 20 && ghost.state == EnemyController::State::Patrol)))
                    // ここから処理・データのまとまりを開始する。
                    {
                        // ghostActiveを、右辺の値へ更新する。
                        ghostActive = false;
                        // nextGhostを、右辺の値へ更新する。
                        nextGhost = night.elapsed + 45;
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // 幽霊が扉の前に来た場合は開ける。経路も更新する。
                    // gdという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    int gd = building.NearbyDoor(ghost.position);
                    // 条件 (gd >= 0 && !building.doors[gd].open && が成立すると、続く処理へ進む。
                    if (gd >= 0 && !building.doors[gd].open &&
                        // 扉の開閉状態と描画・衝突に使う位置を切り替える。
                        building.Toggle(stage, gd, eye, ghost.position))
                    // ここから処理・データのまとまりを開始する。
                    {
                        // 変更した配置からステージの描画用頂点を作り直す。
                        renderer.RefreshStage(stage);
                        // 初期配置や経路など、後から利用するデータを構築する。
                        navigation.Build(stage);
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 条件 (assault && night.fear < 80) が成立すると、続く処理へ進む。
                if (assault && night.fear < 80)
                // ここから処理・データのまとまりを開始する。
                {
                    // 襲撃状態を、右辺の値へ更新する。
                    assault = false;
                    // ghostActiveを、右辺の値へ更新する。
                    ghostActive = false;
                    // nextGhostを、右辺の値へ更新する。
                    nextGhost = night.elapsed + 45;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // hauntingSoundを、右辺の値だけ減らす。
                hauntingSound -= dt;
                // 条件 (anomalies.events[5].active && hauntingSound <= 0) が成立すると、続く処理へ進む。
                if (anomalies.events[5].active && hauntingSound <= 0)
                // ここから処理・データのまとまりを開始する。
                {
                    // 指定した効果音を位置と音量条件に合わせて再生する。
                    audio.Play(AudioSystem::Cue::Presence, anomalies.events[5].position, eye, yaw);
                    // hauntingSoundを、右辺の値へ更新する。
                    hauntingSound = 4.5f;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // breathを、右辺の値だけ減らす。
                breath -= dt;
                // 条件 (night.fear >= 50 && breath <= 0) が成立すると、続く処理へ進む。
                if (night.fear >= 50 && breath <= 0)
                // ここから処理・データのまとまりを開始する。
                {
                    // 指定した効果音を位置と音量条件に合わせて再生する。
                    audio.Play(AudioSystem::Cue::Presence, eye, eye, yaw);
                    // breathを、右辺の値へ更新する。
                    breath = night.fear >= 80 ? 1 : 2.4f;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 動く物体は非衝突の異変用オブジェクト。静的な部屋の壁は移動しない。
                // animationTickを、右辺の値だけ増やす。
                animationTick += dt;
                // 条件 (animationTick > .2f) が成立すると、続く処理へ進む。
                if (animationTick > .2f)
                // ここから処理・データのまとまりを開始する。
                {
                    // animationTickを、右辺の値へ更新する。
                    animationTick = 0;
                    // eという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    auto &e = anomalies.events[2];
                    // 条件 (e.active) が成立すると、続く処理へ進む。
                    if (e.active)
                    // ここから処理・データのまとまりを開始する。
                    {
                        // 角度から正弦を求め、向きを移動方向へ変換する。
                        stage.boxes[e.box].position.x = e.position.x + std::sin(night.elapsed * 2) * .5f;
                        // 変更した配置からステージの描画用頂点を作り直す。
                        renderer.RefreshStage(stage);
                        // ここまでで処理・データのまとまりを閉じる。
                    }
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // 条件 (night.Finished()) が成立すると、続く処理へ進む。
                if (night.Finished())
                    // 再生中の音を停止する。
                    audio.Stop();
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 直前の条件が成立しなかった場合の処理を行う。
            else
            // ここから処理・データのまとまりを開始する。
            {
                // lookingを、右辺の値へ更新する。
                looking = false;
                // 再生中の音を停止する。
                audio.Stop();
                // ここまでで処理・データのまとまりを閉じる。
            }
            // drawを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            draw(prompt);
            // 描画した画像をウィンドウへ表示する。
            renderer.Present(panel.vsync);
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 計算した 0 を呼び出し元へ返す。
        return 0;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 発生した例外を受け取り、エラー表示や後片付けを行う。
    catch (const std::exception &error)
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (capture) が成立すると、続く処理へ進む。
        if (capture)
            // std::ofstreamを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            std::ofstream("capture-error.txt") << error.what();
        // 直前の条件が成立しなかった場合の処理を行う。
        else
            // MessageBoxAを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            MessageBoxA(window, error.what(), "AfterimageWatch", MB_ICONERROR);
        // 条件 (IsWindow(window)) が成立すると、続く処理へ進む。
        if (IsWindow(window))
            // ウィンドウを破棄して終了メッセージを発生させる。
            DestroyWindow(window);
        // 計算した 1 を呼び出し元へ返す。
        return 1;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
}
