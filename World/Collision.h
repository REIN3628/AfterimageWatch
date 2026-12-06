// 【このファイルの役割】ステージの配置と衝突。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "Stage.h"
// 壁や家具に遮られているか。AI視線と音の減衰で共通利用する。
bool ClearSight(const Stage &stage, DirectX::XMFLOAT3 from, DirectX::XMFLOAT3 to);
