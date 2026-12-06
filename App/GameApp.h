// 【このファイルの役割】ウィンドウとゲーム全体の更新。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を <windows.h> から読み込む。
#include <windows.h>
// RunGame関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
int RunGame(HINSTANCE instance, PWSTR command, int showCommand);
