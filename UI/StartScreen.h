// 【このファイルの役割】画面表示と開発用調整。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を <windows.h> から読み込む。
#include <windows.h>
// 開始画面の表示と入力。ゲームを生成する前に呼ぶので敵や時間は進まない。
// この範囲の名前をまとめ、他の機能と名前が衝突するのを防ぐ。
namespace StartScreen
// ここから処理・データのまとまりを開始する。
{
// Show関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
bool Show(HWND window, int showCommand); // 開始ならtrue、終了ならfalse。
// ValidateAndCapture関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void ValidateAndCapture(HWND window); // --capture用。入力の検証と画面保存。
// 直前のまとまりを閉じ、続く宣言や処理につなげる。
} // namespace StartScreen
