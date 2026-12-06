// 【このファイルの役割】敵の知覚・探索・経路。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../World/Stage.h"
// 家具も含む歩行グラフ。移動経路を初期化時に検証し、BFSで最短の曲がり角列を探す。
class Navigation
{
    static constexpr float Spacing = .75f;
    static constexpr int Columns = Stage::Width * 2, Rows = Stage::Depth * 2;
    std::vector<unsigned char> links;
    int Nearest(DirectX::XMFLOAT3 point) const;

  public:
    void Build(const Stage &stage, bool verifyCollision = false);
    std::vector<DirectX::XMFLOAT3> Route(DirectX::XMFLOAT3 start, DirectX::XMFLOAT3 goal) const;
    static DirectX::XMFLOAT3 Point(int index);
};
