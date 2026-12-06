// 【このファイルの役割】ウィンドウとゲーム全体の更新。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を <windows.h> から読み込む。
#include <windows.h>
// 関連する値や処理、状態の名前をひとつの型として定義する。
struct WindowState
// ここから処理・データのまとまりを開始する。
{
    // widthという名前の作業用データを用意する。右辺の値を初期値として設定する。
    UINT width = 1280, height = 720;
    // resizedという名前の作業用データを用意する。右辺の値を初期値として設定する。
    bool resized = false, minimized = false;
    // ここまでで処理・データのまとまりを閉じる。
};

// WindowProcedure関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);
