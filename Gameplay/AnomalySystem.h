// 【このファイルの役割】勤務・異変・恐怖の進行。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../World/BuildingSystems.h" から読み込む。
#include "../World/BuildingSystems.h"
// このファイルで使用する宣言を "NightShift.h" から読み込む。
#include "NightShift.h"
// 6種類の異変を再発させる。同時発生は1件まで。解決から再発まで待ち時間を置く。
// 関連する値や処理、状態の名前をひとつの型として定義する。
struct Anomaly
// ここから処理・データのまとまりを開始する。
{
    // kindという名前の作業用データを用意する。右辺の値を初期値として設定する。
    int kind = 0;
    // startという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float start = 0;
    // 位置を用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 position{};
    // activeという名前の作業用データを用意する。右辺の値を初期値として設定する。
    bool active = false, done = false, seen = false;
    // boxという名前の作業用データを用意する。右辺の値を初期値として設定する。
    size_t box = 0;
    // ここまでで処理・データのまとまりを閉じる。
};
// 関連する値や処理、状態の名前をひとつの型として定義する。
class AnomalySystem
// ここから処理・データのまとまりを開始する。
{
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::mt19937 randomGenerator;
    // nextAllowedという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float nextAllowed = 30; // 解決後は全種類の発生を止め、帰室時間を確保。
    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // 有効にする異変の種類数。0にすると新しい異変は発生しない。
    // 有効な異変の種類数を用意する。右辺の値を初期値として設定する。
    int enabledTypes = 6;
    // 一度に発生できる異変の数。すでに発生した異変は解決まで残る。
    // 同時発生数の上限を用意する。右辺の値を初期値として設定する。
    int maxActive = 1;
    // 解決後、監視室へ戻るために確保する時間（秒）。
    // 解決後に休める秒数を用意する。右辺の値を初期値として設定する。
    float quietSeconds = 45;
    // 発生から恐怖が上がり始めるまでの猶予（秒）。
    // 放置の猶予秒数を用意する。右辺の値を初期値として設定する。
    float neglectSeconds = 60;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::array<Anomaly, 6> events{};
    // Build関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Build(Stage &stage, std::mt19937 &random)
    // ここから処理・データのまとまりを開始する。
    {
        // seedを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        randomGenerator.seed(random());
        // nextAllowedを、右辺の値へ更新する。
        nextAllowed = 30;
        // spotsという名前の作業用データを用意する。右辺の値を初期値として設定する。
        const DirectX::XMFLOAT3 spots[] = {
            {6, 1, 19},
            {24, 1, 19},
            {8, 1, 32},
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {35, 1, 51},
            {53, 1, 21.5f},
            {15, 1, 7.8f}};
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        std::array<int, 6> order{0, 1, 2, 3, 4, 5};
        // 要素の順番をランダムに並べ替える。
        std::shuffle(order.begin(), order.end(), random);
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int i = 0; i < 6; ++i)
        // ここから処理・データのまとまりを開始する。
        {
            // eという名前の作業用データを用意する。右辺の値を初期値として設定する。
            auto &e = events[i];
            // eを、右辺の値へ更新する。
            e = {};
            // e.kindを、右辺の値へ更新する。
            e.kind = i;
            // e.startを、右辺の値へ更新する。
            e.start = 30.0f + i * 38 + static_cast<float>(random() % 11);
            // e.positionを、右辺の値へ更新する。
            e.position = spots[order[i]];
            // e.boxを、右辺の値へ更新する。
            e.box = stage.boxes.size();
            // markerという名前の作業用データを用意する。右辺の値を初期値として設定する。
            auto marker = e.position;
            // 大きさを用意する。右辺の値を初期値として設定する。
            auto size = DirectX::XMFLOAT3{.45f, .7f, .45f};
            // 条件 (i == 4) が成立すると、続く処理へ進む。
            if (i == 4)
            // ここから処理・データのまとまりを開始する。
            {
                // marker.yを、右辺の値へ更新する。
                marker.y = .025f;
                // 大きさを、右辺の値へ更新する。
                size = {.65f, .05f, .65f};
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 要素を配列の末尾へ追加する。
            stage.boxes.push_back({marker, size, {.1f, .25f, .25f}, .2f, false});
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ActiveCount関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    int ActiveCount() const
    // ここから処理・データのまとまりを開始する。
    {
        // nという名前の作業用データを用意する。右辺の値を初期値として設定する。
        int n = 0;
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (const auto &e : events)
            // 条件 (e.active) が成立すると、続く処理へ進む。
            if (e.active)
                // 番号や回数を1つ進める、または戻す。
                ++n;
        // 計算した n を呼び出し元へ返す。
        return n;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Neglected関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    int Neglected(float time) const
    // ここから処理・データのまとまりを開始する。
    {
        // nという名前の作業用データを用意する。右辺の値を初期値として設定する。
        int n = 0;
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (auto &e : events)
            // 条件 (e.active && time - e.start > neglectSeconds) が成立すると、続く処理へ進む。
            if (e.active && time - e.start > neglectSeconds)
                // 番号や回数を1つ進める、または戻す。
                ++n;
        // 計算した n を呼び出し元へ返す。
        return n;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // PowerOut関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool PowerOut() const
    // ここから処理・データのまとまりを開始する。
    {
        // 計算した events[0].active を呼び出し元へ返す。
        return events[0].active;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // CameraFault関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool CameraFault() const
    // ここから処理・データのまとまりを開始する。
    {
        // 計算した events[3].active を呼び出し元へ返す。
        return events[3].active;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Update関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool Update(Stage &stage, NightShift &night, DirectX::XMFLOAT3 eye)
    // ここから処理・データのまとまりを開始する。
    {
        // changedという名前の作業用データを用意する。右辺の値を初期値として設定する。
        bool changed = false;
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (auto &e : events)
        // ここから処理・データのまとまりを開始する。
        {
            // 条件 (e.kind < enabledTypes && !e.active && night.elapsed >= e.start && ActiveCount() < maxActive && が成立すると、続く処理へ進む。
            if (e.kind < enabledTypes && !e.active && night.elapsed >= e.start && ActiveCount() < maxActive &&
                // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                night.elapsed >= nextAllowed)
            // ここから処理・データのまとまりを開始する。
            {
                // e.activeを、右辺の値へ更新する。
                e.active = true;
                // e.startを、右辺の値へ更新する。
                e.start = night.elapsed;
                // changedを、右辺の値へ更新する。
                changed = true;
                // stage.boxes[e.box].colorを、右辺の値へ更新する。
                stage.boxes[e.box].color = {.9f, .35f, .05f};
                // stage.boxes[e.box].emissionを、右辺の値へ更新する。
                stage.boxes[e.box].emission = 1;
                // ここまでで処理・データのまとまりを閉じる。
            }
            // 条件 (e.active && !e.seen && BuildingSystems::Distance(eye, e.position) < 7 && が成立すると、続く処理へ進む。
            if (e.active && !e.seen && BuildingSystems::Distance(eye, e.position) < 7 &&
                // 始点と終点の間を遮る壁・家具があるか調べる。
                ClearSight(stage, eye, e.position))
            // ここから処理・データのまとまりを開始する。
            {
                // e.seenを、右辺の値へ更新する。
                e.seen = true;
                // 恐怖度を増減し、0〜100に収める。
                night.AddFear(5);
                // ここまでで処理・データのまとまりを閉じる。
            }
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 計算した changed を呼び出し元へ返す。
        return changed;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Focus関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    int Focus(const Stage &stage, DirectX::XMFLOAT3 eye) const
    // ここから処理・データのまとまりを開始する。
    {
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int i = 0; i < 6; ++i)
            // 条件 (events[i].active && BuildingSystems::Distance(eye, events[i].position) < 2.2f && が成立すると、続く処理へ進む。
            if (events[i].active && BuildingSystems::Distance(eye, events[i].position) < 2.2f &&
                // 始点と終点の間を遮る壁・家具があるか調べる。
                ClearSight(stage, eye, events[i].position))
                // 計算した i を呼び出し元へ返す。
                return i;
        // 計算した -1 を呼び出し元へ返す。
        return -1;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Resolve関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Resolve(Stage &stage, NightShift &night, int index)
    // ここから処理・データのまとまりを開始する。
    {
        // eという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto &e = events[index];
        // e.activeを、右辺の値へ更新する。
        e.active = false;
        // e.doneを、右辺の値へ更新する。
        e.done = false;
        // e.seenを、右辺の値へ更新する。
        e.seen = false;
        // e.startを、右辺の値へ更新する。
        e.start = night.elapsed + 100 + static_cast<float>(randomGenerator() % 31);
        // stage.boxes[e.box].colorを、右辺の値へ更新する。
        stage.boxes[e.box].color = {.1f, .7f, .3f};
        // 異変を解決済みにして回復と次回発生時刻を更新する。
        night.Resolve();
        // nextAllowedを、右辺の値へ更新する。
        nextAllowed = night.elapsed + quietSeconds;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Nameを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    const wchar_t *Name(int i) const
    // ここから処理・データのまとまりを開始する。
    {
        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
        const wchar_t *names[] = {
            L"照明系統の異常を復旧", L"ドア異常を調査", L"動く物体を調査",
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            L"監視映像の異常を復旧", L"不審な人影を調査", L"警備室の異音を調査"};
        // 計算した names[events[i].kind] を呼び出し元へ返す。
        return names[events[i].kind];
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
};
