// 【このファイルの役割】敵の知覚・探索・経路。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "Navigation.h" から読み込む。
#include "Navigation.h"
// このファイルで使用する宣言を <array> から読み込む。
#include <array>
// このファイルで使用する宣言を <cmath> から読み込む。
#include <cmath>
// 逃げた後の探索の調整表。時間は秒、距離はm、速度はm/秒。
// この範囲の名前をまとめ、他の機能と名前が衝突するのを防ぐ。
namespace SearchSettings
// ここから処理・データのまとまりを開始する。
{
// Durationという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float Duration = 16.0f; // 移動時間込みの探索上限。永久に居座らない。
// PointTimeoutという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float PointTimeout = 6.0f; // 一地点に到達できない時は次へ進む。
// LookSecondsという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float LookSeconds = 1.4f; // 各地点で立ち止まって見回す時間。
// Radiusという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float Radius = 3.0f; // 最後に見聞きした地点の周囲を探す半径。
// Speedという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float Speed = 1.15f; // 追跡より遅く歩いて探す。
// TurnSpeedという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float TurnSpeed = 1.1f; // 見回す角速度（ラジアン/秒）。
// MaxDetourという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float MaxDetour = 8.0f; // 一地点への迂回経路が長すぎれば候補から外す。
// 直前のまとまりを閉じ、続く宣言や処理につなげる。
} // namespace SearchSettings
// このクラスにはプレイヤー位置を渡さない。最後の手掛かりだけで探索計画を作る。
// 関連する値や処理、状態の名前をひとつの型として定義する。
class SearchBehavior
// ここから処理・データのまとまりを開始する。
{
    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // 関連する値や処理、状態の名前をひとつの型として定義する。
    enum class Action
    // ここから処理・データのまとまりを開始する。
    {
        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
        Move,
        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
        Look,
        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
        Finished
        // ここまでで処理・データのまとまりを閉じる。
    };
    // Reset関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Reset()
    // ここから処理・データのまとまりを開始する。
    {
        // countを、右辺の値へ更新する。
        count = cursor = 0;
        // totalを、右辺の値へ更新する。
        total = leg = look = 0;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Distance関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    static float Distance(DirectX::XMFLOAT3 a, DirectX::XMFLOAT3 b)
    // ここから処理・データのまとまりを開始する。
    {
        // X方向の座標または番号を用意する。右辺の値を初期値として設定する。
        const float x = a.x - b.x, z = a.z - b.z;
        // 平方根を求め、二乗から長さを計算する。
        return std::sqrt(x * x + z * z);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Begin関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Begin(const Navigation &navigation, DirectX::XMFLOAT3 position, DirectX::XMFLOAT3 clue,
               // headingという名前の作業用データを用意する。後続の処理でこの値を利用する。
               float heading)
    // ここから処理・データのまとまりを開始する。
    {
        // 状態を開始時の値へ戻す。
        Reset();
        // 最初は最後に見た／聞いた地点へ。歩行グラフ上の到達可能な位置に補正する。
        // 移動経路を用意する。右辺の値を初期値として設定する。
        auto route = navigation.Route(position, clue);
        // 条件 (route.empty()) が成立すると、続く処理へ進む。
        if (route.empty())
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        // backを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        points[count++] = route.back();
        // centerという名前の作業用データを用意する。右辺の値を初期値として設定する。
        const auto center = points[0];
        // 進行方向、その左右、背後の順に候補を作る。プレイヤーの逃走先は参照しない。
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (float offset : {0.0f, 1.5707963f, -1.5707963f, 3.14159265f})
        // ここから処理・データのまとまりを開始する。
        {
            // 条件 (count == points.size()) が成立すると、続く処理へ進む。
            if (count == points.size())
                // 現在の繰り返し、またはswitchの分岐から抜ける。
                break;
            // 角度から正弦を求め、向きを移動方向へ変換する。
            DirectX::XMFLOAT3 candidate{center.x + std::sin(heading + offset) * SearchSettings::Radius, 0,
                                        // 角度から余弦を求め、向きを移動方向へ変換する。
                                        center.z + std::cos(heading + offset) * SearchSettings::Radius};
            // 移動経路を、右辺の値へ更新する。
            route = navigation.Route(points[count - 1], candidate);
            // 条件 (route.empty()) が成立すると、続く処理へ進む。
            if (route.empty())
                // 今回の繰り返しをここで終え、次の要素へ進む。
                continue;
            // reachableという名前の作業用データを用意する。右辺の値を初期値として設定する。
            const auto reachable = route.back();
            // 壁に埋まった候補を遠くへ補正した場合や、長い迂回が必要な場合は採用しない。
            // 条件 (Distance(reachable, candidate) > 1.0f || が成立すると、続く処理へ進む。
            if (Distance(reachable, candidate) > 1.0f ||
                // Distanceを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                Distance(reachable, center) > SearchSettings::Radius + 1.0f)
                // 今回の繰り返しをここで終え、次の要素へ進む。
                continue;
            // ベクトルの長さを用意する。右辺の値を初期値として設定する。
            float length = 0;
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (size_t i = 1; i < route.size(); ++i)
                // ベクトルの長さを、右辺の値だけ増やす。
                length += Distance(route[i - 1], route[i]);
            // 条件 (length > SearchSettings::MaxDetour) が成立すると、続く処理へ進む。
            if (length > SearchSettings::MaxDetour)
                // 今回の繰り返しをここで終え、次の要素へ進む。
                continue;
            // duplicateという名前の作業用データを用意する。右辺の値を初期値として設定する。
            bool duplicate = false;
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (size_t i = 0; i < count; ++i)
                // 条件 (Distance(points[i], reachable) < 1.0f) が成立すると、続く処理へ進む。
                if (Distance(points[i], reachable) < 1.0f)
                    // duplicateを、右辺の値へ更新する。
                    duplicate = true;
            // 条件 (!duplicate) が成立すると、続く処理へ進む。
            if (!duplicate)
                // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                points[count++] = reachable;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Targetという名前の作業用データを用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 Target() const
    // ここから処理・データのまとまりを開始する。
    {
        // 計算した cursor < count ? points[cursor] : DirectX::XMFLOAT3{} を呼び出し元へ返す。
        return cursor < count ? points[cursor] : DirectX::XMFLOAT3{};
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 経過時間を使って状態を1フレーム分進める。
    Action Update(DirectX::XMFLOAT3 position, float seconds)
    // ここから処理・データのまとまりを開始する。
    {
        // totalを、右辺の値だけ増やす。
        total += seconds;
        // legを、右辺の値だけ増やす。
        leg += seconds;
        // 条件 (cursor >= count || total >= SearchSettings::Duration) が成立すると、続く処理へ進む。
        if (cursor >= count || total >= SearchSettings::Duration)
            // 計算した Action::Finished を呼び出し元へ返す。
            return Action::Finished;
        // 条件 (Distance(position, Target()) < 0.8f) が成立すると、続く処理へ進む。
        if (Distance(position, Target()) < 0.8f)
        // ここから処理・データのまとまりを開始する。
        {
            // lookを、右辺の値だけ増やす。
            look += seconds;
            // 条件 (look < SearchSettings::LookSeconds) が成立すると、続く処理へ進む。
            if (look < SearchSettings::LookSeconds)
                // 計算した Action::Look を呼び出し元へ返す。
                return Action::Look;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 前の条件が不成立の場合に、次の条件を確認する。
        else if (leg < SearchSettings::PointTimeout)
            // 計算した Action::Move を呼び出し元へ返す。
            return Action::Move;
        // 見回し終了または到達待ちの期限切れ。次の地点へ切り替える。
        // 番号や回数を1つ進める、または戻す。
        ++cursor;
        // legを、右辺の値へ更新する。
        leg = look = 0;
        // 計算した cursor < count ? Action::Move : Action::Finished を呼び出し元へ返す。
        return cursor < count ? Action::Move : Action::Finished;
        // ここまでで処理・データのまとまりを閉じる。
    }

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
    std::array<DirectX::XMFLOAT3, 4> points{}; // 手掛かりの地点＋周囲の最大3地点。
    // countという名前の作業用データを用意する。右辺の値を初期値として設定する。
    size_t count = 0, cursor = 0;
    // totalという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float total = 0, leg = 0, look = 0;
    // ここまでで処理・データのまとまりを閉じる。
};
