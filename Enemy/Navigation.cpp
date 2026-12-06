// 【このファイルの役割】敵の知覚・探索・経路。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// このファイルで使用する宣言を "Navigation.h" から読み込む。
#include "Navigation.h"
// このファイルで使用する宣言を <queue> から読み込む。
#include <queue>
// このファイルで使用する宣言を <stdexcept> から読み込む。
#include <stdexcept>
// Navigation関数の入力と戻り値の型を定義する。&付き引数は元のデータを参照する。
DirectX::XMFLOAT3 Navigation::Point(int index)
// ここから処理・データのまとまりを開始する。
{
    // 計算した {(index % Columns + .5f) * Spacing, 0, (index / Columns + .5f) * Spacing} を呼び出し元へ返す。
    return {(index % Columns + .5f) * Spacing, 0, (index / Columns + .5f) * Spacing};
    // ここまでで処理・データのまとまりを閉じる。
}
// Navigation::Build関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Navigation::Build(const Stage &stage, bool verifyCollision)
// ここから処理・データのまとまりを開始する。
{
    // 衝突箱を近くのマスへ振り分ける。各地点で全ステージの箱を調べる負荷を削減。
    // nearbyを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    std::vector<std::vector<const StageBox *>> nearby(Columns * Rows);
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (const auto &box : stage.boxes)
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (!box.solid || box.position.y + box.size.y * .5f < .2f || box.position.y - box.size.y * .5f > 1.8f) が成立すると、続く処理へ進む。
        if (!box.solid || box.position.y + box.size.y * .5f < .2f || box.position.y - box.size.y * .5f > 1.8f)
            // 今回の繰り返しをここで終え、次の要素へ進む。
            continue;
        // leftという名前の作業用データを用意する。右辺の値を初期値として設定する。
        int left =
            // 値を指定した最小値から最大値の範囲へ収める。
            std::clamp(static_cast<int>(std::floor((box.position.x - box.size.x * .5f - .3f) / Spacing)), 0,
                       // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                       Columns - 1);
        // 左右方向の入力を用意する。右辺の値を初期値として設定する。
        int right =
            // 値を指定した最小値から最大値の範囲へ収める。
            std::clamp(static_cast<int>(std::floor((box.position.x + box.size.x * .5f + .3f) / Spacing)), 0,
                       // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                       Columns - 1);
        // 値を指定した最小値から最大値の範囲へ収める。
        int top = std::clamp(
            // std::floorを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            static_cast<int>(std::floor((box.position.z - box.size.z * .5f - .3f) / Spacing)), 0, Rows - 1);
        // 値を指定した最小値から最大値の範囲へ収める。
        int bottom = std::clamp(
            // std::floorを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            static_cast<int>(std::floor((box.position.z + box.size.z * .5f + .3f) / Spacing)), 0, Rows - 1);
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int z = top; z <= bottom; ++z)
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (int x = left; x <= right; ++x)
                // 要素を配列の末尾へ追加する。
                nearby[z * Columns + x].push_back(&box);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // acceleratedという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto accelerated = [&](float x, float z) {
        // 条件 (x < .3f || z < .3f || x > Stage::Width * Stage::Tile - .3f || が成立すると、続く処理へ進む。
        if (x < .3f || z < .3f || x > Stage::Width * Stage::Tile - .3f ||
            // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
            z > Stage::Depth * Stage::Tile - .3f)
            // 計算した false を呼び出し元へ返す。
            return false;
        // cellXという名前の作業用データを用意する。右辺の値を初期値として設定する。
        int cellX = static_cast<int>(x / Spacing), cellZ = static_cast<int>(z / Spacing);
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (const auto *box : nearby[cellZ * Columns + cellX])
        // ここから処理・データのまとまりを開始する。
        {
            // X方向の移動量を用意する。右辺の値を初期値として設定する。
            float dx =
                // 値を指定した最小値から最大値の範囲へ収める。
                x - std::clamp(x, box->position.x - box->size.x * .5f, box->position.x + box->size.x * .5f);
            // Z方向の移動量を用意する。右辺の値を初期値として設定する。
            float dz =
                // 値を指定した最小値から最大値の範囲へ収める。
                z - std::clamp(z, box->position.z - box->size.z * .5f, box->position.z + box->size.z * .5f);
            // 条件 (dx * dx + dz * dz < .3f * .3f) が成立すると、続く処理へ進む。
            if (dx * dx + dz * dz < .3f * .3f)
                // 計算した false を呼び出し元へ返す。
                return false;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 計算した true を呼び出し元へ返す。
        return true;
        // ここまでで処理・データのまとまりを閉じる。
    };
    // canStandという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto canStand = [&](float x, float z) {
        // 処理の結果を用意する。右辺の値を初期値として設定する。
        bool result = accelerated(x, z);
        // 自動検証時だけ従来の判定と比較し、軽量化で通れる場所が変わらないことを確認。
        // 条件 (verifyCollision && result != stage.CanStand(x, z)) が成立すると、続く処理へ進む。
        if (verifyCollision && result != stage.CanStand(x, z))
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Navigation collision mismatch");
        // 計算した result を呼び出し元へ返す。
        return result;
        // ここまでで処理・データのまとまりを閉じる。
    };
    // 指定数の要素を初期値で埋める。
    links.assign(Columns * Rows, 0);
    // validを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    std::vector<bool> valid(links.size());
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < static_cast<int>(links.size()); ++i)
    // ここから処理・データのまとまりを開始する。
    {
        // pという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto p = Point(i);
        // 壁の外の何もない空間は、衝突しなくても歩行経路に含めない。
        // valid[i]を、右辺の値へ更新する。
        valid[i] = stage.walkable[static_cast<int>(p.z / Stage::Tile)][static_cast<int>(p.x / Stage::Tile)] &&
                   // canStandを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                   canStand(p.x, p.z);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // X方向の移動量を用意する。右辺の値を初期値として設定する。
    const int dx[] = {-1, 1, 0, 0}, dz[] = {0, 0, -1, 1};
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int z = 0; z < Rows; ++z)
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int x = 0; x < Columns; ++x)
        // ここから処理・データのまとまりを開始する。
        {
            // 配列内の位置を用意する。右辺の値を初期値として設定する。
            int index = z * Columns + x;
            // 条件 (!valid[index]) が成立すると、続く処理へ進む。
            if (!valid[index])
                // 今回の繰り返しをここで終え、次の要素へ進む。
                continue;
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (int side = 0; side < 4; ++side)
            // ここから処理・データのまとまりを開始する。
            {
                // nxという名前の作業用データを用意する。右辺の値を初期値として設定する。
                int nx = x + dx[side], nz = z + dz[side];
                // 条件 (nx < 0 || nz < 0 || nx >= Columns || nz >= Rows || !valid[nz * Columns + nx]) が成立すると、続く処理へ進む。
                if (nx < 0 || nz < 0 || nx >= Columns || nz >= Rows || !valid[nz * Columns + nx])
                    // 今回の繰り返しをここで終え、次の要素へ進む。
                    continue;
                // aという名前の作業用データを用意する。右辺の値を初期値として設定する。
                auto a = Point(index);
                // clearという名前の作業用データを用意する。右辺の値を初期値として設定する。
                bool clear = true;
                // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
                for (int step = 1; step < 4; ++step)
                    // 条件 (!canStand(a.x + dx[side] * Spacing * step / 4, a.z + dz[side] * Spacing * step / 4)) が成立すると、続く処理へ進む。
                    if (!canStand(a.x + dx[side] * Spacing * step / 4, a.z + dz[side] * Spacing * step / 4))
                        // clearを、右辺の値へ更新する。
                        clear = false;
                // 条件 (clear) が成立すると、続く処理へ進む。
                if (clear)
                    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                    links[index] |= static_cast<unsigned char>(1 << side);
                // ここまでで処理・データのまとまりを閉じる。
            }
            // ここまでで処理・データのまとまりを閉じる。
        }
    // ここまでで処理・データのまとまりを閉じる。
}
// Navigation::Nearest関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
int Navigation::Nearest(DirectX::XMFLOAT3 point) const
// ここから処理・データのまとまりを開始する。
{
    // 処理の結果を用意する。右辺の値を初期値として設定する。
    int result = -1;
    // これまでで最も近い値を用意する。右辺の値を初期値として設定する。
    float best = 1e10f;
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < static_cast<int>(links.size()); ++i)
        // 条件 (links[i]) が成立すると、続く処理へ進む。
        if (links[i])
        // ここから処理・データのまとまりを開始する。
        {
            // pという名前の作業用データを用意する。右辺の値を初期値として設定する。
            auto p = Point(i);
            // dという名前の作業用データを用意する。右辺の値を初期値として設定する。
            float d = (p.x - point.x) * (p.x - point.x) + (p.z - point.z) * (p.z - point.z);
            // 条件 (d < best) が成立すると、続く処理へ進む。
            if (d < best)
            // ここから処理・データのまとまりを開始する。
            {
                // これまでで最も近い値を、右辺の値へ更新する。
                best = d;
                // 処理の結果を、右辺の値へ更新する。
                result = i;
                // ここまでで処理・データのまとまりを閉じる。
            }
            // ここまでで処理・データのまとまりを閉じる。
        }
    // 計算した result を呼び出し元へ返す。
    return result;
    // ここまでで処理・データのまとまりを閉じる。
}
// Navigation::Routeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
std::vector<DirectX::XMFLOAT3> Navigation::Route(DirectX::XMFLOAT3 start, DirectX::XMFLOAT3 goal) const
// ここから処理・データのまとまりを開始する。
{
    // firstという名前の作業用データを用意する。右辺の値を初期値として設定する。
    int first = Nearest(start), last = Nearest(goal);
    // 条件 (first < 0 || last < 0) が成立すると、続く処理へ進む。
    if (first < 0 || last < 0)
        // 計算した {} を呼び出し元へ返す。
        return {};
    // previousを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    std::vector<int> previous(links.size(), -1);
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::queue<int> pending;
    // pushを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    pending.push(first);
    // previous[first]を、右辺の値へ更新する。
    previous[first] = first;
    // offsetsという名前の作業用データを用意する。右辺の値を初期値として設定する。
    const int offsets[] = {-1, 1, -Columns, Columns};
    // 条件が成立している間、続く処理を繰り返す。
    while (!pending.empty() && previous[last] < 0)
    // ここから処理・データのまとまりを開始する。
    {
        // currentという名前の作業用データを用意する。右辺の値を初期値として設定する。
        int current = pending.front();
        // popを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        pending.pop();
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int side = 0; side < 4; ++side)
            // 条件 (links[current] & (1 << side)) が成立すると、続く処理へ進む。
            if (links[current] & (1 << side))
            // ここから処理・データのまとまりを開始する。
            {
                // nextという名前の作業用データを用意する。右辺の値を初期値として設定する。
                int next = current + offsets[side];
                // 条件 (previous[next] < 0) が成立すると、続く処理へ進む。
                if (previous[next] < 0)
                // ここから処理・データのまとまりを開始する。
                {
                    // previous[next]を、右辺の値へ更新する。
                    previous[next] = current;
                    // pushを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                    pending.push(next);
                    // ここまでで処理・データのまとまりを閉じる。
                }
                // ここまでで処理・データのまとまりを閉じる。
            }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 条件 (previous[last] < 0) が成立すると、続く処理へ進む。
    if (previous[last] < 0)
        // 計算した {} を呼び出し元へ返す。
        return {};
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::vector<DirectX::XMFLOAT3> result;
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = last;; i = previous[i])
    // ここから処理・データのまとまりを開始する。
    {
        // 要素を配列の末尾へ追加する。
        result.push_back(Point(i));
        // 条件 (i == first) が成立すると、続く処理へ進む。
        if (i == first)
            // 現在の繰り返し、またはswitchの分岐から抜ける。
            break;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // std::reverseを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    std::reverse(result.begin(), result.end());
    // 計算した result を呼び出し元へ返す。
    return result;
    // ここまでで処理・データのまとまりを閉じる。
}
