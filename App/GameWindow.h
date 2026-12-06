// 【このファイルの役割】ウィンドウとゲーム全体の更新。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include <windows.h>
struct WindowState
{
    UINT width = 1280, height = 720;
    bool resized = false, minimized = false;
};

LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);
