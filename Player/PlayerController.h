// 【このファイルの役割】プレイヤーの移動と入力。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../World/Stage.h"
// キー入力と壁衝突による移動。
class PlayerController
{
  public:
    static void Move(const Stage &, DirectX::XMFLOAT3 &, float, float);
    // 入力を引数にすると、実際にキーを押さずに速度・斜め移動・衝突を検証できる。
    static void MoveInput(const Stage &, DirectX::XMFLOAT3 &, float yaw, float seconds, float forward,
                          // 左右方向の入力を用意する。後続の処理でこの値を利用する。
                          float right, bool sprint);
};
