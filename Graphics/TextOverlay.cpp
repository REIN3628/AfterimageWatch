// 【このファイルの役割】DirectXによる描画。
#include "TextOverlay.h"
#include "../ThirdParty/imgui/imgui.h"
namespace
{
// Windowsの日本語文字列を、ImGuiが使うUTF-8へ変換する。
std::string Utf8(const std::wstring &text)
{
    int count = WideCharToMultiByte(
        CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0,
        nullptr, nullptr);
    // 処理の結果を用意する。後続の処理でこの値を利用する。
    std::string result(count, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), result.data(), count, nullptr,
                        nullptr);
    return result;
}
} // namespace
void TextOverlay::Draw(ID3D11DeviceContext *, const std::wstring &top, const std::wstring &bottom,
                       const std::wstring &center, float fear, bool camera, float time, float repair)
{
    auto *draw = ImGui::GetBackgroundDrawList();
    auto size = ImGui::GetIO().DisplaySize;
    // 半透明の帯をGPUで描画。画素をCPUで一つずつ調べる処理をなくす。
    // 指定範囲を塗りつぶす描画命令を追加する。
    // 通常時は帯も文字も描かない 操作対象がある時だけ下部に短く表示
    if (!top.empty()) {
        draw->AddRectFilled({0, 0}, {size.x, 70}, IM_COL32(10, 16, 18, 180));
        draw->AddText({20, 14}, IM_COL32(225, 245, 240, 255), Utf8(top).c_str());
    }
    if (!bottom.empty()) {
        const auto text = Utf8(bottom);
        const auto extent = ImGui::CalcTextSize(text.c_str());
        draw->AddRectFilled({size.x*.5f-extent.x*.5f-14, size.y-65}, {size.x*.5f+extent.x*.5f+14, size.y-20}, IM_COL32(10,16,18,170));
        draw->AddText({size.x*.5f-extent.x*.5f, size.y-56}, IM_COL32(225,245,240,255), text.c_str());
    }
    // 長押しの進捗は対象物の近くへ表示 中断・完了したフレームで消す
    if (repair > 0 && center.empty()) {
        const float fraction = std::clamp(repair / 2.f, 0.f, 1.f);
        const auto text = std::to_string(static_cast<int>(fraction * 100)) + "%";
        draw->AddText({size.x*.5f-20, size.y*.55f}, IM_COL32(230,240,235,255), text.c_str());
        draw->AddRectFilled({size.x*.5f-90,size.y*.55f+30}, {size.x*.5f+90,size.y*.55f+34}, IM_COL32(25,35,35,220));
        draw->AddRectFilled({size.x*.5f-90,size.y*.55f+30}, {size.x*.5f-90+180*fraction,size.y*.55f+34}, IM_COL32(155,200,180,255));
    }
    if (!center.empty())
    {
        // 指定範囲を塗りつぶす描画命令を追加する。
        draw->AddRectFilled({0, size.y * .3f}, {size.x, size.y * .8f}, IM_COL32(10, 16, 18, 230));
        // 指定位置へ文字を描画する命令を追加する。
        draw->AddText({size.x * .24f, size.y * .36f}, IM_COL32(240, 250, 245, 255), Utf8(center).c_str());
    }
    if (fear >= 50)
        draw->AddRect({3, 3}, {size.x - 3, size.y - 3}, IM_COL32(150, 20, 15, 140), 0, 0, 6);
    if (camera)
        for (float y = 0; y < size.y; y += 6)
            // 指定した2点を結ぶ線の描画命令を追加する。
            draw->AddLine({0, y}, {size.x, y}, IM_COL32(10, 30, 20, 35));
}
