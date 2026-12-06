// 【このファイルの役割】敵の知覚・探索・経路。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../World/Stage.h" から読み込む。
#include "../World/Stage.h"
// 家具も含む歩行グラフ。移動経路を初期化時に検証し、BFSで最短の曲がり角列を探す。
// 関連する値や処理、状態の名前をひとつの型として定義する。
class Navigation
// ここから処理・データのまとまりを開始する。
{
    // Spacingという名前の作業用データを用意する。右辺の値を初期値として設定する。
    static constexpr float Spacing = .75f;
    // Columnsという名前の作業用データを用意する。右辺の値を初期値として設定する。
    static constexpr int Columns = Stage::Width * 2, Rows = Stage::Depth * 2;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::vector<unsigned char> links;
    // Nearest関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    int Nearest(DirectX::XMFLOAT3 point) const;

    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // Build関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Build(const Stage &stage, bool verifyCollision = false);
    // Routeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    std::vector<DirectX::XMFLOAT3> Route(DirectX::XMFLOAT3 start, DirectX::XMFLOAT3 goal) const;
    // Pointという名前の作業用データを用意する。後続の処理でこの値を利用する。
    static DirectX::XMFLOAT3 Point(int index);
    // ここまでで処理・データのまとまりを閉じる。
};
