// 【このファイルの役割】ステージの配置と衝突。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "Collision.h" から読み込む。
#include "Collision.h"
// このファイルで使用する宣言を "Stage.h" から読み込む。
#include "Stage.h"
// このファイルで使用する宣言を <string> から読み込む。
#include <string>
// 扉の位置は既存の出入口に合わせる。閉鎖時は衝突と視線判定の両方で遮る。
// 関連する値や処理、状態の名前をひとつの型として定義する。
struct BuildingDoor
// ここから処理・データのまとまりを開始する。
{
    // boxという名前の作業用データを用意する。後続の処理でこの値を利用する。
    size_t box;
    // closedという名前の作業用データを用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 closed;
    // openという名前の作業用データを用意する。右辺の値を初期値として設定する。
    bool open = false;
    // ここまでで処理・データのまとまりを閉じる。
};
// 関連する値や処理、状態の名前をひとつの型として定義する。
struct SecurityCamera
// ここから処理・データのまとまりを開始する。
{
    // プレイヤーの視点位置を用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 eye;
    // 左右の向き（ラジアン）を用意する。後続の処理でこの値を利用する。
    float yaw, pitch;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    const wchar_t *name;
    // ここまでで処理・データのまとまりを閉じる。
};
// 関連する値や処理、状態の名前をひとつの型として定義する。
class BuildingSystems
// ここから処理・データのまとまりを開始する。
{
    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::vector<BuildingDoor> doors;
    // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
    inline static const std::array<SecurityCamera, 6> cameras{
        {{{16, 2.8f, 10.8f}, 0, -.18f, L"中央廊下"},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {{3, 2.8f, 14.5f}, .65f, -.3f, L"事務室"},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {{20.5f, 2.8f, 14.5f}, .5f, -.3f, L"倉庫"},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {{3, 2.8f, 28}, .4f, -.3f, L"電気室"},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {{24, 2.8f, 46}, .7f, -.3f, L"会議室"},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {{47, 2.8f, 14}, 0, -.2f, L"東廊下"}}};
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    inline static const std::array<DirectX::XMFLOAT3, 2> hiding{{{23, 1, 20}, {35, 1, 51}}};
    // Distance関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    static float Distance(DirectX::XMFLOAT3 a, DirectX::XMFLOAT3 b)
    // ここから処理・データのまとまりを開始する。
    {
        // X方向の座標または番号を用意する。右辺の値を初期値として設定する。
        float x = a.x - b.x, z = a.z - b.z;
        // 平方根を求め、二乗から長さを計算する。
        return std::sqrt(x * x + z * z);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Build関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Build(Stage &stage)
    // ここから処理・データのまとまりを開始する。
    {
        // 配列の要素をすべて取り除く。
        doors.clear();
        // locationsという名前の作業用データを用意する。右辺の値を初期値として設定する。
        const DirectX::XMFLOAT3 locations[] = {
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {12.75f, 1.5f, 18},
            {18.75f, 1.5f, 18},
            {12.75f, 1.5f, 31.5f},
            {50.25f, 1.5f, 19.5f},
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {50.25f, 1.5f, 33},
            {50.25f, 1.5f, 46.5f},
            {12.75f, 1.5f, 49.5f}};
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (auto pos : locations)
        // ここから処理・データのまとまりを開始する。
        {
            // 要素を配列の末尾へ追加する。
            doors.push_back({stage.boxes.size(), pos, false});
            // 要素を配列の末尾へ追加する。
            stage.boxes.push_back({pos, {.18f, 3, 3}, {.22f, .28f, .29f}, 0, true});
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 要素を配列の末尾へ追加する。
        doors.push_back({stage.boxes.size(), {16.5f, 1.25f, 10.5f}, false});
        // 要素を配列の末尾へ追加する。
        stage.boxes.push_back({{16.5f, 1.25f, 10.5f}, {1.8f, 2.5f, .18f}, {.18f, .27f, .29f}, 0, true});
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (auto camera : cameras)
        // ここから処理・データのまとまりを開始する。
        {
            // bodyという名前の作業用データを用意する。右辺の値を初期値として設定する。
            auto body = camera.eye;
            // 角度から正弦を求め、向きを移動方向へ変換する。
            body.x -= std::sin(camera.yaw) * .5f;
            // 角度から余弦を求め、向きを移動方向へ変換する。
            body.z -= std::cos(camera.yaw) * .5f;
            // 要素を配列の末尾へ追加する。
            stage.boxes.push_back({body, {.32f, .22f, .32f}, {.07f, .12f, .14f}, .2f, false});
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 警備室の床範囲。扉を開けても、この領域には霊を進入させない。
    // InSecurityRoom関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    static bool InSecurityRoom(DirectX::XMFLOAT3 point)
    // ここから処理・データのまとまりを開始する。
    {
        // 計算した point.x >= 9 && point.x <= 22.5f && point.z >= 1.5f && point.z < 10.5f を呼び出し元へ返す。
        return point.x >= 9 && point.x <= 22.5f && point.z >= 1.5f && point.z < 10.5f;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Toggle関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool Toggle(Stage &stage, size_t index, DirectX::XMFLOAT3 player, DirectX::XMFLOAT3 ghost)
    // ここから処理・データのまとまりを開始する。
    {
        // doorという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto &door = doors[index];
        // boxという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto &box = stage.boxes[door.box];
        // 人物が開口部にいる時は閉めない。閉じ込め・めり込みを防ぐ。
        // 中心からの大きな円ではなく、扉の厚みと人物の半径で挟み込みを判定。
        // overlapsという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto overlaps = [&](DirectX::XMFLOAT3 point) {
            // 値を指定した最小値から最大値の範囲へ収める。
            float dx =
                point.x -
                std::clamp(
                    point.x, door.closed.x - box.size.x * .5f,
                    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                    door.closed.x + box.size.x * .5f);
            // 値を指定した最小値から最大値の範囲へ収める。
            float dz =
                point.z -
                std::clamp(
                    point.z, door.closed.z - box.size.z * .5f,
                    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                    door.closed.z + box.size.z * .5f);
            // 計算した dx * dx + dz * dz < .35f * .35f を呼び出し元へ返す。
            return dx * dx + dz * dz < .35f * .35f;
            // ここまでで処理・データのまとまりを閉じる。
        };
        // 条件 (door.open && (overlaps(player) || overlaps(ghost))) が成立すると、続く処理へ進む。
        if (door.open && (overlaps(player) || overlaps(ghost)))
            // 計算した false を呼び出し元へ返す。
            return false;
        // door.openを、右辺の値へ更新する。
        door.open = !door.open;
        // box.positionを、右辺の値へ更新する。
        box.position = door.closed;
        // 条件 (door.open) が成立すると、続く処理へ進む。
        if (door.open)
            // box.position.yを、右辺の値だけ増やす。
            box.position.y += 3.2f; // 上方へ収納する引き戸。
        // box.solidを、右辺の値へ更新する。
        box.solid = !door.open;
        // 計算した true を呼び出し元へ返す。
        return true;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // NearbyDoor関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    int NearbyDoor(DirectX::XMFLOAT3 eye) const
    // ここから処理・データのまとまりを開始する。
    {
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (size_t i = 0; i < doors.size(); ++i)
            // 条件 (Distance(eye, doors[i].closed) < 2.3f) が成立すると、続く処理へ進む。
            if (Distance(eye, doors[i].closed) < 2.3f)
                // 計算した static_cast<int>(i) を呼び出し元へ返す。
                return static_cast<int>(i);
        // 計算した -1 を呼び出し元へ返す。
        return -1;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
};
