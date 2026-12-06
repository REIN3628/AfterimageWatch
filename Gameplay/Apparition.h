// 【このファイルの役割】勤務・異変・恐怖の進行。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../World/BuildingSystems.h" から読み込む。
#include "../World/BuildingSystems.h"
// 人影は出現時に世界座標を確定。視点を動かしても画面に追従しない。
// 関連する値や処理、状態の名前をひとつの型として定義する。
class Apparition
// ここから処理・データのまとまりを開始する。
{
    // 残り時間を用意する。右辺の値を初期値として設定する。
    float remaining = 0;
    // 次に出現を試す時刻を用意する。右辺の値を初期値として設定する。
    float nextTime = 270;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::mt19937 random{37};

    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // 位置を用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 position{};
    // facingという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float facing = 0;
    // Visible関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool Visible() const
    // ここから処理・データのまとまりを開始する。
    {
        // 計算した remaining > 0 を呼び出し元へ返す。
        return remaining > 0;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Reset関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Reset(unsigned seed)
    // ここから処理・データのまとまりを開始する。
    {
        // 残り時間を、右辺の値へ更新する。
        remaining = 0;
        // 次に出現を試す時刻を、右辺の値へ更新する。
        nextTime = 270;
        // seedを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        random.seed(seed);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Update関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Update(const Stage &stage, float time, float fear, float dt, DirectX::XMFLOAT3 eye, float yaw,
                // 上下の向き（ラジアン）を用意する。後続の処理でこの値を利用する。
                float pitch, bool enabled)
    // ここから処理・データのまとまりを開始する。
    {
        // 2つの値の大きい方を選ぶ。
        remaining = std::max(0.0f, remaining - dt);
        // 条件 (!enabled) が成立すると、続く処理へ進む。
        if (!enabled)
        // ここから処理・データのまとまりを開始する。
        {
            // 残り時間を、右辺の値へ更新する。
            remaining = 0;
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 条件 (time < 270 && fear < 80) が成立すると、続く処理へ進む。
        if (time < 270 && fear < 80)
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        // 条件 (fear >= 80 && time < 270) が成立すると、続く処理へ進む。
        if (fear >= 80 && time < 270)
            // 2つの値の小さい方を選ぶ。
            nextTime = std::min(nextTime, time + 1);
        // 条件 (Visible() || time < nextTime) が成立すると、続く処理へ進む。
        if (Visible() || time < nextTime)
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        // 視線正面から探索。床・天井を見ているときは出現を待つ。
        // 次に出現を試す時刻を、右辺の値へ更新する。
        nextTime = time + 1;
        // 条件 (std::abs(pitch) > .55f) が成立すると、続く処理へ進む。
        if (std::abs(pitch) > .55f)
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        // anglesという名前の作業用データを用意する。右辺の値を初期値として設定する。
        const float angles[] = {0, -.10f, .10f, -.20f, .20f};
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (float offset : angles)
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (float distance : {8.0f, 6.0f, 4.0f})
            // ここから処理・データのまとまりを開始する。
            {
                // angleという名前の作業用データを用意する。右辺の値を初期値として設定する。
                float angle = yaw + offset;
                // 角度から正弦を求め、向きを移動方向へ変換する。
                DirectX::XMFLOAT3 point{eye.x + std::sin(angle) * distance, 0,
                                        // 角度から余弦を求め、向きを移動方向へ変換する。
                                        eye.z + std::cos(angle) * distance};
                // 条件 (!stage.CanStand(point.x, point.z)) が成立すると、続く処理へ進む。
                if (!stage.CanStand(point.x, point.z))
                    // 今回の繰り返しをここで終え、次の要素へ進む。
                    continue;
                // 条件 (!ClearSight(stage, eye, {point.x, 1.65f, point.z})) が成立すると、続く処理へ進む。
                if (!ClearSight(stage, eye, {point.x, 1.65f, point.z}))
                    // 今回の繰り返しをここで終え、次の要素へ進む。
                    continue;
                // 位置を、右辺の値へ更新する。
                position = point;
                // XとZの差から対象へ向く角度を求める。
                facing = std::atan2(eye.x - point.x, eye.z - point.z);
                // 残り時間を、右辺の値へ更新する。
                remaining = 1.4f;
                // 次に出現を試す時刻を、右辺の値へ更新する。
                nextTime = time + 12 + static_cast<float>(random() % 9);
                // この関数の残りの処理を行わず、呼び出し元へ戻る。
                return;
                // ここまでで処理・データのまとまりを閉じる。
            }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
};
