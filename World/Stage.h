// 【このファイルの役割】ステージの配置と衝突。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// ステージの「設計図」。DirectXを知らなくても、このファイルで部屋と家具を変更できる。
// 単位はm。X=左右、Y=上下、Z=奥行き。箱のpositionは中心、sizeは幅・高さ・奥行き。
#include <DirectXMath.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

struct StageBox
{
    // 位置を用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 position, size, color;
    float emission = 0; // 0は通常の面。1は光源風に明るく描画する面。
    bool solid = true; // falseなら装飾であり、移動を妨げない。
};

class Stage
{
  public:
    static constexpr int Width = 42, Depth = 41;
    static constexpr float Tile = 1.5f;
    std::array<std::array<bool, Width>, Depth> walkable{};
    std::vector<StageBox> boxes;

    Stage();

    DirectX::XMFLOAT3 Spawn() const
    {
        return {15, 1.65f, 5.25f};
    }

    // プレイヤーを半径30cmの円として箱と衝突判定。平らな1階建て専用。
    bool CanStand(float x, float z) const;

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    void Room(int x0, int z0, int x1, int z1);
    bool IsFloor(int x, int z) const;
    void Add(DirectX::XMFLOAT3 p, DirectX::XMFLOAT3 size, DirectX::XMFLOAT3 color, bool solid = true,
             float emission = 0);
    void BuildStructure();
    void BuildFurniture();

    void BuildAnnexFurniture();
};
