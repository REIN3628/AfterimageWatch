// 【このファイルの役割】ウィンドウとゲーム全体の更新。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include <windows.h>
int RunGame(HINSTANCE instance, PWSTR command, int showCommand);
