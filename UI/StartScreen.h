#pragma once
#include <windows.h>
class Renderer;
// タイトル中はゲーム時間を止め 既存のDirectX描画装置だけを共用する
namespace StartScreen
{
bool Show(HWND window, int showCommand, Renderer& renderer);
void ValidateAndCapture(HWND window, Renderer& renderer);
}
