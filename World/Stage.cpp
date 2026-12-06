// 【このファイルの役割】ステージの配置と衝突。
// 実装。役割と変更点は対応するヘッダーのコメントを参照。
#include "Stage.h"

Stage::Stage()
{
    // 通れるマスを長方形で指定。範囲の両端を含む。ここが間取りの編集場所。
    Room(6, 1, 14, 6); // 監視室
    Room(9, 7, 11, 24); // 中央廊下
    Room(1, 9, 7, 14); // 左：研究室
    Room(13, 9, 19, 14); // 右：倉庫
    Room(1, 18, 7, 23); // 左奥：電源室
    Room(8, 11, 8, 12); // 研究室の入口
    Room(12, 11, 12, 12); // 倉庫の入口
    Room(8, 20, 8, 21); // 電源室の入口
    // 新棟は既存の部屋を移動せず、東側と北側へ増設する。
    // 上側・下側の連絡廊下を結び、引き返す以外にも帰れる環状経路を作る。
    Room(12, 7, 32, 8); // 南連絡廊下
    Room(30, 9, 32, 39); // 東廊下
    Room(9, 25, 29, 27); // 中央連絡廊下
    Room(9, 28, 11, 39); // 西の北廊下
    Room(12, 37, 29, 39); // 北連絡廊下
    Room(34, 10, 40, 16); // 医務室
    Room(33, 12, 33, 13); // 医務室の入口
    Room(34, 19, 40, 24); // 休憩室
    Room(33, 21, 33, 22); // 休憩室の入口
    Room(34, 28, 40, 34); // 資料室
    Room(33, 30, 33, 31); // 資料室の入口
    Room(15, 30, 24, 35); // 会議室
    Room(19, 28, 20, 29); // 会議室の南入口
    Room(19, 36, 20, 36); // 会議室の北入口：通り抜けできる。
    Room(1, 30, 7, 36); // サーバー室
    Room(8, 32, 8, 33); // サーバー室の入口
    BuildStructure();
    BuildFurniture();
    BuildAnnexFurniture();
    // 巡回点検の目印 通路中心の床面へ設置し衝突対象にはしない
    for (auto p : {DirectX::XMFLOAT3{15.75f,.02f,22.5f}, {15.75f,.02f,34.5f}, {47.25f,.02f,40.5f}})
        Add(p, {.7f,.03f,.7f}, {.16f,.27f,.23f}, false, .2f);
}

bool Stage::CanStand(float x, float z) const
{
    constexpr float radius = .3f;
    if (x < radius || z < radius || x > Width * Tile - radius || z > Depth * Tile - radius)
        return false;
    for (const auto &box : boxes)
    {
        if (!box.solid || box.position.y + box.size.y * .5f < .2f || box.position.y - box.size.y * .5f > 1.8f)
            continue;
        // 値を指定した最小値から最大値の範囲へ収める。
        float nearestX = std::clamp(x, box.position.x - box.size.x * .5f, box.position.x + box.size.x * .5f);
        // 値を指定した最小値から最大値の範囲へ収める。
        float nearestZ = std::clamp(z, box.position.z - box.size.z * .5f, box.position.z + box.size.z * .5f);
        float dx = x - nearestX, dz = z - nearestZ;
        if (dx * dx + dz * dz < radius * radius)
            return false;
    }
    return true;
}

void Stage::Room(int x0, int z0, int x1, int z1)
{
    for (int z = z0; z <= z1; ++z)
        for (int x = x0; x <= x1; ++x)
            walkable[z][x] = true;
}

bool Stage::IsFloor(int x, int z) const
{
    return x >= 0 && x < Width && z >= 0 && z < Depth && walkable[z][x];
}

void Stage::Add(DirectX::XMFLOAT3 p, DirectX::XMFLOAT3 size, DirectX::XMFLOAT3 color, bool solid,
                float emission)
{
    // 要素を配列の末尾へ追加する。
    boxes.push_back({p, size, color, emission, solid});
}

void Stage::BuildStructure()
{
    for (int z = 0; z < Depth; ++z)
        for (int x = 0; x < Width; ++x)
        {
            if (!IsFloor(x, z))
                continue;
            float px = (x + .5f) * Tile, pz = (z + .5f) * Tile;
            float grey = (x + z) % 2 == 0 ? .24f : .20f;
            Add({px, -.07f, pz}, {Tile, .14f, Tile}, {grey, grey + .02f, grey + .035f});
            Add({px, 3.25f, pz}, {Tile, .12f, Tile}, {.13f, .15f, .18f});
            // 隣が通路でない面にだけ壁を置く。入口部分には壁を生成しない。
            for (int side = 0; side < 4; ++side)
            {
                int dx = side == 0 ? -1 : side == 1 ? 1 : 0;
                int dz = side == 2 ? -1 : side == 3 ? 1 : 0;
                if (IsFloor(x + dx, z + dz))
                    continue;
                DirectX::XMFLOAT3 p{px + dx * Tile * .5f, 1.6f, pz + dz * Tile * .5f};
                // 大きさを用意する。後続の処理でこの値を利用する。
                DirectX::XMFLOAT3 size{dx ? .16f : Tile, 3.2f, dz ? .16f : Tile};
                Add(p, size, {.37f, .40f, .42f});
                p.y = .5f;
                size.y = .06f;
                // 壁の低い位置の帯。奥行きが読み取りやすくなる。
                // size.xを、右辺の値だけ増やす。
                size.x += .012f;
                // size.zを、右辺の値だけ増やす。
                size.z += .012f;
                Add(p, size, {.11f, .25f, .27f}, false);
            }
            if (((x == 10 || x == 31) && z % 3 == 0) || ((z == 7 || z == 26 || z == 38) && x % 4 == 0))
                Add({px, 3.12f, pz}, {.18f, .05f, 1.05f}, {.65f, .85f, .9f}, false, 1);
        }
}

void Stage::BuildFurniture()
{
    // 監視机とモニター：映像の切替は後の段階。現在は発光する画面の模型。
    Add({15, .65f, 2.8f}, {5, 1.3f, 1.1f}, {.12f, .17f, .20f});
    for (int i = -1; i <= 1; ++i)
    {
        float x = 15 + i * 1.45f;
        Add({x, 1.7f, 2.7f}, {1.25f, .8f, .16f}, {.035f, .045f, .055f});
        Add({x, 1.7f, 2.8f}, {1.08f, .62f, .04f}, {.07f, .50f, .52f}, false, .8f);
        Add({x, 1.1f, 3.4f}, {.7f, .1f, .25f}, {.16f, .19f, .20f}, false);
    }
    // 部屋の南端を横断する壁。既存の外周壁につなぎ、中央だけ出入口を残す。
    Add({12.3f, 1.6f, 10.5f}, {6.6f, 3.2f, .18f}, {.27f, .32f, .33f});
    Add({19.95f, 1.6f, 10.5f}, {5.1f, 3.2f, .18f}, {.27f, .32f, .33f});
    Add({16.5f, 2.85f, 10.5f}, {1.8f, .7f, .18f}, {.27f, .32f, .33f});
    // ロッカー、書類棚、椅子、掲示板、壁時計。机から出口への動線を空ける。
    for (int i = 0; i < 3; ++i)
        Add({10.2f + i * .75f, 1.05f, 2.2f}, {.65f, 2.1f, .65f}, {.22f, .28f, .30f});
    Add({21.4f, 1.1f, 4}, {.7f, 2.2f, 2}, {.28f, .22f, .17f});
    for (int i = 0; i < 4; ++i)
        Add({20.98f, .35f + i * .45f, 4}, {.12f, .27f, 1.7f}, {.55f, .48f, .32f}, false);
    Add({13.4f, .45f, 4.8f}, {.65f, .9f, .65f}, {.10f, .16f, .18f});
    Add({13.4f, 1.1f, 5.05f}, {.65f, .7f, .14f}, {.10f, .16f, .18f});
    Add({20, 1.8f, 1.64f}, {2.4f, 1.2f, .08f}, {.3f, .24f, .15f}, false);
    Add({20, 1.8f, 1.7f}, {1.8f, .8f, .03f}, {.7f, .72f, .65f}, false);
    Add({17.3f, 2.45f, 1.66f}, {.5f, .5f, .08f}, {.8f, .82f, .78f}, false);
    Add({17.3f, 2.47f, 1.72f}, {.03f, .2f, .03f}, {.06f, .08f, .08f}, false);
    Add({15.5f, 3.1f, 5}, {2.5f, .08f, .65f}, {.65f, .76f, .72f}, false, 1);
    // 研究室：中央の作業台と機器。入口から奥へ回り込める空間を残す。
    Add({6.2f, .5f, 17.5f}, {3, 1, 1.2f}, {.30f, .34f, .35f});
    Add({6.2f, 1.25f, 17.5f}, {.8f, .5f, .65f}, {.12f, .32f, .36f});
    // 倉庫：棚と箱。床と同じ箱データから描画・衝突を作る。
    for (int i = 0; i < 3; ++i)
    {
        float shelfZ = 15.3f + i * 2.2f;
        for (int tier = 0; tier < 4; ++tier)
            Add({27.5f, .15f + tier * .7f, shelfZ}, {1.4f, .10f, 1.2f}, {.22f, .25f, .27f});
        for (int side = -1; side <= 1; side += 2)
            for (int end = -1; end <= 1; end += 2)
                Add({27.5f + side * .65f, 1.15f, shelfZ + end * .55f}, {.08f, 2.3f, .08f},
                    {.18f, .21f, .23f});
        Add({24.5f, .45f, 15.3f + i * 2.2f}, {.9f, .9f, .9f}, {.38f, .29f, .18f});
    }
    // 電源室：盤面と緑の表示灯。
    for (int i = 0; i < 3; ++i)
    {
        Add({3.2f + i * 2, 1.1f, 33}, {1.4f, 2.2f, .6f}, {.20f, .27f, .29f});
        Add({3.2f + i * 2, 1.65f, 32.68f}, {.3f, .16f, .03f}, {.12f, .9f, .35f}, false, 1);
        Add({3.2f + i * 2, 1.1f, 32.68f}, {.95f, .55f, .03f}, {.07f, .10f, .12f}, false);
    }
    // 各入口の色。青=研究室、黄=倉庫、緑=電源室。
    Add({12, 2.7f, 18}, {.1f, .18f, 1.8f}, {.15f, .55f, .95f}, false, 1);
    Add({19.5f, 2.7f, 18}, {.1f, .18f, 1.8f}, {.95f, .65f, .12f}, false, 1);
    Add({12, 2.7f, 31.5f}, {.1f, .18f, 1.8f}, {.15f, .85f, .38f}, false, 1);
    Add({15.75f, 2.4f, 37.3f}, {1.2f, .35f, .05f}, {.18f, .85f, .45f}, false, 1);
}

void Stage::BuildAnnexFurniture()
{
    // 医務室：ベッドと枕。入口側には家具を置かず、部屋の中央を通れるようにする。
    for (int i = 0; i < 3; ++i)
    {
        float z = 17 + i * 2.4f;
        Add({58, .45f, z}, {2.3f, .9f, 1.1f}, {.65f, .73f, .73f});
        Add({58.75f, .97f, z}, {.55f, .14f, .85f}, {.85f, .90f, .88f}, false);
    }
    // 休憩室：テーブル、ソファ、自動販売機の模型。
    Add({56, .48f, 32.5f}, {2, .96f, 1.2f}, {.36f, .28f, .20f});
    Add({59, .45f, 32.5f}, {1, .9f, 3.5f}, {.18f, .32f, .36f});
    Add({53.5f, 1.1f, 35.7f}, {1.1f, 2.2f, .7f}, {.24f, .28f, .34f});
    Add({53.5f, 1.4f, 35.33f}, {.75f, .8f, .03f}, {.35f, .65f, .9f}, false, .6f);
    // 資料室：棚の列。中央通路と入口までの動線を残す。
    for (int row = 0; row < 3; ++row)
    {
        float z = 44 + row * 2.6f;
        Add({58, 1.1f, z}, {3, 2.2f, .55f}, {.28f, .23f, .18f});
        for (int shelf = 0; shelf < 3; ++shelf)
            Add({58, .4f + shelf * .65f, z - .29f}, {2.7f, .38f, .06f}, {.48f, .40f, .29f}, false);
    }
    // 会議室：長机と椅子。南北の扉を結ぶ道は机の両側にある。
    Add({29.5f, .6f, 49.5f}, {6, 1.2f, 2.2f}, {.31f, .25f, .20f});
    for (int i = 0; i < 4; ++i)
        for (int side = -1; side <= 1; side += 2)
            Add({27.3f + i * 1.5f, .4f, 49.5f + side * 2}, {.6f, .8f, .6f}, {.16f, .20f, .23f});
    // サーバー室：ラックと青い表示灯。
    for (int i = 0; i < 4; ++i)
    {
        float z = 47 + i * 1.8f;
        Add({3.4f, 1.25f, z}, {1.2f, 2.5f, 1.1f}, {.07f, .10f, .13f});
        Add({4.02f, 1.8f, z}, {.03f, .12f, .75f}, {.15f, .6f, .95f}, false, 1);
    }
    // 新棟入口の目印：白=医務室、橙=休憩室、紫=資料室、青=サーバー室。
    Add({50.25f, 2.6f, 19.5f}, {.1f, .2f, 1.6f}, {.85f, .95f, .95f}, false, 1);
    Add({50.25f, 2.6f, 33}, {.1f, .2f, 1.6f}, {.95f, .55f, .15f}, false, 1);
    Add({50.25f, 2.6f, 46.5f}, {.1f, .2f, 1.6f}, {.65f, .3f, .95f}, false, 1);
    Add({12.75f, 2.6f, 49.5f}, {.1f, .2f, 1.6f}, {.15f, .5f, .95f}, false, 1);
}
