// 【このファイルの役割】敵の知覚・探索・経路。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "Navigation.h"
#include <array>
#include <cmath>
// 逃げた後の探索の調整表。時間は秒、距離はm、速度はm/秒。
namespace SearchSettings
{
inline constexpr float Duration = 16.0f; // 移動時間込みの探索上限。永久に居座らない。
inline constexpr float PointTimeout = 6.0f; // 一地点に到達できない時は次へ進む。
inline constexpr float LookSeconds = 1.4f; // 各地点で立ち止まって見回す時間。
inline constexpr float Radius = 3.0f; // 最後に見聞きした地点の周囲を探す半径。
inline constexpr float Speed = 1.15f; // 追跡より遅く歩いて探す。
inline constexpr float TurnSpeed = 1.1f; // 見回す角速度（ラジアン/秒）。
inline constexpr float MaxDetour = 8.0f; // 一地点への迂回経路が長すぎれば候補から外す。
} // namespace SearchSettings
// このクラスにはプレイヤー位置を渡さない。最後の手掛かりだけで探索計画を作る。
class SearchBehavior
{
  public:
    enum class Action
    {
        Move,
        Look,
        Finished
    };
    void Reset()
    {
        count = cursor = 0;
        total = leg = look = 0;
    }
    static float Distance(DirectX::XMFLOAT3 a, DirectX::XMFLOAT3 b)
    {
        const float x = a.x - b.x, z = a.z - b.z;
        // 平方根を求め、二乗から長さを計算する。
        return std::sqrt(x * x + z * z);
    }
    void Begin(const Navigation &navigation, DirectX::XMFLOAT3 position, DirectX::XMFLOAT3 clue,
               float heading)
    {
        // 状態を開始時の値へ戻す。
        Reset();
        // 最初は最後に見た／聞いた地点へ。歩行グラフ上の到達可能な位置に補正する。
        auto route = navigation.Route(position, clue);
        if (route.empty())
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        points[count++] = route.back();
        const auto center = points[0];
        // 進行方向、その左右、背後の順に候補を作る。プレイヤーの逃走先は参照しない。
        for (float offset : {0.0f, 1.5707963f, -1.5707963f, 3.14159265f})
        {
            if (count == points.size())
                break;
            // 角度から正弦を求め、向きを移動方向へ変換する。
            DirectX::XMFLOAT3 candidate{center.x + std::sin(heading + offset) * SearchSettings::Radius, 0,
                                        // 角度から余弦を求め、向きを移動方向へ変換する。
                                        center.z + std::cos(heading + offset) * SearchSettings::Radius};
            route = navigation.Route(points[count - 1], candidate);
            if (route.empty())
                continue;
            const auto reachable = route.back();
            // 壁に埋まった候補を遠くへ補正した場合や、長い迂回が必要な場合は採用しない。
            if (Distance(reachable, candidate) > 1.0f ||
                Distance(reachable, center) > SearchSettings::Radius + 1.0f)
                continue;
            float length = 0;
            for (size_t i = 1; i < route.size(); ++i)
                // ベクトルの長さを、右辺の値だけ増やす。
                length += Distance(route[i - 1], route[i]);
            if (length > SearchSettings::MaxDetour)
                continue;
            bool duplicate = false;
            for (size_t i = 0; i < count; ++i)
                if (Distance(points[i], reachable) < 1.0f)
                    duplicate = true;
            if (!duplicate)
                points[count++] = reachable;
        }
    }
    DirectX::XMFLOAT3 Target() const
    {
        return cursor < count ? points[cursor] : DirectX::XMFLOAT3{};
    }
    // 経過時間を使って状態を1フレーム分進める。
    Action Update(DirectX::XMFLOAT3 position, float seconds)
    {
        // totalを、右辺の値だけ増やす。
        total += seconds;
        // legを、右辺の値だけ増やす。
        leg += seconds;
        if (cursor >= count || total >= SearchSettings::Duration)
            return Action::Finished;
        if (Distance(position, Target()) < 0.8f)
        {
            // lookを、右辺の値だけ増やす。
            look += seconds;
            if (look < SearchSettings::LookSeconds)
                return Action::Look;
        }
        // 前の条件が不成立の場合に、次の条件を確認する。
        else if (leg < SearchSettings::PointTimeout)
            return Action::Move;
        // 見回し終了または到達待ちの期限切れ。次の地点へ切り替える。
        // 番号や回数を1つ進める、または戻す。
        ++cursor;
        leg = look = 0;
        return cursor < count ? Action::Move : Action::Finished;
    }

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    std::array<DirectX::XMFLOAT3, 4> points{}; // 手掛かりの地点＋周囲の最大3地点。
    size_t count = 0, cursor = 0;
    float total = 0, leg = 0, look = 0;
};
