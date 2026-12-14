// 【このファイルの役割】ゲームパッド（Xbox系コントローラー / XInput）の入力。
// キーボード・マウスの処理は消さずに残し、その上にコントローラー入力を「追加」する。
// 1フレームに1回 Gamepad::Poll() を呼び、そのフレーム中は同じ入力状態を使う。
#pragma once
#include <windows.h>
#include <Xinput.h>
#include <algorithm>
#include <chrono>
#include <cmath>
// Windows 8 以降に標準で入っている xinput1_4.dll を使う。プロジェクト設定の変更は不要。
#pragma comment(lib, "xinput.lib")

namespace Gamepad
{
// 初心者向け調整場所 ----------------------------------------------
// スティックの遊び（0〜1）。大きくすると勝手に動く「ドリフト」を防げるが反応が鈍くなる。
constexpr float StickDeadZone = .24f;
// 右スティックで視点を回す速さ（ラジアン/秒）。大きいほど速く振り向く。
constexpr float LookSpeedX = 2.6f;
constexpr float LookSpeedY = 1.8f;
// 上下の視点操作を反転したい場合は true にする。
constexpr bool InvertLookY = false;
// トリガーを「押した」とみなす深さ（0〜255）。
constexpr BYTE TriggerThreshold = 90;
// 振動を使わない場合は false にする。
constexpr bool EnableRumble = true;
// ----------------------------------------------------------------

// XInput のボタンに加え、トリガーとスティックの倒し込みも「ボタン」として扱う。
// こうするとタイトル画面の左右選択などを、十字キーとスティックで同じ処理にできる。
enum Button : unsigned
{
    DPadUp = XINPUT_GAMEPAD_DPAD_UP,
    DPadDown = XINPUT_GAMEPAD_DPAD_DOWN,
    DPadLeft = XINPUT_GAMEPAD_DPAD_LEFT,
    DPadRight = XINPUT_GAMEPAD_DPAD_RIGHT,
    Start = XINPUT_GAMEPAD_START,
    Back = XINPUT_GAMEPAD_BACK,
    LeftThumb = XINPUT_GAMEPAD_LEFT_THUMB,
    RightThumb = XINPUT_GAMEPAD_RIGHT_THUMB,
    LB = XINPUT_GAMEPAD_LEFT_SHOULDER,
    RB = XINPUT_GAMEPAD_RIGHT_SHOULDER,
    A = XINPUT_GAMEPAD_A,
    B = XINPUT_GAMEPAD_B,
    X = XINPUT_GAMEPAD_X,
    Y = XINPUT_GAMEPAD_Y,
    LT = 0x10000,
    RT = 0x20000,
    StickLeft = 0x40000,
    StickRight = 0x80000,
    StickUp = 0x100000,
    StickDown = 0x200000,
};

namespace Detail
{
struct State
{
    int user = -1;                 // 接続中のコントローラー番号（0〜3）。-1は未接続。
    unsigned now = 0, previous = 0; // 今回と前回のボタン状態
    float lx = 0, ly = 0, rx = 0, ry = 0;
    std::chrono::steady_clock::time_point nextSearch{};
    std::chrono::steady_clock::time_point rumbleEnd{};
    bool rumbling = false;
    // ゲーム終了時に振動が残らないよう必ず止める。
    ~State()
    {
        if (user >= 0 && rumbling)
        {
            XINPUT_VIBRATION off{};
            XInputSetState(static_cast<DWORD>(user), &off);
        }
    }
};
inline State &Get()
{
    static State state;
    return state;
}
// スティック値を -1〜1 に変換し、遊びの範囲を0にする。遊びの外側は0から滑らかに始まる。
inline void Stick(SHORT rawX, SHORT rawY, float &x, float &y)
{
    float fx = std::max(-1.0f, rawX / 32767.0f), fy = std::max(-1.0f, rawY / 32767.0f);
    float length = std::sqrt(fx * fx + fy * fy);
    if (length < StickDeadZone)
    {
        x = y = 0;
        return;
    }
    float scaled = std::min(1.0f, (length - StickDeadZone) / (1 - StickDeadZone));
    x = fx / length * scaled;
    y = fy / length * scaled;
}
} // namespace Detail

// 1フレームに1回呼ぶ。未接続の間は約1秒ごとにだけ探す（未接続の確認は処理が重いため）。
inline void Poll()
{
    auto &s = Detail::Get();
    auto clock = std::chrono::steady_clock::now();
    s.previous = s.now;
    s.now = 0;
    s.lx = s.ly = s.rx = s.ry = 0;
    XINPUT_STATE input{};
    if (s.user >= 0 && XInputGetState(static_cast<DWORD>(s.user), &input) != ERROR_SUCCESS)
    {
        s.user = -1;
        s.rumbling = false;
    }
    if (s.user < 0)
    {
        if (clock < s.nextSearch)
            return;
        s.nextSearch = clock + std::chrono::seconds(1);
        for (DWORD i = 0; i < XUSER_MAX_COUNT; ++i)
            if (XInputGetState(i, &input) == ERROR_SUCCESS)
            {
                s.user = static_cast<int>(i);
                break;
            }
        if (s.user < 0)
            return;
    }
    const auto &pad = input.Gamepad;
    s.now = pad.wButtons;
    if (pad.bLeftTrigger > TriggerThreshold)
        s.now |= LT;
    if (pad.bRightTrigger > TriggerThreshold)
        s.now |= RT;
    Detail::Stick(pad.sThumbLX, pad.sThumbLY, s.lx, s.ly);
    Detail::Stick(pad.sThumbRX, pad.sThumbRY, s.rx, s.ry);
    // 左スティックを半分以上倒したら方向ボタンとしても扱う（メニュー選択用）。
    if (s.lx < -.5f) s.now |= StickLeft;
    if (s.lx > .5f) s.now |= StickRight;
    if (s.ly > .5f) s.now |= StickUp;
    if (s.ly < -.5f) s.now |= StickDown;
    // 指定時間が過ぎた振動を止める。
    if (s.rumbling && clock >= s.rumbleEnd)
    {
        XINPUT_VIBRATION off{};
        XInputSetState(static_cast<DWORD>(s.user), &off);
        s.rumbling = false;
    }
}

inline bool Connected() { return Detail::Get().user >= 0; }
// 押している間 true。
inline bool Down(unsigned buttons) { return (Detail::Get().now & buttons) != 0; }
// 押した瞬間の1フレームだけ true。
inline bool Pressed(unsigned buttons)
{
    auto &s = Detail::Get();
    return (s.now & buttons & ~s.previous) != 0;
}
// 左スティック（移動） / 右スティック（視点）。上・右が正の値。
inline float LeftX() { return Detail::Get().lx; }
inline float LeftY() { return Detail::Get().ly; }
inline float RightX() { return Detail::Get().rx; }
inline float RightY() { return (InvertLookY ? -1.0f : 1.0f) * Detail::Get().ry; }

// キーボードのキー（仮想キーコード）に対応するコントローラーのボタン。
// 既存の「キーが押されているか」の判定にこれを足すだけで、元の処理を書き換えずに操作できる。
//   A      : E（使う・長押しで点検/修理） / R（再挑戦）
//   B      : Ctrl（しゃがむ）
//   X      : F（ライト）
//   Y      : Tab（巡回記録） / T（タイトルへ）
//   LB・L3 : Shift（走る）
//   Back   : G（点検報告） / Q（終了：一時停止・結果画面のみ）
//   Start  : Esc（一時停止）
//   十字左右: ←→（監視カメラ切替）
inline unsigned ButtonsFor(int key)
{
    switch (key)
    {
    case 'E': return A;
    case 'R': return A;
    case VK_CONTROL: return B;
    case 'F': return X;
    case VK_TAB: return Y;
    case 'T': return Y;
    case VK_SHIFT: return LB | LeftThumb;
    case 'G': return Back;
    case 'Q': return Back;
    case VK_ESCAPE: return Start;
    case VK_LEFT: return DPadLeft;
    case VK_RIGHT: return DPadRight;
    default: return 0;
    }
}
// キーに割り当てたボタンが押されているか。
inline bool HeldAs(int key)
{
    unsigned buttons = ButtonsFor(key);
    return buttons != 0 && Down(buttons);
}

// 振動させる。left は低音（重い揺れ）、right は高音（細かい揺れ）。強さは0〜1。
inline void Rumble(float left, float right, float seconds)
{
    auto &s = Detail::Get();
    if (!EnableRumble || s.user < 0)
        return;
    XINPUT_VIBRATION v{};
    v.wLeftMotorSpeed = static_cast<WORD>(std::clamp(left, 0.0f, 1.0f) * 65535);
    v.wRightMotorSpeed = static_cast<WORD>(std::clamp(right, 0.0f, 1.0f) * 65535);
    XInputSetState(static_cast<DWORD>(s.user), &v);
    s.rumbling = true;
    s.rumbleEnd = std::chrono::steady_clock::now() +
                  std::chrono::milliseconds(static_cast<int>(seconds * 1000));
}
inline void StopRumble()
{
    auto &s = Detail::Get();
    if (s.user >= 0 && s.rumbling)
    {
        XINPUT_VIBRATION off{};
        XInputSetState(static_cast<DWORD>(s.user), &off);
    }
    s.rumbling = false;
}
} // namespace Gamepad
