// 【このファイルの役割】敵の知覚・探索・経路。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include <DirectXMath.h>
#include <algorithm>
#include <cmath>
// 敵が修復音に気づく設定。AudioSettings.h（プレイヤーが聞く音量）とは別。
namespace RepairHearingSettings
{
inline constexpr float PulseSeconds = 0.65f; // 修復音が発生する間隔。
inline constexpr float Range = 10.0f; // これ以上離れると音を認識しない。
inline constexpr float Threshold = 1.5f; // 疑いがこの値に達すると調査開始。
inline constexpr float DecayPerSecond = 0.25f; // 修復をやめると疑いが徐々に薄れる。
inline constexpr float WallMultiplier = 0.7f; // 壁・高い家具の向こうの音は弱い。
inline constexpr float CooldownSeconds = 2.0f; // 調査指示を連発しないための間隔。
inline constexpr float SameSourceDistance = 2.0f; // 別の装置の音を同じ音として合算しない。
} // namespace RepairHearingSettings
// 音の履歴だけを管理。プレイヤーの現在位置や乱数に頼らず、聞いた音で判断する。
class RepairHearing
{
  public:
    void Reset()
    {
        suspicion = cooldown = 0;
        hasSource = false;
    }
    void Update(float seconds)
    {
        seconds = std::max(seconds, 0.0f);
        suspicion = std::max(0.0f, suspicion - RepairHearingSettings::DecayPerSecond * seconds);
        cooldown = std::max(0.0f, cooldown - seconds);
        if (suspicion == 0)
            hasSource = false;
    }
    bool Hear(DirectX::XMFLOAT3 source, float distance, bool behindWall)
    {
        // 型や名前を短く記述できるようにする。
        using namespace RepairHearingSettings;
        if (distance >= Range || cooldown > 0)
            return false;
        const float dx = source.x - previousSource.x, dz = source.z - previousSource.z;
        // 違う場所の小さな音を足し合わせて、突然調査に来るのを防ぐ。
        if (hasSource && dx * dx + dz * dz > SameSourceDistance * SameSourceDistance)
            suspicion = 0;
        previousSource = source;
        hasSource = true;
        // 近い音は強く、遠い音は弱い。遠距離・壁越しでは何度も聞く必要がある。
        // 値を指定した最小値から最大値の範囲へ収める。
        const float proximity = 1.0f - std::clamp(distance / Range, 0.0f, 1.0f);
        // suspicionを、右辺の値だけ増やす。
        suspicion += (0.35f + 0.65f * proximity) * (behindWall ? WallMultiplier : 1.0f);
        if (suspicion < Threshold)
            return false;
        suspicion = 0;
        hasSource = false;
        cooldown = CooldownSeconds;
        return true;
    }

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    float suspicion = 0, cooldown = 0;
    bool hasSource = false;
    DirectX::XMFLOAT3 previousSource{};
};
