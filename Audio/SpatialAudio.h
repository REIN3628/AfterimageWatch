// 【このファイルの役割】効果音の生成と再生。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "AudioSettings.h" から読み込む。
#include "AudioSettings.h"
// このファイルで使用する宣言を <algorithm> から読み込む。
#include <algorithm>
// このファイルで使用する宣言を <cmath> から読み込む。
#include <cmath>
// デバイスに依存しない音量計算。X=右、Z=前、yaw=0で+Zを向く。
// この範囲の名前をまとめ、他の機能と名前が衝突するのを防ぐ。
namespace SpatialAudio
// ここから処理・データのまとまりを開始する。
{
// 関連する値や処理、状態の名前をひとつの型として定義する。
struct Mix
// ここから処理・データのまとまりを開始する。
{
    // 音量を用意する。後続の処理でこの値を利用する。
    float volume;
    // leftという名前の作業用データを用意する。後続の処理でこの値を利用する。
    float left;
    // 左右方向の入力を用意する。後続の処理でこの値を利用する。
    float right;
    // ここまでで処理・データのまとまりを閉じる。
};
// Calculateを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
inline Mix Calculate(float dx, float dz, float yaw, float range, float gain, bool wall)
// ここから処理・データのまとまりを開始する。
{
    // 平方根を求め、二乗から長さを計算する。
    const float distance = std::sqrt(dx * dx + dz * dz);
    // 距離の境界で急に音が切れないよう、smoothstepで0まで滑らかに下げる。
    // 値を指定した最小値から最大値の範囲へ収める。
    const float t = std::clamp(distance / range, 0.0f, 1.0f);
    // fadeという名前の作業用データを用意する。右辺の値を初期値として設定する。
    const float fade = 1.0f - t * t * (3.0f - 2.0f * t);
    // 音量を用意する。右辺の値を初期値として設定する。
    const float volume = gain * fade / (1.0f + AudioSettings::DistanceFalloff * distance * distance) *
                         // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                         (wall ? AudioSettings::WallGain : 1.0f);
    // 音源への方向とプレイヤーの右方向の内積で、左右を求める。
    // panという名前の作業用データを用意する。右辺の値を初期値として設定する。
    const float pan =
        distance > 0.01f
            // 値を指定した最小値から最大値の範囲へ収める。
            ? std::clamp((dx * std::cos(yaw) - dz * std::sin(yaw)) / distance, -1.0f, 1.0f) *
                  // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                  AudioSettings::PanWidth
            // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
            : 0.0f;
    // 左右の二乗和を1にして、向きだけで全体の音量が大きく変わるのを防ぐ。
    // 計算した {volume, std::sqrt((1.0f - pan) * 0.5f), std::sqrt((1.0f + pan) * 0.5f)} を呼び出し元へ返す。
    return {volume, std::sqrt((1.0f - pan) * 0.5f), std::sqrt((1.0f + pan) * 0.5f)};
    // ここまでで処理・データのまとまりを閉じる。
}
// 直前のまとまりを閉じ、続く宣言や処理につなげる。
} // namespace SpatialAudio
