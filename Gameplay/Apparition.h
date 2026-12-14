// 【このファイルの役割】勤務・異変・恐怖の進行。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../World/BuildingSystems.h"
#include "TensionSettings.h"
// 人影は出現時に世界座標を確定。視点を動かしても画面に追従しない。
class Apparition
{
    float remaining = 0;
    float nextTime = TensionSettings::ApparitionStart;
    bool armed = false; // 条件に入った最初の一度だけ出現予約する
    std::mt19937 random{37};

  public:
    // 位置を用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 position{};
    float facing = 0;
    bool Visible() const
    {
        return remaining > 0;
    }
    void Reset(unsigned seed)
    {
        remaining = 0;
        nextTime = TensionSettings::ApparitionStart;
        armed = false;
        random.seed(seed);
    }
    void Update(const Stage &stage, float time, float fear, float dt, DirectX::XMFLOAT3 eye, float yaw,
                // 上下の向き（ラジアン）を用意する。後続の処理でこの値を利用する。
                float pitch, bool enabled)
    {
        remaining = std::max(0.0f, remaining - dt);
        if (!enabled)
        {
            remaining = 0;
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        }
        if (time < TensionSettings::ApparitionStart && fear < 80)
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        // 毎フレーム予約を上書きすると高恐怖時に連発するため 一度だけ設定する
        if (!armed) { armed = true; nextTime = time + 1 + static_cast<float>(random() % 6); }
        if (Visible() || time < nextTime)
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        // 前方の候補をランダム順に探索 床・天井を見ている間は待つ
        nextTime = time + 1;
        if (std::abs(pitch) > .55f)
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        std::array<float, 5> angles{0, -.10f, .10f, -.20f, .20f};
        std::shuffle(angles.begin(), angles.end(), random);
        for (float offset : angles)
            for (float distance : {5.0f, 4.0f, 6.0f})
            {
                float angle = yaw + offset;
                // 角度から正弦を求め、向きを移動方向へ変換する。
                DirectX::XMFLOAT3 point{eye.x + std::sin(angle) * distance, 0,
                                        // 角度から余弦を求め、向きを移動方向へ変換する。
                                        eye.z + std::cos(angle) * distance};
                if (BuildingSystems::InSecurityRoom(point) || !stage.CanStand(point.x, point.z))
                    continue;
                if (!ClearSight(stage, eye, {point.x, 1.65f, point.z}))
                    continue;
                position = point;
                // XとZの差から対象へ向く角度を求める。
                facing = std::atan2(eye.x - point.x, eye.z - point.z);
                remaining = 1.4f + static_cast<float>(random() % 6) * .1f;
                nextTime = time + TensionSettings::ApparitionInterval + static_cast<float>(random() % (TensionSettings::ApparitionJitter + 1));
                // この関数の残りの処理を行わず、呼び出し元へ戻る。
                return;
            }
    }
};
