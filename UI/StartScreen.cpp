// 【このファイルの役割】画面表示と開発用調整。
#include "StartScreen.h"
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <vector>
// ビルド時に必要なライブラリをリンカーへ指定する。
#pragma comment(lib, "gdi32.lib")
namespace
{
constexpr int Width = 1280, Height = 720;
constexpr wchar_t Property[] = L"AfterimageWatch.StartScreen";
const RECT Buttons[2] = {{90, 553, 440, 615}, {462, 553, 650, 615}};
struct State
{
    WNDPROC previous = nullptr;
    int selected = 0, result = 0;
};
// 文字と色はここで変更。ゲーム描画とは独立した開始画面専用の処理。
void Fill(HDC dc, RECT rect, COLORREF color)
{
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(dc, &rect, brush);
    DeleteObject(brush);
}
void Text(HDC dc, const wchar_t *text, RECT rect, int size, COLORREF color, bool bold = false)
{
    // Windowsで使う文字の書体・大きさを指定する。
    HFONT font =
        CreateFontW(-size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                    OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH,
                    L"Yu Gothic UI");
    auto old = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    // 日本語文字列を指定の矩形内に描く。
    DrawTextW(dc, text, -1, &rect, DT_LEFT | DT_TOP | DT_NOPREFIX);
    SelectObject(dc, old);
    DeleteObject(font);
}
void Draw(HDC dc, int selected)
{
    Fill(dc, {0, 0, Width, Height}, RGB(9, 15, 20));
    // 右側の廊下の輪郭は図形で描く。外部画像やフォントファイルは不要。
    HPEN pen = CreatePen(PS_SOLID, 2, RGB(26, 48, 54));
    auto oldPen = SelectObject(dc, pen);
    for (int i = 0; i < 6; ++i)
    {
        int x = 820 + i * 32, y = 100 + i * 35;
        MoveToEx(dc, x, y, nullptr);
        LineTo(dc, 1210 - i * 20, y);
        LineTo(dc, 1210 - i * 20, 650 - i * 38);
        MoveToEx(dc, x, y, nullptr);
        LineTo(dc, x, 650 - i * 38);
    }
    // 右側の監視映像風パネルだけに走査線を入れ 文字の可読性を保つ
    for (int y = 102; y < 648; y += 7) { MoveToEx(dc, 822, y, nullptr); LineTo(dc, 1208, y); }
    SelectObject(dc, oldPen);
    DeleteObject(pen);
    Fill(dc, {90, 67, 150, 71}, RGB(100, 205, 190));
    Text(dc, L"AFTERIMAGE WATCH", {90, 85, 780, 122}, 22, RGB(100, 205, 190), true);
    Text(dc, L"残像監視室", {85, 125, 830, 205}, 64, RGB(233, 240, 239), true);
    Text(dc, L"監視を続けるか。異変を調べに行くか。", {90, 217, 880, 255}, 28, RGB(178, 196, 198));
    Text(dc, L"目的", {90, 282, 210, 320}, 24, RGB(100, 205, 190), true);
    Text(dc, L"3か所を点検し異変に対処 端末で報告してAM 6:00まで生き延びる", {90, 322, 1100, 357}, 25,
         RGB(233, 240, 239));
    Text(dc, L"操作", {90, 380, 210, 416}, 24, RGB(100, 205, 190), true);
    Text(dc, L"WASD：移動    Shift：ダッシュ    右ドラッグ：視点操作", {90, 420, 1140, 453}, 24,
         RGB(210, 221, 222));
    Text(dc, L"E：点検・扉・端末   G：端末で報告   Tab：巡回記録   Esc：ポーズ", {90, 458, 1190, 493}, 24,
         RGB(210, 221, 222));
    Text(dc, L"時計は監視室で確認  F：ライト  左クリック：幽霊をひるませる",
         {90, 505, 1220, 535}, 20, RGB(165, 184, 187));
    for (int i = 0; i < 2; ++i)
    {
        Fill(dc, Buttons[i], i == selected ? RGB(100, 205, 190) : RGB(29, 44, 50));
        RECT text = Buttons[i];
        // text.leftを、右辺の値だけ増やす。
        text.left += 24;
        // text.topを、右辺の値だけ増やす。
        text.top += 13;
        Text(dc, i == 0 ? L"ゲーム開始  /  ENTER" : L"終了", text, 26,
             i == selected ? RGB(9, 23, 25) : RGB(210, 221, 222), true);
    }
    Text(dc, L"左右キー・Tabで選択 ／ Enterで決定 ／ マウスでも選択できます", {90, 633, 1180, 660}, 19,
         RGB(165, 184, 187));
    // Text(dc,L"音が接近の手掛かりになります。ヘッドホン推奨。",{90,674,1150,701},19,RGB(100,205,190));
}
struct Layout
{
    float scale;
    // X方向の座標または番号を用意する。後続の処理でこの値を利用する。
    int x, y;
};
Layout GetLayout(HWND window)
{
    RECT r{};
    // ウィンドウの描画可能な内側の大きさを取得する。
    GetClientRect(window, &r);
    float scale = std::max(.001f, std::min(r.right / float(Width), r.bottom / float(Height)));
    return {scale, int((r.right - Width * scale) / 2), int((r.bottom - Height * scale) / 2)};
}
int Hit(HWND window, LPARAM value)
{
    auto l = GetLayout(window);
    POINT p{LONG((short(LOWORD(value)) - l.x) / l.scale), LONG((short(HIWORD(value)) - l.y) / l.scale)};
    for (int i = 0; i < 2; ++i)
        if (PtInRect(&Buttons[i], p))
            return i;
    return -1;
}
void Paint(HWND window, State &state)
{
    PAINTSTRUCT ps{};
    HDC dc = BeginPaint(window, &ps);
    HDC buffer = CreateCompatibleDC(dc);
    HBITMAP bitmap = CreateCompatibleBitmap(dc, Width, Height);
    auto old = SelectObject(buffer, bitmap);
    // 現在の状態を画面に描く。
    Draw(buffer, state.selected);
    RECT client{};
    // ウィンドウの描画可能な内側の大きさを取得する。
    GetClientRect(window, &client);
    Fill(dc, client, RGB(9, 15, 20));
    auto l = GetLayout(window);
    SetStretchBltMode(dc, HALFTONE);
    SetBrushOrgEx(dc, 0, 0, nullptr);
    StretchBlt(dc, l.x, l.y, int(Width * l.scale), int(Height * l.scale), buffer, 0, 0, Width, Height,
               SRCCOPY);
    SelectObject(buffer, old);
    DeleteObject(bitmap);
    DeleteDC(buffer);
    EndPaint(window, &ps);
}
LRESULT CALLBACK Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    auto *s = static_cast<State *>(GetPropW(window, Property));
    if (!s)
        return DefWindowProcW(window, message, wParam, lParam);
    // 値に応じてcaseに書かれた処理へ分岐する。
    switch (message)
    {
    // 受け取った値が WM_PAINT のときに実行する。
    case WM_PAINT:
        Paint(window, *s);
        return 0;
    // 受け取った値が WM_ERASEBKGND のときに実行する。
    case WM_ERASEBKGND:
        return 1;
    // 受け取った値が WM_SIZE のときに実行する。
    case WM_SIZE:
        InvalidateRect(window, nullptr, FALSE);
        break; // 元のWM_SIZEにも渡し、サイズを更新。
    // 受け取った値が WM_KEYDOWN のときに実行する。
    case WM_KEYDOWN:
        if (lParam & (1LL << 30))
            return 0; // 長押しによる連続入力を抑える。
        if (wParam == VK_ESCAPE)
            s->result = 2;
        // 前の条件が不成立の場合に、次の条件を確認する。
        else if (wParam == VK_RETURN)
            s->result = s->selected + 1;
        // 前の条件が不成立の場合に、次の条件を確認する。
        else if (wParam == VK_TAB || wParam == VK_LEFT || wParam == VK_RIGHT || wParam == VK_UP ||
                 wParam == VK_DOWN)
        {
            s->selected = 1 - s->selected;
            InvalidateRect(window, nullptr, FALSE);
        }
        return 0;
    // 受け取った値が WM_MOUSEMOVE のときに実行する。
    case WM_MOUSEMOVE:
        if (int hit = Hit(window, lParam); hit >= 0 && hit != s->selected)
        {
            s->selected = hit;
            InvalidateRect(window, nullptr, FALSE);
        }
        return 0;
    // 受け取った値が WM_LBUTTONUP のときに実行する。
    case WM_LBUTTONUP:
        if (int hit = Hit(window, lParam); hit >= 0)
        {
            s->selected = hit;
            s->result = hit + 1;
        }
        return 0;
    // 受け取った値が WM_CLOSE のときに実行する。
    case WM_CLOSE:
        s->result = 2;
        return 0;
    }
    return CallWindowProcW(s->previous, window, message, wParam, lParam);
}
// 開始画面を閉じる時に元のウィンドウ処理へ必ず戻す。ゲームの入力に残さない。
struct Binding
{
    HWND window;
    State state;
    Binding(HWND w) : window(w)
    {
        if (!SetPropW(w, Property, &state))
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Title state failed");
        state.previous = reinterpret_cast<WNDPROC>(
            SetWindowLongPtrW(w, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(Procedure)));
    }
    ~Binding()
    {
        if (IsWindow(window))
        {
            SetWindowLongPtrW(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(state.previous));
            RemovePropW(window, Property);
        }
    }
};
} // namespace
bool StartScreen::Show(HWND window, int showCommand)
{
    Binding binding(window);
    // ウィンドウのタイトル文字列を更新する。
    SetWindowTextW(window, L"残像監視室 / ゲーム開始");
    ShowWindow(window, showCommand);
    InvalidateRect(window, nullptr, FALSE);
    UpdateWindow(window);
    MSG message{};
    // ここでは敵・修復・ゲーム時間を更新しない。入力待ち中のCPU消費も抑える。
    while (binding.state.result == 0)
    {
        const BOOL result = GetMessageW(&message, nullptr, 0, 0);
        if (result <= 0)
            return false;
        // キー入力から文字入力用のメッセージを生成する。
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return binding.state.result == 1;
}
void StartScreen::ValidateAndCapture(HWND window)
{
    Binding binding(window);
    auto require = [](bool ok) {
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Title input check failed");
    };
    SendMessageW(window, WM_KEYDOWN, VK_RETURN, 0);
    require(binding.state.result == 1);
    binding.state.result = 0;
    SendMessageW(window, WM_KEYDOWN, VK_TAB, 0);
    SendMessageW(window, WM_KEYDOWN, VK_RETURN, 0);
    require(binding.state.result == 2);
    binding.state.result = 0;
    SendMessageW(window, WM_KEYDOWN, VK_ESCAPE, 0);
    require(binding.state.result == 2);
    // 拡大縮小後の実際の座標を使って、ボタンと枠外のクリックを検証。
    auto l = GetLayout(window);
    for (int i = 0; i < 2; ++i)
    {
        binding.state.result = 0;
        auto x = l.x + int((Buttons[i].left + 20) * l.scale), y = l.y + int((Buttons[i].top + 20) * l.scale);
        SendMessageW(window, WM_LBUTTONUP, 0, MAKELPARAM(x, y));
        require(binding.state.result == i + 1);
    }
    binding.state.result = 0;
    SendMessageW(window, WM_LBUTTONUP, 0, MAKELPARAM(0, 0));
    require(binding.state.result == 0);
    SendMessageW(window, WM_CLOSE, 0, 0);
    require(binding.state.result == 2);
    // 表示と同じDrawをDIBへ描き、画像として確認できるよう保存する。
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = Width;
    info.bmiHeader.biHeight = -Height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void *bits = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap)
    {
        DeleteDC(dc);
        // 処理の失敗を例外として通知し、通常の処理を中断する。
        throw std::runtime_error("Title capture failed");
    }
    auto old = SelectObject(dc, bitmap);
    // 現在の状態を画面に描く。
    Draw(dc, 0);
    GdiFlush();
    BITMAPFILEHEADER header{};
    header.bfType = 0x4d42;
    header.bfOffBits = sizeof(header) + sizeof(BITMAPINFOHEADER);
    header.bfSize = header.bfOffBits + Width * Height * 4;
    std::ofstream out("title-preview.bmp", std::ios::binary);
    out.write(reinterpret_cast<char *>(&header), sizeof(header));
    out.write(reinterpret_cast<char *>(&info.bmiHeader), sizeof(BITMAPINFOHEADER));
    out.write(static_cast<char *>(bits), Width * Height * 4);
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
}
