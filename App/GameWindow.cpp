// 【このファイルの役割】ウィンドウとゲーム全体の更新。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// このファイルで使用する宣言を "GameWindow.h" から読み込む。
#include "GameWindow.h"
// このファイルで使用する宣言を "../ThirdParty/imgui/imgui.h" から読み込む。
#include "../ThirdParty/imgui/imgui.h"
// ImGui_ImplWin32_WndProcHandlerを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);
// WindowProcedure関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
LRESULT CALLBACK WindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
// ここから処理・データのまとまりを開始する。
{
    // 条件 (ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(window, message, wParam, lParam)) が成立すると、続く処理へ進む。
    if (ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(window, message, wParam, lParam))
        // 計算した 1 を呼び出し元へ返す。
        return 1;
    // stateという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto *state = reinterpret_cast<WindowState *>(GetWindowLongPtrW(window, GWLP_USERDATA));
    // 条件 (message == WM_NCCREATE) が成立すると、続く処理へ進む。
    if (message == WM_NCCREATE)
    // ここから処理・データのまとまりを開始する。
    {
        // creationという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto *creation = reinterpret_cast<CREATESTRUCTW *>(lParam);
        // stateを、右辺の値へ更新する。
        state = static_cast<WindowState *>(creation->lpCreateParams);
        // SetWindowLongPtrWを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 値に応じてcaseに書かれた処理へ分岐する。
    switch (message)
    // ここから処理・データのまとまりを開始する。
    {
    // 受け取った値が WM_SIZE のときに実行する。
    case WM_SIZE:
        // 条件 (state) が成立すると、続く処理へ進む。
        if (state)
        // ここから処理・データのまとまりを開始する。
        {
            // state->widthを、右辺の値へ更新する。
            state->width = LOWORD(lParam);
            // state->heightを、右辺の値へ更新する。
            state->height = HIWORD(lParam);
            // state->minimizedを、右辺の値へ更新する。
            state->minimized = wParam == SIZE_MINIMIZED;
            // state->resizedを、右辺の値へ更新する。
            state->resized = true;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 計算した 0 を呼び出し元へ返す。
        return 0;
    // 受け取った値が WM_KEYDOWN のときに実行する。
    case WM_KEYDOWN:
        // Escはゲーム側でポーズとして処理する。
        // 計算した 0 を呼び出し元へ返す。
        return 0;
    // 受け取った値が WM_DESTROY のときに実行する。
    case WM_DESTROY:
        // PostQuitMessageを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        PostQuitMessage(0);
        // 計算した 0 を呼び出し元へ返す。
        return 0;
    // どのcaseにも一致しない値を処理する。
    default:
        // 計算した DefWindowProcW(window, message, wParam, lParam) を呼び出し元へ返す。
        return DefWindowProcW(window, message, wParam, lParam);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
}
