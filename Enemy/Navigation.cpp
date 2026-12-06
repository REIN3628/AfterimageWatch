// 【このファイルの役割】敵の知覚・探索・経路。
#include "Navigation.h"
#include <queue>
#include <stdexcept>
DirectX::XMFLOAT3 Navigation::Point(int index)
{
    return {(index % Columns + .5f) * Spacing, 0, (index / Columns + .5f) * Spacing};
}
void Navigation::Build(const Stage &stage, bool verifyCollision)
{
    // 衝突箱を近くのマスへ振り分ける。各地点で全ステージの箱を調べる負荷を削減。
    std::vector<std::vector<const StageBox *>> nearby(Columns * Rows);
    for (const auto &box : stage.boxes)
    {
        if (!box.solid || box.position.y + box.size.y * .5f < .2f || box.position.y - box.size.y * .5f > 1.8f)
            continue;
        int left =
            // 値を指定した最小値から最大値の範囲へ収める。
            std::clamp(static_cast<int>(std::floor((box.position.x - box.size.x * .5f - .3f) / Spacing)), 0,
                       Columns - 1);
        int right =
            // 値を指定した最小値から最大値の範囲へ収める。
            std::clamp(static_cast<int>(std::floor((box.position.x + box.size.x * .5f + .3f) / Spacing)), 0,
                       Columns - 1);
        // 値を指定した最小値から最大値の範囲へ収める。
        int top = std::clamp(
            static_cast<int>(std::floor((box.position.z - box.size.z * .5f - .3f) / Spacing)), 0, Rows - 1);
        // 値を指定した最小値から最大値の範囲へ収める。
        int bottom = std::clamp(
            static_cast<int>(std::floor((box.position.z + box.size.z * .5f + .3f) / Spacing)), 0, Rows - 1);
        for (int z = top; z <= bottom; ++z)
            for (int x = left; x <= right; ++x)
                // 要素を配列の末尾へ追加する。
                nearby[z * Columns + x].push_back(&box);
    }
    auto accelerated = [&](float x, float z) {
        if (x < .3f || z < .3f || x > Stage::Width * Stage::Tile - .3f ||
            z > Stage::Depth * Stage::Tile - .3f)
            return false;
        int cellX = static_cast<int>(x / Spacing), cellZ = static_cast<int>(z / Spacing);
        for (const auto *box : nearby[cellZ * Columns + cellX])
        {
            float dx =
                // 値を指定した最小値から最大値の範囲へ収める。
                x - std::clamp(x, box->position.x - box->size.x * .5f, box->position.x + box->size.x * .5f);
            float dz =
                // 値を指定した最小値から最大値の範囲へ収める。
                z - std::clamp(z, box->position.z - box->size.z * .5f, box->position.z + box->size.z * .5f);
            if (dx * dx + dz * dz < .3f * .3f)
                return false;
        }
        return true;
    };
    auto canStand = [&](float x, float z) {
        bool result = accelerated(x, z);
        // 自動検証時だけ従来の判定と比較し、軽量化で通れる場所が変わらないことを確認。
        if (verifyCollision && result != stage.CanStand(x, z))
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Navigation collision mismatch");
        return result;
    };
    // 指定数の要素を初期値で埋める。
    links.assign(Columns * Rows, 0);
    std::vector<bool> valid(links.size());
    for (int i = 0; i < static_cast<int>(links.size()); ++i)
    {
        auto p = Point(i);
        // 壁の外の何もない空間は、衝突しなくても歩行経路に含めない。
        valid[i] = stage.walkable[static_cast<int>(p.z / Stage::Tile)][static_cast<int>(p.x / Stage::Tile)] &&
                   canStand(p.x, p.z);
    }
    const int dx[] = {-1, 1, 0, 0}, dz[] = {0, 0, -1, 1};
    for (int z = 0; z < Rows; ++z)
        for (int x = 0; x < Columns; ++x)
        {
            int index = z * Columns + x;
            if (!valid[index])
                continue;
            for (int side = 0; side < 4; ++side)
            {
                int nx = x + dx[side], nz = z + dz[side];
                if (nx < 0 || nz < 0 || nx >= Columns || nz >= Rows || !valid[nz * Columns + nx])
                    continue;
                auto a = Point(index);
                bool clear = true;
                for (int step = 1; step < 4; ++step)
                    if (!canStand(a.x + dx[side] * Spacing * step / 4, a.z + dz[side] * Spacing * step / 4))
                        clear = false;
                if (clear)
                    links[index] |= static_cast<unsigned char>(1 << side);
            }
        }
}
int Navigation::Nearest(DirectX::XMFLOAT3 point) const
{
    int result = -1;
    float best = 1e10f;
    for (int i = 0; i < static_cast<int>(links.size()); ++i)
        if (links[i])
        {
            auto p = Point(i);
            float d = (p.x - point.x) * (p.x - point.x) + (p.z - point.z) * (p.z - point.z);
            if (d < best)
            {
                best = d;
                result = i;
            }
        }
    return result;
}
std::vector<DirectX::XMFLOAT3> Navigation::Route(DirectX::XMFLOAT3 start, DirectX::XMFLOAT3 goal) const
{
    int first = Nearest(start), last = Nearest(goal);
    if (first < 0 || last < 0)
        return {};
    std::vector<int> previous(links.size(), -1);
    std::queue<int> pending;
    pending.push(first);
    previous[first] = first;
    const int offsets[] = {-1, 1, -Columns, Columns};
    while (!pending.empty() && previous[last] < 0)
    {
        int current = pending.front();
        pending.pop();
        for (int side = 0; side < 4; ++side)
            if (links[current] & (1 << side))
            {
                int next = current + offsets[side];
                if (previous[next] < 0)
                {
                    previous[next] = current;
                    pending.push(next);
                }
            }
    }
    if (previous[last] < 0)
        return {};
    std::vector<DirectX::XMFLOAT3> result;
    for (int i = last;; i = previous[i])
    {
        // 要素を配列の末尾へ追加する。
        result.push_back(Point(i));
        if (i == first)
            break;
    }
    std::reverse(result.begin(), result.end());
    return result;
}
