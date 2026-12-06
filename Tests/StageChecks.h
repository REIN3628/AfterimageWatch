// 【このファイルの役割】自動検証。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../World/Stage.h"
#include <queue>
#include <stdexcept>

// --capture時だけ実行。配置変更で部屋が閉じたり、開始地点が家具に埋まったりした場合に検出する。
inline void ValidateStage(const Stage &stage, const std::vector<DirectX::XMFLOAT3> &approaches = {})
{
    auto require = [](bool ok, const char *label) {
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error(label);
    };
    const auto start = stage.Spawn();
    // その座標で人物が壁や家具に重ならず立てるかを調べる。
    require(stage.CanStand(start.x, start.z), "Spawn is blocked.");
    // その座標で人物が壁や家具に重ならず立てるかを調べる。
    require(!stage.CanStand(-1, 3), "Outside bounds is walkable.");
    // その座標で人物が壁や家具に重ならず立てるかを調べる。
    require(!stage.CanStand(15, 2.8f), "Desk collision missing.");
    // その座標で人物が壁や家具に重ならず立てるかを調べる。
    require(!stage.CanStand(9, 5), "Wall collision missing.");
    std::array<std::array<bool, Stage::Width>, Stage::Depth> visited{};
    std::queue<std::pair<int, int>> pending;
    int sx = static_cast<int>(start.x / Stage::Tile), sz = static_cast<int>(start.z / Stage::Tile);
    pending.push({sx, sz});
    visited[sz][sx] = true;
    while (!pending.empty())
    {
        auto [x, z] = pending.front();
        pending.pop();
        for (auto [dx, dz] : {std::pair{-1, 0}, {1, 0}, {0, -1}, {0, 1}})
        {
            int nx = x + dx, nz = z + dz;
            if (nx < 0 || nx >= Stage::Width || nz < 0 || nz >= Stage::Depth || visited[nz][nx] ||
                !stage.walkable[nz][nx])
                continue;
            bool clear = true;
            // 隣接マスの中心だけでなく、途中の壁・家具も検査する。
            for (int step = 0; step <= 15; ++step)
                if (!stage.CanStand(
                        (x + .5f + dx * (step / 15.0f)) * Stage::Tile,
                        (z + .5f + dz * (step / 15.0f)) * Stage::Tile))
                    clear = false;
            if (clear)
            {
                visited[nz][nx] = true;
                pending.push({nx, nz});
            }
        }
    }
    require(visited[12][4], "Lab is unreachable.");
    require(visited[12][15], "Storage is unreachable.");
    require(visited[20][4], "Power room is unreachable.");
    // 奥の中央には出口端末を設置するので、その横まで歩けることを確認する。
    require(visited[24][11], "Corridor end is unreachable.");
    require(visited[12][36], "Medical room is unreachable.");
    require(visited[21][35], "Lounge is unreachable.");
    require(visited[31][36], "Archive is unreachable.");
    require(visited[31][17], "Meeting room is unreachable.");
    require(visited[33][4], "Server room is unreachable.");
    require(visited[7][25] && visited[26][25] && visited[38][25], "Loop corridors are disconnected.");
    for (const auto &point : approaches)
    {
        int x = static_cast<int>(point.x / Stage::Tile), z = static_cast<int>(point.z / Stage::Tile);
        require(x >= 0 && x < Stage::Width && z >= 0 && z < Stage::Depth && visited[z][x],
                "Random terminal approach is unreachable.");
    }
}
