// 【このファイルの役割】敵の知覚・探索・経路。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を <DirectXMath.h> から読み込む。
#include <DirectXMath.h>
// このファイルで使用する宣言を <algorithm> から読み込む。
#include <algorithm>
// このファイルで使用する宣言を <cmath> から読み込む。
#include <cmath>
// 敵が修復音に気づく設定。AudioSettings.h（プレイヤーが聞く音量）とは別。
// この範囲の名前をまとめ、他の機能と名前が衝突するのを防ぐ。
namespace RepairHearingSettings
// ここから処理・データのまとまりを開始する。
{
// PulseSecondsという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float PulseSeconds = 0.65f; // 修復音が発生する間隔。
// Rangeという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float Range = 10.0f; // これ以上離れると音を認識しない。
// Thresholdという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float Threshold = 1.5f; // 疑いがこの値に達すると調査開始。
// DecayPerSecondという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float DecayPerSecond = 0.25f; // 修復をやめると疑いが徐々に薄れる。
// WallMultiplierという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float WallMultiplier = 0.7f; // 壁・高い家具の向こうの音は弱い。
// CooldownSecondsという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float CooldownSeconds = 2.0f; // 調査指示を連発しないための間隔。
// SameSourceDistanceという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float SameSourceDistance = 2.0f; // 別の装置の音を同じ音として合算しない。
// 直前のまとまりを閉じ、続く宣言や処理につなげる。
} // namespace RepairHearingSettings
// 音の履歴だけを管理。プレイヤーの現在位置や乱数に頼らず、聞いた音で判断する。
// 関連する値や処理、状態の名前をひとつの型として定義する。
class RepairHearing
// ここから処理・データのまとまりを開始する。
{
    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // Reset関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Reset()
    // ここから処理・データのまとまりを開始する。
    {
        // suspicionを、右辺の値へ更新する。
        suspicion = cooldown = 0;
        // hasSourceを、右辺の値へ更新する。
        hasSource = false;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Update関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Update(float seconds)
    // ここから処理・データのまとまりを開始する。
    {
        // 2つの値の大きい方を選ぶ。
        seconds = std::max(seconds, 0.0f);
        // 2つの値の大きい方を選ぶ。
        suspicion = std::max(0.0f, suspicion - RepairHearingSettings::DecayPerSecond * seconds);
        // 2つの値の大きい方を選ぶ。
        cooldown = std::max(0.0f, cooldown - seconds);
        // 条件 (suspicion == 0) が成立すると、続く処理へ進む。
        if (suspicion == 0)
            // hasSourceを、右辺の値へ更新する。
            hasSource = false;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Hear関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool Hear(DirectX::XMFLOAT3 source, float distance, bool behindWall)
    // ここから処理・データのまとまりを開始する。
    {
        // 型や名前を短く記述できるようにする。
        using namespace RepairHearingSettings;
        // 条件 (distance >= Range || cooldown > 0) が成立すると、続く処理へ進む。
        if (distance >= Range || cooldown > 0)
            // 計算した false を呼び出し元へ返す。
            return false;
        // X方向の移動量を用意する。右辺の値を初期値として設定する。
        const float dx = source.x - previousSource.x, dz = source.z - previousSource.z;
        // 違う場所の小さな音を足し合わせて、突然調査に来るのを防ぐ。
        // 条件 (hasSource && dx * dx + dz * dz > SameSourceDistance * SameSourceDistance) が成立すると、続く処理へ進む。
        if (hasSource && dx * dx + dz * dz > SameSourceDistance * SameSourceDistance)
            // suspicionを、右辺の値へ更新する。
            suspicion = 0;
        // previousSourceを、右辺の値へ更新する。
        previousSource = source;
        // hasSourceを、右辺の値へ更新する。
        hasSource = true;
        // 近い音は強く、遠い音は弱い。遠距離・壁越しでは何度も聞く必要がある。
        // 値を指定した最小値から最大値の範囲へ収める。
        const float proximity = 1.0f - std::clamp(distance / Range, 0.0f, 1.0f);
        // suspicionを、右辺の値だけ増やす。
        suspicion += (0.35f + 0.65f * proximity) * (behindWall ? WallMultiplier : 1.0f);
        // 条件 (suspicion < Threshold) が成立すると、続く処理へ進む。
        if (suspicion < Threshold)
            // 計算した false を呼び出し元へ返す。
            return false;
        // suspicionを、右辺の値へ更新する。
        suspicion = 0;
        // hasSourceを、右辺の値へ更新する。
        hasSource = false;
        // cooldownを、右辺の値へ更新する。
        cooldown = CooldownSeconds;
        // 計算した true を呼び出し元へ返す。
        return true;
        // ここまでで処理・データのまとまりを閉じる。
    }

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    // suspicionという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float suspicion = 0, cooldown = 0;
    // hasSourceという名前の作業用データを用意する。右辺の値を初期値として設定する。
    bool hasSource = false;
    // previousSourceという名前の作業用データを用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 previousSource{};
    // ここまでで処理・データのまとまりを閉じる。
};
