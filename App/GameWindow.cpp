// 【このファイルの役割】ウィンドウとゲーム全体の更新。
#include "GameWindow.h"
#include "../ThirdParty/imgui/imgui.h"
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK WindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(window, message, wParam, lParam))
        return 1;
    auto *state = reinterpret_cast<WindowState *>(GetWindowLongPtrW(window, GWLP_USERDATA));
    if (message == WM_NCCREATE)
    {
        auto *creation = reinterpret_cast<CREATESTRUCTW *>(lParam);
        state = static_cast<WindowState *>(creation->lpCreateParams);
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
    }
    // 値に応じてcaseに書かれた処理へ分岐する。
    switch (message)
    {
    // 受け取った値が WM_SIZE のときに実行する。
    case WM_SIZE:
        if (state)
        {
            state->width = LOWORD(lParam);
            state->height = HIWORD(lParam);
            state->minimized = wParam == SIZE_MINIMIZED;
            state->resized = true;
        }
        return 0;
    // 受け取った値が WM_KEYDOWN のときに実行する。
    case WM_KEYDOWN:
        // Escはゲーム側でポーズとして処理する。
        return 0;
    // 受け取った値が WM_DESTROY のときに実行する。
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    // どのcaseにも一致しない値を処理する。
    default:
        return DefWindowProcW(window, message, wParam, lParam);
    }
}
