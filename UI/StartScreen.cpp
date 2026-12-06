// 【このファイルの役割】画面表示と開発用調整。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// このファイルで使用する宣言を "StartScreen.h" から読み込む。
#include "StartScreen.h"
// このファイルで使用する宣言を <algorithm> から読み込む。
#include <algorithm>
// このファイルで使用する宣言を <fstream> から読み込む。
#include <fstream>
// このファイルで使用する宣言を <stdexcept> から読み込む。
#include <stdexcept>
// このファイルで使用する宣言を <vector> から読み込む。
#include <vector>
// ビルド時に必要なライブラリをリンカーへ指定する。
#pragma comment(lib, "gdi32.lib")
// この範囲の名前をまとめ、他の機能と名前が衝突するのを防ぐ。
namespace
// ここから処理・データのまとまりを開始する。
{
// Widthという名前の作業用データを用意する。右辺の値を初期値として設定する。
constexpr int Width = 1280, Height = 720;
// この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
constexpr wchar_t Property[] = L"AfterimageWatch.StartScreen";
// この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
const RECT Buttons[2] = {{90, 553, 440, 615}, {462, 553, 650, 615}};
// 関連する値や処理、状態の名前をひとつの型として定義する。
struct State
// ここから処理・データのまとまりを開始する。
{
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    WNDPROC previous = nullptr;
    // selectedという名前の作業用データを用意する。右辺の値を初期値として設定する。
    int selected = 0, result = 0;
    // ここまでで処理・データのまとまりを閉じる。
};
// 文字と色はここで変更。ゲーム描画とは独立した開始画面専用の処理。
// Fill関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Fill(HDC dc, RECT rect, COLORREF color)
// ここから処理・データのまとまりを開始する。
{
    // CreateSolidBrushを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    HBRUSH brush = CreateSolidBrush(color);
    // FillRectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    FillRect(dc, &rect, brush);
    // DeleteObjectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    DeleteObject(brush);
    // ここまでで処理・データのまとまりを閉じる。
}
// Text関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Text(HDC dc, const wchar_t *text, RECT rect, int size, COLORREF color, bool bold = false)
// ここから処理・データのまとまりを開始する。
{
    // Windowsで使う文字の書体・大きさを指定する。
    HFONT font =
        CreateFontW(-size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                    // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                    OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH,
                    // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                    L"Yu Gothic UI");
    // oldという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto old = SelectObject(dc, font);
    // SetBkModeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SetBkMode(dc, TRANSPARENT);
    // SetTextColorを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SetTextColor(dc, color);
    // 日本語文字列を指定の矩形内に描く。
    DrawTextW(dc, text, -1, &rect, DT_LEFT | DT_TOP | DT_NOPREFIX);
    // SelectObjectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SelectObject(dc, old);
    // DeleteObjectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    DeleteObject(font);
    // ここまでで処理・データのまとまりを閉じる。
}
// Draw関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Draw(HDC dc, int selected)
// ここから処理・データのまとまりを開始する。
{
    // Fillを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Fill(dc, {0, 0, Width, Height}, RGB(9, 15, 20));
    // 右側の廊下の輪郭は図形で描く。外部画像やフォントファイルは不要。
    // CreatePenを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    HPEN pen = CreatePen(PS_SOLID, 2, RGB(26, 48, 54));
    // oldPenという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto oldPen = SelectObject(dc, pen);
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 6; ++i)
    // ここから処理・データのまとまりを開始する。
    {
        // X方向の座標または番号を用意する。右辺の値を初期値として設定する。
        int x = 820 + i * 32, y = 100 + i * 35;
        // MoveToExを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        MoveToEx(dc, x, y, nullptr);
        // LineToを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        LineTo(dc, 1210 - i * 20, y);
        // LineToを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        LineTo(dc, 1210 - i * 20, 650 - i * 38);
        // MoveToExを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        MoveToEx(dc, x, y, nullptr);
        // LineToを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        LineTo(dc, x, 650 - i * 38);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // SelectObjectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SelectObject(dc, oldPen);
    // DeleteObjectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    DeleteObject(pen);
    // Fillを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Fill(dc, {90, 67, 150, 71}, RGB(100, 205, 190));
    // Textを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Text(dc, L"AFTERIMAGE WATCH", {90, 85, 780, 122}, 22, RGB(100, 205, 190), true);
    // Textを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Text(dc, L"残像監視室", {85, 125, 830, 205}, 64, RGB(233, 240, 239), true);
    // Textを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Text(dc, L"監視を続けるか。異変を調べに行くか。", {90, 217, 880, 255}, 28, RGB(178, 196, 198));
    // Textを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Text(dc, L"目的", {90, 282, 210, 320}, 24, RGB(100, 205, 190), true);
    // Textを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Text(dc, L"異変を現場で解決し、恐怖値を抑えてAM 6:00まで生き延びる。", {90, 322, 1100, 357}, 25,
         // RGBを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
         RGB(233, 240, 239));
    // Textを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Text(dc, L"操作", {90, 380, 210, 416}, 24, RGB(100, 205, 190), true);
    // Textを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Text(dc, L"WASD：移動    Shift：ダッシュ    右ドラッグ：視点操作", {90, 420, 1140, 453}, 24,
         // RGBを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
         RGB(210, 221, 222));
    // Textを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Text(dc, L"E：調査・扉・端末    F：ライト    Ctrl：しゃがむ    Esc：ポーズ", {90, 458, 1190, 493}, 24,
         // RGBを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
         RGB(210, 221, 222));
    // Textを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Text(dc, L"監視中は左右キーで切替。異変の放置で恐怖が増加。左クリックで幽霊をひるませる。",
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {90, 505, 1220, 535}, 20, RGB(165, 184, 187));
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 2; ++i)
    // ここから処理・データのまとまりを開始する。
    {
        // Fillを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        Fill(dc, Buttons[i], i == selected ? RGB(100, 205, 190) : RGB(29, 44, 50));
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        RECT text = Buttons[i];
        // text.leftを、右辺の値だけ増やす。
        text.left += 24;
        // text.topを、右辺の値だけ増やす。
        text.top += 13;
        // Textを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        Text(dc, i == 0 ? L"ゲーム開始  /  ENTER" : L"終了", text, 26,
             // 繰り返しの番号を、右辺の値へ更新する。
             i == selected ? RGB(9, 23, 25) : RGB(210, 221, 222), true);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Textを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Text(dc, L"左右キー・Tabで選択 ／ Enterで決定 ／ マウスでも選択できます", {90, 633, 1180, 660}, 19,
         // RGBを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
         RGB(165, 184, 187));
    // Text(dc,L"音が接近の手掛かりになります。ヘッドホン推奨。",{90,674,1150,701},19,RGB(100,205,190));
    // ここまでで処理・データのまとまりを閉じる。
}
// 関連する値や処理、状態の名前をひとつの型として定義する。
struct Layout
// ここから処理・データのまとまりを開始する。
{
    // scaleという名前の作業用データを用意する。後続の処理でこの値を利用する。
    float scale;
    // X方向の座標または番号を用意する。後続の処理でこの値を利用する。
    int x, y;
    // ここまでで処理・データのまとまりを閉じる。
};
// GetLayoutを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
Layout GetLayout(HWND window)
// ここから処理・データのまとまりを開始する。
{
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    RECT r{};
    // ウィンドウの描画可能な内側の大きさを取得する。
    GetClientRect(window, &r);
    // 2つの値の大きい方を選ぶ。
    float scale = std::max(.001f, std::min(r.right / float(Width), r.bottom / float(Height)));
    // 計算した {scale, int((r.right - Width * scale) / 2), int((r.bottom - Height * scale) / 2)} を呼び出し元へ返す。
    return {scale, int((r.right - Width * scale) / 2), int((r.bottom - Height * scale) / 2)};
    // ここまでで処理・データのまとまりを閉じる。
}
// Hit関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
int Hit(HWND window, LPARAM value)
// ここから処理・データのまとまりを開始する。
{
    // lという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto l = GetLayout(window);
    // LONGを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    POINT p{LONG((short(LOWORD(value)) - l.x) / l.scale), LONG((short(HIWORD(value)) - l.y) / l.scale)};
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 2; ++i)
        // 条件 (PtInRect(&Buttons[i], p)) が成立すると、続く処理へ進む。
        if (PtInRect(&Buttons[i], p))
            // 計算した i を呼び出し元へ返す。
            return i;
    // 計算した -1 を呼び出し元へ返す。
    return -1;
    // ここまでで処理・データのまとまりを閉じる。
}
// Paint関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Paint(HWND window, State &state)
// ここから処理・データのまとまりを開始する。
{
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    PAINTSTRUCT ps{};
    // BeginPaintを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    HDC dc = BeginPaint(window, &ps);
    // CreateCompatibleDCを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    HDC buffer = CreateCompatibleDC(dc);
    // CreateCompatibleBitmapを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    HBITMAP bitmap = CreateCompatibleBitmap(dc, Width, Height);
    // oldという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto old = SelectObject(buffer, bitmap);
    // 現在の状態を画面に描く。
    Draw(buffer, state.selected);
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    RECT client{};
    // ウィンドウの描画可能な内側の大きさを取得する。
    GetClientRect(window, &client);
    // Fillを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Fill(dc, client, RGB(9, 15, 20));
    // lという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto l = GetLayout(window);
    // SetStretchBltModeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SetStretchBltMode(dc, HALFTONE);
    // SetBrushOrgExを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SetBrushOrgEx(dc, 0, 0, nullptr);
    // StretchBltを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    StretchBlt(dc, l.x, l.y, int(Width * l.scale), int(Height * l.scale), buffer, 0, 0, Width, Height,
               // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
               SRCCOPY);
    // SelectObjectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SelectObject(buffer, old);
    // DeleteObjectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    DeleteObject(bitmap);
    // DeleteDCを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    DeleteDC(buffer);
    // EndPaintを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    EndPaint(window, &ps);
    // ここまでで処理・データのまとまりを閉じる。
}
// Procedure関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
LRESULT CALLBACK Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
// ここから処理・データのまとまりを開始する。
{
    // sという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto *s = static_cast<State *>(GetPropW(window, Property));
    // 条件 (!s) が成立すると、続く処理へ進む。
    if (!s)
        // 計算した DefWindowProcW(window, message, wParam, lParam) を呼び出し元へ返す。
        return DefWindowProcW(window, message, wParam, lParam);
    // 値に応じてcaseに書かれた処理へ分岐する。
    switch (message)
    // ここから処理・データのまとまりを開始する。
    {
    // 受け取った値が WM_PAINT のときに実行する。
    case WM_PAINT:
        // Paintを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        Paint(window, *s);
        // 計算した 0 を呼び出し元へ返す。
        return 0;
    // 受け取った値が WM_ERASEBKGND のときに実行する。
    case WM_ERASEBKGND:
        // 計算した 1 を呼び出し元へ返す。
        return 1;
    // 受け取った値が WM_SIZE のときに実行する。
    case WM_SIZE:
        // InvalidateRectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        InvalidateRect(window, nullptr, FALSE);
        // 現在の繰り返し、またはswitchの分岐から抜ける。
        break; // 元のWM_SIZEにも渡し、サイズを更新。
    // 受け取った値が WM_KEYDOWN のときに実行する。
    case WM_KEYDOWN:
        // 条件 (lParam & (1LL << 30)) が成立すると、続く処理へ進む。
        if (lParam & (1LL << 30))
            // 計算した 0; // 長押しによる連続入力を抑える。 を呼び出し元へ返す。
            return 0; // 長押しによる連続入力を抑える。
        // 条件 (wParam == VK_ESCAPE) が成立すると、続く処理へ進む。
        if (wParam == VK_ESCAPE)
            // s->resultを、右辺の値へ更新する。
            s->result = 2;
        // 前の条件が不成立の場合に、次の条件を確認する。
        else if (wParam == VK_RETURN)
            // s->resultを、右辺の値へ更新する。
            s->result = s->selected + 1;
        // 前の条件が不成立の場合に、次の条件を確認する。
        else if (wParam == VK_TAB || wParam == VK_LEFT || wParam == VK_RIGHT || wParam == VK_UP ||
                 // wParamを、右辺の値へ更新する。
                 wParam == VK_DOWN)
        // ここから処理・データのまとまりを開始する。
        {
            // s->selectedを、右辺の値へ更新する。
            s->selected = 1 - s->selected;
            // InvalidateRectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            InvalidateRect(window, nullptr, FALSE);
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 計算した 0 を呼び出し元へ返す。
        return 0;
    // 受け取った値が WM_MOUSEMOVE のときに実行する。
    case WM_MOUSEMOVE:
        // 条件 (int hit = Hit(window, lParam); hit >= 0 && hit != s->selected) が成立すると、続く処理へ進む。
        if (int hit = Hit(window, lParam); hit >= 0 && hit != s->selected)
        // ここから処理・データのまとまりを開始する。
        {
            // s->selectedを、右辺の値へ更新する。
            s->selected = hit;
            // InvalidateRectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            InvalidateRect(window, nullptr, FALSE);
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 計算した 0 を呼び出し元へ返す。
        return 0;
    // 受け取った値が WM_LBUTTONUP のときに実行する。
    case WM_LBUTTONUP:
        // 条件 (int hit = Hit(window, lParam); hit >= 0) が成立すると、続く処理へ進む。
        if (int hit = Hit(window, lParam); hit >= 0)
        // ここから処理・データのまとまりを開始する。
        {
            // s->selectedを、右辺の値へ更新する。
            s->selected = hit;
            // s->resultを、右辺の値へ更新する。
            s->result = hit + 1;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 計算した 0 を呼び出し元へ返す。
        return 0;
    // 受け取った値が WM_CLOSE のときに実行する。
    case WM_CLOSE:
        // s->resultを、右辺の値へ更新する。
        s->result = 2;
        // 計算した 0 を呼び出し元へ返す。
        return 0;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 計算した CallWindowProcW(s->previous, window, message, wParam, lParam) を呼び出し元へ返す。
    return CallWindowProcW(s->previous, window, message, wParam, lParam);
    // ここまでで処理・データのまとまりを閉じる。
}
// 開始画面を閉じる時に元のウィンドウ処理へ必ず戻す。ゲームの入力に残さない。
// 関連する値や処理、状態の名前をひとつの型として定義する。
struct Binding
// ここから処理・データのまとまりを開始する。
{
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    HWND window;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    State state;
    // Bindingを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Binding(HWND w) : window(w)
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (!SetPropW(w, Property, &state)) が成立すると、続く処理へ進む。
        if (!SetPropW(w, Property, &state))
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Title state failed");
        // state.previousを、右辺の値へ更新する。
        state.previous = reinterpret_cast<WNDPROC>(
            // SetWindowLongPtrWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            SetWindowLongPtrW(w, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(Procedure)));
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Bindingを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    ~Binding()
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (IsWindow(window)) が成立すると、続く処理へ進む。
        if (IsWindow(window))
        // ここから処理・データのまとまりを開始する。
        {
            // SetWindowLongPtrWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            SetWindowLongPtrW(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(state.previous));
            // RemovePropWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            RemovePropW(window, Property);
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
};
// 直前のまとまりを閉じ、続く宣言や処理につなげる。
} // namespace
// StartScreen::Show関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
bool StartScreen::Show(HWND window, int showCommand)
// ここから処理・データのまとまりを開始する。
{
    // bindingを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Binding binding(window);
    // ウィンドウのタイトル文字列を更新する。
    SetWindowTextW(window, L"残像監視室 / ゲーム開始");
    // ShowWindowを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    ShowWindow(window, showCommand);
    // InvalidateRectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    InvalidateRect(window, nullptr, FALSE);
    // UpdateWindowを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    UpdateWindow(window);
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    MSG message{};
    // ここでは敵・修復・ゲーム時間を更新しない。入力待ち中のCPU消費も抑える。
    // 条件が成立している間、続く処理を繰り返す。
    while (binding.state.result == 0)
    // ここから処理・データのまとまりを開始する。
    {
        // GetMessageWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        const BOOL result = GetMessageW(&message, nullptr, 0, 0);
        // 条件 (result <= 0) が成立すると、続く処理へ進む。
        if (result <= 0)
            // 計算した false を呼び出し元へ返す。
            return false;
        // キー入力から文字入力用のメッセージを生成する。
        TranslateMessage(&message);
        // DispatchMessageWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        DispatchMessageW(&message);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 計算した binding.state.result == 1 を呼び出し元へ返す。
    return binding.state.result == 1;
    // ここまでで処理・データのまとまりを閉じる。
}
// StartScreen::ValidateAndCapture関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void StartScreen::ValidateAndCapture(HWND window)
// ここから処理・データのまとまりを開始する。
{
    // bindingを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Binding binding(window);
    // requireという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto require = [](bool ok) {
        // 条件 (!ok) が成立すると、続く処理へ進む。
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Title input check failed");
        // ここまでで処理・データのまとまりを閉じる。
    };
    // SendMessageWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SendMessageW(window, WM_KEYDOWN, VK_RETURN, 0);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(binding.state.result == 1);
    // binding.state.resultを、右辺の値へ更新する。
    binding.state.result = 0;
    // SendMessageWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SendMessageW(window, WM_KEYDOWN, VK_TAB, 0);
    // SendMessageWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SendMessageW(window, WM_KEYDOWN, VK_RETURN, 0);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(binding.state.result == 2);
    // binding.state.resultを、右辺の値へ更新する。
    binding.state.result = 0;
    // SendMessageWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SendMessageW(window, WM_KEYDOWN, VK_ESCAPE, 0);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(binding.state.result == 2);
    // 拡大縮小後の実際の座標を使って、ボタンと枠外のクリックを検証。
    // lという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto l = GetLayout(window);
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 2; ++i)
    // ここから処理・データのまとまりを開始する。
    {
        // binding.state.resultを、右辺の値へ更新する。
        binding.state.result = 0;
        // X方向の座標または番号を用意する。右辺の値を初期値として設定する。
        auto x = l.x + int((Buttons[i].left + 20) * l.scale), y = l.y + int((Buttons[i].top + 20) * l.scale);
        // SendMessageWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        SendMessageW(window, WM_LBUTTONUP, 0, MAKELPARAM(x, y));
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(binding.state.result == i + 1);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // binding.state.resultを、右辺の値へ更新する。
    binding.state.result = 0;
    // SendMessageWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SendMessageW(window, WM_LBUTTONUP, 0, MAKELPARAM(0, 0));
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(binding.state.result == 0);
    // SendMessageWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SendMessageW(window, WM_CLOSE, 0, 0);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(binding.state.result == 2);
    // 表示と同じDrawをDIBへ描き、画像として確認できるよう保存する。
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    BITMAPINFO info{};
    // info.bmiHeader.biSizeを、右辺の値へ更新する。
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    // info.bmiHeader.biWidthを、右辺の値へ更新する。
    info.bmiHeader.biWidth = Width;
    // info.bmiHeader.biHeightを、右辺の値へ更新する。
    info.bmiHeader.biHeight = -Height;
    // info.bmiHeader.biPlanesを、右辺の値へ更新する。
    info.bmiHeader.biPlanes = 1;
    // info.bmiHeader.biBitCountを、右辺の値へ更新する。
    info.bmiHeader.biBitCount = 32;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    void *bits = nullptr;
    // CreateCompatibleDCを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    HDC dc = CreateCompatibleDC(nullptr);
    // CreateDIBSectionを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    // 条件 (!bitmap) が成立すると、続く処理へ進む。
    if (!bitmap)
    // ここから処理・データのまとまりを開始する。
    {
        // DeleteDCを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        DeleteDC(dc);
        // 処理の失敗を例外として通知し、通常の処理を中断する。
        throw std::runtime_error("Title capture failed");
        // ここまでで処理・データのまとまりを閉じる。
    }
    // oldという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto old = SelectObject(dc, bitmap);
    // 現在の状態を画面に描く。
    Draw(dc, 0);
    // GdiFlushを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    GdiFlush();
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    BITMAPFILEHEADER header{};
    // header.bfTypeを、右辺の値へ更新する。
    header.bfType = 0x4d42;
    // header.bfOffBitsを、右辺の値へ更新する。
    header.bfOffBits = sizeof(header) + sizeof(BITMAPINFOHEADER);
    // header.bfSizeを、右辺の値へ更新する。
    header.bfSize = header.bfOffBits + Width * Height * 4;
    // outを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    std::ofstream out("title-preview.bmp", std::ios::binary);
    // writeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    out.write(reinterpret_cast<char *>(&header), sizeof(header));
    // writeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    out.write(reinterpret_cast<char *>(&info.bmiHeader), sizeof(BITMAPINFOHEADER));
    // writeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    out.write(static_cast<char *>(bits), Width * Height * 4);
    // SelectObjectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    SelectObject(dc, old);
    // DeleteObjectを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    DeleteObject(bitmap);
    // DeleteDCを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    DeleteDC(dc);
    // ここまでで処理・データのまとまりを閉じる。
}
