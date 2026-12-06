// 【このファイルの役割】ステージの配置と衝突。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "Collision.h"
#include "Stage.h"
#include <string>
// 扉の位置は既存の出入口に合わせる。閉鎖時は衝突と視線判定の両方で遮る。
struct BuildingDoor
{
    size_t box;
    DirectX::XMFLOAT3 closed;
    bool open = false;
};
struct SecurityCamera
{
    // プレイヤーの視点位置を用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 eye;
    // 左右の向き（ラジアン）を用意する。後続の処理でこの値を利用する。
    float yaw, pitch;
    const wchar_t *name;
};
class BuildingSystems
{
  public:
    std::vector<BuildingDoor> doors;
    inline static const std::array<SecurityCamera, 6> cameras{
        {{{16, 2.8f, 10.8f}, 0, -.18f, L"中央廊下"},
         {{3, 2.8f, 14.5f}, .65f, -.3f, L"事務室"},
         {{20.5f, 2.8f, 14.5f}, .5f, -.3f, L"倉庫"},
         {{3, 2.8f, 28}, .4f, -.3f, L"電気室"},
         {{24, 2.8f, 46}, .7f, -.3f, L"会議室"},
         {{47, 2.8f, 14}, 0, -.2f, L"東廊下"}}};
    inline static const std::array<DirectX::XMFLOAT3, 2> hiding{{{23, 1, 20}, {35, 1, 51}}};
    static float Distance(DirectX::XMFLOAT3 a, DirectX::XMFLOAT3 b)
    {
        float x = a.x - b.x, z = a.z - b.z;
        // 平方根を求め、二乗から長さを計算する。
        return std::sqrt(x * x + z * z);
    }
    void Build(Stage &stage)
    {
        // 配列の要素をすべて取り除く。
        doors.clear();
        const DirectX::XMFLOAT3 locations[] = {
            {12.75f, 1.5f, 18},
            {18.75f, 1.5f, 18},
            {12.75f, 1.5f, 31.5f},
            {50.25f, 1.5f, 19.5f},
            {50.25f, 1.5f, 33},
            {50.25f, 1.5f, 46.5f},
            {12.75f, 1.5f, 49.5f}};
        for (auto pos : locations)
        {
            // 要素を配列の末尾へ追加する。
            doors.push_back({stage.boxes.size(), pos, false});
            // 要素を配列の末尾へ追加する。
            stage.boxes.push_back({pos, {.18f, 3, 3}, {.22f, .28f, .29f}, 0, true});
        }
        // 要素を配列の末尾へ追加する。
        doors.push_back({stage.boxes.size(), {16.5f, 1.25f, 10.5f}, false});
        // 要素を配列の末尾へ追加する。
        stage.boxes.push_back({{16.5f, 1.25f, 10.5f}, {1.8f, 2.5f, .18f}, {.18f, .27f, .29f}, 0, true});
        for (auto camera : cameras)
        {
            auto body = camera.eye;
            // 角度から正弦を求め、向きを移動方向へ変換する。
            body.x -= std::sin(camera.yaw) * .5f;
            // 角度から余弦を求め、向きを移動方向へ変換する。
            body.z -= std::cos(camera.yaw) * .5f;
            // 要素を配列の末尾へ追加する。
            stage.boxes.push_back({body, {.32f, .22f, .32f}, {.07f, .12f, .14f}, .2f, false});
        }
    }
    // 警備室の床範囲。扉を開けても、この領域には霊を進入させない。
    static bool InSecurityRoom(DirectX::XMFLOAT3 point)
    {
        return point.x >= 9 && point.x <= 22.5f && point.z >= 1.5f && point.z < 10.5f;
    }
    bool Toggle(Stage &stage, size_t index, DirectX::XMFLOAT3 player, DirectX::XMFLOAT3 ghost)
    {
        auto &door = doors[index];
        auto &box = stage.boxes[door.box];
        // 人物が開口部にいる時は閉めない。閉じ込め・めり込みを防ぐ。
        // 中心からの大きな円ではなく、扉の厚みと人物の半径で挟み込みを判定。
        auto overlaps = [&](DirectX::XMFLOAT3 point) {
            // 値を指定した最小値から最大値の範囲へ収める。
            float dx =
                point.x -
                std::clamp(
                    point.x, door.closed.x - box.size.x * .5f,
                    door.closed.x + box.size.x * .5f);
            // 値を指定した最小値から最大値の範囲へ収める。
            float dz =
                point.z -
                std::clamp(
                    point.z, door.closed.z - box.size.z * .5f,
                    door.closed.z + box.size.z * .5f);
            return dx * dx + dz * dz < .35f * .35f;
        };
        if (door.open && (overlaps(player) || overlaps(ghost)))
            return false;
        door.open = !door.open;
        box.position = door.closed;
        if (door.open)
            // box.position.yを、右辺の値だけ増やす。
            box.position.y += 3.2f; // 上方へ収納する引き戸。
        box.solid = !door.open;
        return true;
    }
    int NearbyDoor(DirectX::XMFLOAT3 eye) const
    {
        for (size_t i = 0; i < doors.size(); ++i)
            if (Distance(eye, doors[i].closed) < 2.3f)
                return static_cast<int>(i);
        return -1;
    }
};
