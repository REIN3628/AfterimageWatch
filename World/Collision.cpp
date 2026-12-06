// 【このファイルの役割】ステージの配置と衝突。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// このファイルで使用する宣言を "Collision.h" から読み込む。
#include "Collision.h"
// ClearSight関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
bool ClearSight(const Stage &stage, DirectX::XMFLOAT3 from, DirectX::XMFLOAT3 to)
// ここから処理・データのまとまりを開始する。
{
    // originという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float origin[] = {from.x, from.y, from.z}, delta[] = {to.x - from.x, to.y - from.y, to.z - from.z};
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (const auto &box : stage.boxes)
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (!box.solid) が成立すると、続く処理へ進む。
        if (!box.solid)
            // 今回の繰り返しをここで終え、次の要素へ進む。
            continue;
        // centerという名前の作業用データを用意する。右辺の値を初期値として設定する。
        float center[] = {box.position.x, box.position.y, box.position.z},
              // size[]を、右辺の値へ更新する。
            size[] = {box.size.x, box.size.y, box.size.z};
        // enterという名前の作業用データを用意する。右辺の値を初期値として設定する。
        float enter = 0, leave = 1;
        // intersectsという名前の作業用データを用意する。右辺の値を初期値として設定する。
        bool intersects = true;
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int axis = 0; axis < 3; ++axis)
        // ここから処理・データのまとまりを開始する。
        {
            // lowという名前の作業用データを用意する。右辺の値を初期値として設定する。
            float low = center[axis] - size[axis] * .5f, high = center[axis] + size[axis] * .5f;
            // 条件 (std::abs(delta[axis]) < .00001f) が成立すると、続く処理へ進む。
            if (std::abs(delta[axis]) < .00001f)
            // ここから処理・データのまとまりを開始する。
            {
                // 条件 (origin[axis] < low || origin[axis] > high) が成立すると、続く処理へ進む。
                if (origin[axis] < low || origin[axis] > high)
                // ここから処理・データのまとまりを開始する。
                {
                    // ersectsという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    intersects = false;
                    // 現在の繰り返し、またはswitchの分岐から抜ける。
                    break;
                    //
                }
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 直前の条件が成立しなかった場合の処理を行う。
            else
            // ここから処理・データのまとまりを開始する。
            {
                // aという名前の作業用データを用意する。右辺の値を初期値として設定する。
                float a = (low - origin[axis]) / delta[axis], b = (high - origin[axis]) / delta[axis];
                // 条件 (a > b) が成立すると、続く処理へ進む。
                if (a > b)
                    // std::swapを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                    std::swap(a, b);
                // 2つの値の大きい方を選ぶ。
                enter = std::max(enter, a);
                // 2つの値の小さい方を選ぶ。
                leave = std::min(leave, b);
                // 条件 (enter > leave) が成立すると、続く処理へ進む。
                if (enter > leave)
                // ここから処理・データのまとまりを開始する。
                {
                    // ersectsという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    intersects = false;
                    // 現在の繰り返し、またはswitchの分岐から抜ける。
                    break;
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // ここまでで処理・データのまとまりを閉じる。
            }
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 条件 (intersects && leave > .001f && enter < .999f) が成立すると、続く処理へ進む。
        if (intersects && leave > .001f && enter < .999f)
            // 計算した false を呼び出し元へ返す。
            return false;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 計算した true を呼び出し元へ返す。
    return true;
    // ここまでで処理・データのまとまりを閉じる。
}
