// 【このファイルの役割】ステージの配置と衝突。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "Stage.h" から読み込む。
#include "Stage.h"
// 壁や家具に遮られているか。AI視線と音の減衰で共通利用する。
// ClearSight関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
bool ClearSight(const Stage &stage, DirectX::XMFLOAT3 from, DirectX::XMFLOAT3 to);
