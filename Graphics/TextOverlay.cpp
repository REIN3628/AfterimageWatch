// 【このファイルの役割】DirectXによる描画。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// このファイルで使用する宣言を "TextOverlay.h" から読み込む。
#include "TextOverlay.h"
// このファイルで使用する宣言を "../ThirdParty/imgui/imgui.h" から読み込む。
#include "../ThirdParty/imgui/imgui.h"
// この範囲の名前をまとめ、他の機能と名前が衝突するのを防ぐ。
namespace
// ここから処理・データのまとまりを開始する。
{
// Windowsの日本語文字列を、ImGuiが使うUTF-8へ変換する。
// Utf8関数の入力と戻り値の型を定義する。&付き引数は元のデータを参照する。
std::string Utf8(const std::wstring &text)
// ここから処理・データのまとまりを開始する。
{
    // countという名前の作業用データを用意する。右辺の値を初期値として設定する。
    int count = WideCharToMultiByte(
        CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0,
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        nullptr, nullptr);
    // 処理の結果を用意する。後続の処理でこの値を利用する。
    std::string result(count, '\0');
    // WideCharToMultiByteを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), result.data(), count, nullptr,
                        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                        nullptr);
    // 計算した result を呼び出し元へ返す。
    return result;
    // ここまでで処理・データのまとまりを閉じる。
}
// 直前のまとまりを閉じ、続く宣言や処理につなげる。
} // namespace
// TextOverlay::Draw関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void TextOverlay::Draw(ID3D11DeviceContext *, const std::wstring &top, const std::wstring &bottom,
                       // centerという名前の作業用データを用意する。後続の処理でこの値を利用する。
                       const std::wstring &center, float fear, bool camera, float time)
// ここから処理・データのまとまりを開始する。
{
    // drawという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto *draw = ImGui::GetBackgroundDrawList();
    // 大きさを用意する。右辺の値を初期値として設定する。
    auto size = ImGui::GetIO().DisplaySize;
    // 半透明の帯をGPUで描画。画素をCPUで一つずつ調べる処理をなくす。
    // 指定範囲を塗りつぶす描画命令を追加する。
    draw->AddRectFilled({0, 0}, {size.x, 100}, IM_COL32(10, 16, 18, 220));
    // 指定範囲を塗りつぶす描画命令を追加する。
    draw->AddRectFilled({0, size.y - 90}, size, IM_COL32(10, 16, 18, 220));
    // 指定位置へ文字を描画する命令を追加する。
    draw->AddText({20, 14}, IM_COL32(225, 245, 240, 255), Utf8(top).c_str());
    // 指定位置へ文字を描画する命令を追加する。
    draw->AddText({20, size.y - 80}, IM_COL32(225, 245, 240, 255), Utf8(bottom).c_str());
    // 条件 (!center.empty()) が成立すると、続く処理へ進む。
    if (!center.empty())
    // ここから処理・データのまとまりを開始する。
    {
        // 指定範囲を塗りつぶす描画命令を追加する。
        draw->AddRectFilled({0, size.y * .3f}, {size.x, size.y * .8f}, IM_COL32(10, 16, 18, 230));
        // 指定位置へ文字を描画する命令を追加する。
        draw->AddText({size.x * .24f, size.y * .36f}, IM_COL32(240, 250, 245, 255), Utf8(center).c_str());
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 条件 (fear >= 50) が成立すると、続く処理へ進む。
    if (fear >= 50)
        // AddRectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        draw->AddRect({3, 3}, {size.x - 3, size.y - 3}, IM_COL32(150, 20, 15, 140), 0, 0, 6);
    // 条件 (camera) が成立すると、続く処理へ進む。
    if (camera)
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (float y = 100; y < size.y - 90; y += 6)
            // 指定した2点を結ぶ線の描画命令を追加する。
            draw->AddLine({0, y}, {size.x, y}, IM_COL32(10, 30, 20, 35));
    // ここまでで処理・データのまとまりを閉じる。
}
