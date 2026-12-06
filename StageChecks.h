// 【このファイルの役割】以前の互換用コード。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 【注意】旧版の実装です。現在の編集対象はWorld・Graphics・Gameplay・Tests内の同名ファイルです。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "Stage.h" から読み込む。
#include "Stage.h"
// このファイルで使用する宣言を <queue> から読み込む。
#include <queue>
// このファイルで使用する宣言を <stdexcept> から読み込む。
#include <stdexcept>

// --capture時だけ実行。配置変更で部屋が閉じたり、開始地点が家具に埋まったりした場合に検出する。
// ValidateStage関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
inline void ValidateStage(const Stage &stage, const std::vector<DirectX::XMFLOAT3> &approaches = {})
// ここから処理・データのまとまりを開始する。
{
    // requireという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto require = [](bool ok, const char *label) {
        // 条件 (!ok) が成立すると、続く処理へ進む。
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error(label);
        // ここまでで処理・データのまとまりを閉じる。
    };
    // startという名前の作業用データを用意する。右辺の値を初期値として設定する。
    const auto start = stage.Spawn();
    // その座標で人物が壁や家具に重ならず立てるかを調べる。
    require(stage.CanStand(start.x, start.z), "Spawn is blocked.");
    // その座標で人物が壁や家具に重ならず立てるかを調べる。
    require(!stage.CanStand(-1, 3), "Outside bounds is walkable.");
    // その座標で人物が壁や家具に重ならず立てるかを調べる。
    require(!stage.CanStand(15, 2.8f), "Desk collision missing.");
    // その座標で人物が壁や家具に重ならず立てるかを調べる。
    require(!stage.CanStand(9, 5), "Wall collision missing.");
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::array<std::array<bool, Stage::Width>, Stage::Depth> visited{};
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::queue<std::pair<int, int>> pending;
    // sxという名前の作業用データを用意する。右辺の値を初期値として設定する。
    int sx = static_cast<int>(start.x / Stage::Tile), sz = static_cast<int>(start.z / Stage::Tile);
    // pushを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    pending.push({sx, sz});
    // visited[sz][sx]を、右辺の値へ更新する。
    visited[sz][sx] = true;
    // 条件が成立している間、続く処理を繰り返す。
    while (!pending.empty())
    // ここから処理・データのまとまりを開始する。
    {
        // frontを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        auto [x, z] = pending.front();
        // popを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        pending.pop();
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (auto [dx, dz] : {std::pair{-1, 0}, {1, 0}, {0, -1}, {0, 1}})
        // ここから処理・データのまとまりを開始する。
        {
            // nxという名前の作業用データを用意する。右辺の値を初期値として設定する。
            int nx = x + dx, nz = z + dz;
            // 条件 (nx < 0 || nx >= Stage::Width || nz < 0 || nz >= Stage::Depth || visited[nz][nx] || が成立すると、続く処理へ進む。
            if (nx < 0 || nx >= Stage::Width || nz < 0 || nz >= Stage::Depth || visited[nz][nx] ||
                // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                !stage.walkable[nz][nx])
                // 今回の繰り返しをここで終え、次の要素へ進む。
                continue;
            // clearという名前の作業用データを用意する。右辺の値を初期値として設定する。
            bool clear = true;
            // 隣接マスの中心だけでなく、途中の壁・家具も検査する。
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (int step = 0; step <= 15; ++step)
                // 条件 (!stage.CanStand((x + .5f + dx * (step / 15.0f)) * Stage::Tile, が成立すると、続く処理へ進む。
                if (!stage.CanStand(
                        (x + .5f + dx * (step / 15.0f)) * Stage::Tile,
                        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                        (z + .5f + dz * (step / 15.0f)) * Stage::Tile))
                    // clearを、右辺の値へ更新する。
                    clear = false;
            // 条件 (clear) が成立すると、続く処理へ進む。
            if (clear)
            // ここから処理・データのまとまりを開始する。
            {
                // visited[nz][nx]を、右辺の値へ更新する。
                visited[nz][nx] = true;
                // pushを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                pending.push({nx, nz});
                // ここまでで処理・データのまとまりを閉じる。
            }
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(visited[12][4], "Lab is unreachable.");
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(visited[12][15], "Storage is unreachable.");
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(visited[20][4], "Power room is unreachable.");
    // 奥の中央には出口端末を設置するので、その横まで歩けることを確認する。
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(visited[24][11], "Corridor end is unreachable.");
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(visited[12][36], "Medical room is unreachable.");
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(visited[21][35], "Lounge is unreachable.");
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(visited[31][36], "Archive is unreachable.");
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(visited[31][17], "Meeting room is unreachable.");
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(visited[33][4], "Server room is unreachable.");
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(visited[7][25] && visited[26][25] && visited[38][25], "Loop corridors are disconnected.");
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (const auto &point : approaches)
    // ここから処理・データのまとまりを開始する。
    {
        // X方向の座標または番号を用意する。右辺の値を初期値として設定する。
        int x = static_cast<int>(point.x / Stage::Tile), z = static_cast<int>(point.z / Stage::Tile);
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(x >= 0 && x < Stage::Width && z >= 0 && z < Stage::Depth && visited[z][x],
                // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                "Random terminal approach is unreachable.");
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
}
