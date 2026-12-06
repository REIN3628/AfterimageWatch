// 【このファイルの役割】効果音の生成と再生。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "AudioSettings.h"
#include <algorithm>
#include <cmath>
// デバイスに依存しない音量計算。X=右、Z=前、yaw=0で+Zを向く。
namespace SpatialAudio
{
struct Mix
{
    // 音量を用意する。後続の処理でこの値を利用する。
    float volume;
    float left;
    // 左右方向の入力を用意する。後続の処理でこの値を利用する。
    float right;
};
inline Mix Calculate(float dx, float dz, float yaw, float range, float gain, bool wall)
{
    // 平方根を求め、二乗から長さを計算する。
    const float distance = std::sqrt(dx * dx + dz * dz);
    // 距離の境界で急に音が切れないよう、smoothstepで0まで滑らかに下げる。
    // 値を指定した最小値から最大値の範囲へ収める。
    const float t = std::clamp(distance / range, 0.0f, 1.0f);
    const float fade = 1.0f - t * t * (3.0f - 2.0f * t);
    const float volume = gain * fade / (1.0f + AudioSettings::DistanceFalloff * distance * distance) *
                         (wall ? AudioSettings::WallGain : 1.0f);
    // 音源への方向とプレイヤーの右方向の内積で、左右を求める。
    const float pan =
        distance > 0.01f
            // 値を指定した最小値から最大値の範囲へ収める。
            ? std::clamp((dx * std::cos(yaw) - dz * std::sin(yaw)) / distance, -1.0f, 1.0f) *
                  AudioSettings::PanWidth
            : 0.0f;
    // 左右の二乗和を1にして、向きだけで全体の音量が大きく変わるのを防ぐ。
    return {volume, std::sqrt((1.0f - pan) * 0.5f), std::sqrt((1.0f + pan) * 0.5f)};
}
} // namespace SpatialAudio
