// 【このファイルの役割】画面表示と開発用調整。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include <windows.h>
// 開始画面の表示と入力。ゲームを生成する前に呼ぶので敵や時間は進まない。
namespace StartScreen
{
bool Show(HWND window, int showCommand); // 開始ならtrue、終了ならfalse。
void ValidateAndCapture(HWND window); // --capture用。入力の検証と画面保存。
} // namespace StartScreen
