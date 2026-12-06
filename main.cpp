// 【このファイルの役割】ゲームの起動。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 起動入口。ゲームの組み立てとループはApp/GameApp.cpp。
// このファイルで使用する宣言を "App/GameApp.h" から読み込む。
#include "App/GameApp.h"
// WINAPI関数の入力と戻り値の型を定義する。&付き引数は元のデータを参照する。
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR command, int showCommand)
// ここから処理・データのまとまりを開始する。
{
    // 計算した RunGame(instance, command, showCommand) を呼び出し元へ返す。
    return RunGame(instance, command, showCommand);
    // ここまでで処理・データのまとまりを閉じる。
}
