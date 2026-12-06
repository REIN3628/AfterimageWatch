// 【このファイルの役割】DirectXによる描画。
#include "StageRenderer.h"
// 達成数・修復進捗・捕まった時の赤い枠を描く。
void Renderer::DrawMissionHUD(int completed, float progress, bool focused, bool escaped, bool failed)
{
    ComPtr<ID3D11DeviceContext1> overlay;
    // DirectX処理が失敗した場合に例外を発生させる。
    Check(context.As(&overlay));
    auto rectangle = [&](LONG x, LONG y, LONG w, LONG h, const std::array<float, 4> &color) {
        D3D11_RECT rect{x, y, x + w, y + h};
        overlay->ClearView(target.Get(), color.data(), &rect, 1);
    };
    if (failed)
    {
        rectangle(0, 0, width, 12, {.65f, .03f, .02f, 1});
        rectangle(0, height - 12, width, 12, {.65f, .03f, .02f, 1});
        rectangle(0, 0, 12, height, {.65f, .03f, .02f, 1});
        rectangle(width - 12, 0, 12, height, {.65f, .03f, .02f, 1});
    }
    rectangle(16, 16, 132, 36, {.025f, .04f, .06f, 1});
    for (int i = 0; i < 3; ++i)
        rectangle(24 + i * 40, 24, 30, 20,
                  i < completed
                      ? std::array<float, 4>{.12f, .85f, .35f, 1}
                      : std::array<float, 4>{.6f, .19f, .06f, 1});
    LONG x = static_cast<LONG>(width / 2), y = static_cast<LONG>(height / 2);
    std::array<float, 4> color =
        focused ? std::array<float, 4>{.1f, 1, .4f, 1} : std::array<float, 4>{.8f, .85f, .9f, 1};
    rectangle(x - 7, y - 1, 15, 3, color);
    rectangle(x - 1, y - 7, 3, 15, color);
    if (focused || escaped)
    {
        rectangle(x - 101, y + 29, 202, 12, {.03f, .05f, .07f, 1});
        // 値を指定した最小値から最大値の範囲へ収める。
        rectangle(x - 100, y + 30, static_cast<LONG>(200 * (escaped ? 1 : std::clamp(progress, 0.0f, 1.0f))),
                  10, {.15f, .9f, .4f, 1});
    }
}
