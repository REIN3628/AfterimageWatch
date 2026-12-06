// 【このファイルの役割】DirectXによる描画。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// このファイルで使用する宣言を "StageRenderer.h" から読み込む。
#include "StageRenderer.h"
// 達成数・修復進捗・捕まった時の赤い枠を描く。
// Renderer::DrawMissionHUD関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Renderer::DrawMissionHUD(int completed, float progress, bool focused, bool escaped, bool failed)
// ここから処理・データのまとまりを開始する。
{
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11DeviceContext1> overlay;
    // DirectX処理が失敗した場合に例外を発生させる。
    Check(context.As(&overlay));
    // rectangleという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto rectangle = [&](LONG x, LONG y, LONG w, LONG h, const std::array<float, 4> &color) {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        D3D11_RECT rect{x, y, x + w, y + h};
        // ClearViewを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        overlay->ClearView(target.Get(), color.data(), &rect, 1);
        // ここまでで処理・データのまとまりを閉じる。
    };
    // 条件 (failed) が成立すると、続く処理へ進む。
    if (failed)
    // ここから処理・データのまとまりを開始する。
    {
        // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        rectangle(0, 0, width, 12, {.65f, .03f, .02f, 1});
        // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        rectangle(0, height - 12, width, 12, {.65f, .03f, .02f, 1});
        // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        rectangle(0, 0, 12, height, {.65f, .03f, .02f, 1});
        // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        rectangle(width - 12, 0, 12, height, {.65f, .03f, .02f, 1});
        // ここまでで処理・データのまとまりを閉じる。
    }
    // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    rectangle(16, 16, 132, 36, {.025f, .04f, .06f, 1});
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 3; ++i)
        // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        rectangle(24 + i * 40, 24, 30, 20,
                  // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                  i < completed
                      ? std::array<float, 4>{.12f, .85f, .35f, 1}
                      // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                      : std::array<float, 4>{.6f, .19f, .06f, 1});
    // X方向の座標または番号を用意する。右辺の値を初期値として設定する。
    LONG x = static_cast<LONG>(width / 2), y = static_cast<LONG>(height / 2);
    // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
    std::array<float, 4> color =
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        focused ? std::array<float, 4>{.1f, 1, .4f, 1} : std::array<float, 4>{.8f, .85f, .9f, 1};
    // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    rectangle(x - 7, y - 1, 15, 3, color);
    // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    rectangle(x - 1, y - 7, 3, 15, color);
    // 条件 (focused || escaped) が成立すると、続く処理へ進む。
    if (focused || escaped)
    // ここから処理・データのまとまりを開始する。
    {
        // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        rectangle(x - 101, y + 29, 202, 12, {.03f, .05f, .07f, 1});
        // 値を指定した最小値から最大値の範囲へ収める。
        rectangle(x - 100, y + 30, static_cast<LONG>(200 * (escaped ? 1 : std::clamp(progress, 0.0f, 1.0f))),
                  // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                  10, {.15f, .9f, .4f, 1});
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
}
