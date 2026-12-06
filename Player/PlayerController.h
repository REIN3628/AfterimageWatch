// 【このファイルの役割】プレイヤーの移動と入力。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../World/Stage.h" から読み込む。
#include "../World/Stage.h"
// キー入力と壁衝突による移動。
// 関連する値や処理、状態の名前をひとつの型として定義する。
class PlayerController
// ここから処理・データのまとまりを開始する。
{
    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // Move関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    static void Move(const Stage &, DirectX::XMFLOAT3 &, float, float);
    // 入力を引数にすると、実際にキーを押さずに速度・斜め移動・衝突を検証できる。
    // MoveInput関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    static void MoveInput(const Stage &, DirectX::XMFLOAT3 &, float yaw, float seconds, float forward,
                          // 左右方向の入力を用意する。後続の処理でこの値を利用する。
                          float right, bool sprint);
    // ここまでで処理・データのまとまりを閉じる。
};
