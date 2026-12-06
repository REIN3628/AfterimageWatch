// 【このファイルの役割】プレイヤーの移動と入力。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// このファイルで使用する宣言を "PlayerController.h" から読み込む。
#include "PlayerController.h"
// このファイルで使用する宣言を "../Gameplay/TensionSettings.h" から読み込む。
#include "../Gameplay/TensionSettings.h"
// このファイルで使用する宣言を <windows.h> から読み込む。
#include <windows.h>
// 型や名前を短く記述できるようにする。
using DirectX::XMFLOAT3;
// この範囲の名前をまとめ、他の機能と名前が衝突するのを防ぐ。
namespace
// ここから処理・データのまとまりを開始する。
{
// Held関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
bool Held(int key)
// ここから処理・データのまとまりを開始する。
{
    // 0x8000のビットが立っていれば現在押されている。押されている間だけtrueを返す。
    return (GetAsyncKeyState(key) & 0x8000) != 0;
    // ここまでで処理・データのまとまりを閉じる。
}
// 直前のまとまりを閉じ、続く宣言や処理につなげる。
} // namespace
// カメラの高さは固定。斜め移動の速度を正規化し、小刻みな移動で薄い壁のすり抜けを防ぐ。
// PlayerController::Move関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void PlayerController::Move(const Stage &stage, XMFLOAT3 &eye, float yaw, float seconds)
// ここから処理・データのまとまりを開始する。
{
    // Wで前進、Sで後退。同時押しは0になり前後へ移動しない。
    float forward = (Held('W') ? 1.0f : 0.0f) - (Held('S') ? 1.0f : 0.0f);
    // Dで右移動、Aで左移動。同時押しは0になる。
    float right = (Held('D') ? 1.0f : 0.0f) - (Held('A') ? 1.0f : 0.0f);
    // 入力方向を移動量に変換し、壁との衝突を調べながら移動する。
    MoveInput(stage, eye, yaw, seconds, forward, right, Held(VK_SHIFT));
    // ここまでで処理・データのまとまりを閉じる。
}
// PlayerController::MoveInput関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void PlayerController::MoveInput(const Stage &stage, XMFLOAT3 &eye, float yaw, float seconds, float forward,
                                 // 左右方向の入力を用意する。後続の処理でこの値を利用する。
                                 float right, bool sprint)
// ここから処理・データのまとまりを開始する。
{
    // 時間を0〜0.05秒へ制限する。処理が止まった直後に一度で遠くへ飛ぶのを防ぐ。
    seconds = std::clamp(seconds, 0.0f, .05f);
    // 入力方向の長さを求める。後でこの長さで割り、斜め移動が速くなるのを防ぐ。
    float length = std::sqrt(forward * forward + right * right);
    // 条件 (length < .01f) が成立すると、続く処理へ進む。
    if (length < .01f)
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // Shift押下中はダッシュ速度、それ以外は歩行速度を選ぶ。速度の変更先はTensionSettings.h。
    float speed = sprint ? TensionSettings::PlayerSprintSpeed : TensionSettings::PlayerWalkSpeed;
    // 前後・左右の入力を視点の向きで回転し、今回のX移動量を求める。
    float dx = (std::sin(yaw) * forward + std::cos(yaw) * right) / length * speed * seconds;
    // 視点の向きに合わせたZ移動量。速度×秒数でフレーム差を吸収する。
    float dz = (std::cos(yaw) * forward - std::sin(yaw) * right) / length * speed * seconds;
    // 1回の移動を約8cm以下に分割し、薄い壁を飛び越えるのを防ぐ。
    int steps = std::max(1, static_cast<int>(std::ceil(std::max(std::abs(dx), std::abs(dz)) / .08f)));
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < steps; ++i)
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (stage.CanStand(eye.x + dx / steps, eye.z)) が成立すると、続く処理へ進む。
        if (stage.CanStand(eye.x + dx / steps, eye.z))
            // 衝突しないことを確認できたX方向へ、分割した距離だけ進む。
            eye.x += dx / steps;
        // 条件 (stage.CanStand(eye.x, eye.z + dz / steps)) が成立すると、続く処理へ進む。
        if (stage.CanStand(eye.x, eye.z + dz / steps))
            // 衝突しないことを確認できたZ方向へ進む。Xと別判定にして壁沿いに滑れる。
            eye.z += dz / steps;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
}
