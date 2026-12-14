// 【このファイルの役割】勤務・異変・恐怖の進行。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../World/BuildingSystems.h"
#include "NightShift.h"
// 6種類の異変を再発させる。同時発生は1件まで。解決から再発まで待ち時間を置く。
struct Anomaly
{
    int kind = 0;
    float start = 0;
    // 位置を用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 position{};
    bool active = false, done = false, seen = false;
    size_t box = 0;
};
class AnomalySystem
{
    std::mt19937 randomGenerator;
    float nextAllowed = 30; // 解決後は全種類の発生を止め、帰室時間を確保。
  public:
    // 有効にする異変の種類数。0にすると新しい異変は発生しない。
    int enabledTypes = 6;
    // 一度に発生できる異変の数。すでに発生した異変は解決まで残る。
    int maxActive = 1;
    // 解決後、監視室へ戻るために確保する時間（秒）。
    float quietSeconds = 45;
    // 発生から恐怖が上がり始めるまでの猶予（秒）。
    float neglectSeconds = 60;
    std::array<Anomaly, 6> events{};
    void Build(Stage &stage, std::mt19937 &random)
    {
        randomGenerator.seed(random());
        nextAllowed = 30;
        const DirectX::XMFLOAT3 spots[] = {
            {6, 1, 19},
            {24, 1, 19},
            {8, 1, 32},
            {35, 1, 51},
            {53, 1, 21.5f},
            {47.25f, 1, 28.5f}};
        std::array<int, 6> order{0, 1, 2, 3, 4, 5};
        // 要素の順番をランダムに並べ替える。
        std::shuffle(order.begin(), order.end(), random);
        for (int i = 0; i < 6; ++i)
        {
            auto &e = events[i];
            e = {};
            e.kind = i;
            // 発生予定は勤務6分を基準に作り、勤務時間に合わせて縮める（3分なら半分）。
            e.start = (30.0f + i * 38 + static_cast<float>(random() % 11)) * (NightShift::Duration / 360.0f);
            e.position = spots[order[i]];
            e.box = stage.boxes.size();
            auto marker = e.position;
            auto size = DirectX::XMFLOAT3{.45f, .7f, .45f};
            if (i == 4)
            {
                marker.y = .025f;
                size = {.65f, .05f, .65f};
            }
            // 要素を配列の末尾へ追加する。
            stage.boxes.push_back({marker, size, {.1f, .25f, .25f}, .2f, false});
        }
    }
    int ActiveCount() const
    {
        int n = 0;
        for (const auto &e : events)
            if (e.active)
                // 番号や回数を1つ進める、または戻す。
                ++n;
        return n;
    }
    int Neglected(float time) const
    {
        int n = 0;
        for (auto &e : events)
            if (e.active && time - e.start > neglectSeconds)
                // 番号や回数を1つ進める、または戻す。
                ++n;
        return n;
    }
    bool PowerOut() const
    {
        return events[0].active;
    }
    bool CameraFault() const
    {
        return events[3].active;
    }
    bool Update(Stage &stage, NightShift &night, DirectX::XMFLOAT3 eye)
    {
        bool changed = false;
        for (auto &e : events)
        {
            if (night.elapsed < NightShift::Duration * 5 / 6 && e.kind < enabledTypes && !e.active && night.elapsed >= e.start && ActiveCount() < maxActive &&
                night.elapsed >= nextAllowed)
            {
                e.active = true;
                night.dutyFiled = false; // 新しい異変が起きたら対応後に再報告する
                e.start = night.elapsed;
                changed = true;
                stage.boxes[e.box].color = {.9f, .35f, .05f};
                stage.boxes[e.box].emission = 1;
            }
            if (e.active && !e.seen && BuildingSystems::Distance(eye, e.position) < 7 &&
                // 始点と終点の間を遮る壁・家具があるか調べる。
                ClearSight(stage, eye, e.position))
            {
                e.seen = true;
                // 恐怖度を増減し、0〜100に収める。
                night.AddFear(5);
            }
        }
        return changed;
    }
    int Focus(const Stage &stage, DirectX::XMFLOAT3 eye) const
    {
        for (int i = 0; i < 6; ++i)
            if (events[i].active && BuildingSystems::Distance(eye, events[i].position) < 2.2f &&
                // 始点と終点の間を遮る壁・家具があるか調べる。
                ClearSight(stage, eye, events[i].position))
                return i;
        return -1;
    }
    void Resolve(Stage &stage, NightShift &night, int index)
    {
        auto &e = events[index];
        e.active = false;
        e.done = false;
        e.seen = false;
        e.start = night.elapsed + (100 + static_cast<float>(randomGenerator() % 31)) * (NightShift::Duration / 360.0f);
        stage.boxes[e.box].color = {.1f, .7f, .3f};
        // 異変を解決済みにして回復と次回発生時刻を更新する。
        night.Resolve();
        nextAllowed = night.elapsed + quietSeconds;
    }
    const wchar_t *Name(int i) const
    {
        const wchar_t *names[] = {
            L"照明設備を点検して応急復旧", L"ドア異常を調査", L"動く物体を調査",
            L"監視映像の異常を復旧", L"不審な人影を調査", L"異音の発生場所を確認"};
        return names[events[i].kind];
    }
};
