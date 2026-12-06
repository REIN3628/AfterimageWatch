// 【このファイルの役割】自動検証。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../Gameplay/RepairMission.h"
#include "StageChecks.h"
#include <set>
#include <stdexcept>

// 固定の場所を仮定せず、抽選結果から操作位置を計算する回帰チェック。
inline void ValidateRepairMission()
{
    auto require = [](bool ok, const char *why) {
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error(why);
    };
    std::set<int> seen;
    for (std::uint32_t seed = 0; seed < 16; ++seed)
    {
        Stage stage;
        RepairMission mission(stage, seed);
        size_t boxCount = stage.boxes.size();
        // 前後方向の入力を用意する。後続の処理でこの値を利用する。
        const DirectX::XMFLOAT3 forward{0, 0, 1}, exit{15.75f, 1.5f, 35.7f};
        auto approach = [&](int index) {
            auto p = stage.boxes[mission.terminals[index].body].position;
            return DirectX::XMFLOAT3{p.x, 1.5f, p.z - 1.5f};
        };
        std::vector<DirectX::XMFLOAT3> approaches;
        for (int i = 0; i < 3; ++i)
        {
            seen.insert(mission.placements[i]);
            // 要素を配列の末尾へ追加する。
            approaches.push_back(approach(i));
            // その座標で人物が壁や家具に重ならず立てるかを調べる。
            require(stage.CanStand(approach(i).x, approach(i).z), "Terminal approach is blocked.");
        }
        require(std::set<int>(mission.placements.begin(), mission.placements.end()).size() == 3,
                "Duplicate room selected.");
        ValidateStage(stage, approaches);
        auto eye = approach(0);
        // 経過時間を使って状態を1フレーム分進める。
        mission.Update(stage, exit, forward, true, .05f);
        require(!mission.escaped, "Exit opened before repair.");
        // 経過時間を使って状態を1フレーム分進める。
        mission.Update(stage, eye, forward, true, .05f);
        require(mission.focused == 0 && mission.progress > 0, "Random terminal cannot be selected.");
        // 経過時間を使って状態を1フレーム分進める。
        mission.Update(stage, eye, forward, false, .05f);
        require(mission.progress == 0, "Key release did not cancel partial repair.");
        auto distant = eye;
        // distant.zを、右辺の値だけ減らす。
        distant.z -= 4;
        for (int i = 0; i < 60; ++i)
            // 経過時間を使って状態を1フレーム分進める。
            mission.Update(stage, distant, forward, true, .05f);
        require(mission.Completed() == 0, "Distant repair was permitted.");
        for (int i = 0; i < 60; ++i)
            // 経過時間を使って状態を1フレーム分進める。
            mission.Update(stage, eye, {0, 0, -1}, true, .05f);
        require(mission.Completed() == 0, "Repair behind camera was permitted.");
        // 要素を配列の末尾へ追加する。
        stage.boxes.push_back({{eye.x, 1.5f, eye.z + .7f}, {1, 2, .1f}, {1, 1, 1}, 0, true});
        for (int i = 0; i < 60; ++i)
            // 経過時間を使って状態を1フレーム分進める。
            mission.Update(stage, eye, forward, true, .05f);
        require(mission.Completed() == 0, "Repair through obstacle was permitted.");
        stage.boxes.pop_back();
        for (int terminal = 0; terminal < 3; ++terminal)
            for (int i = 0; i < static_cast<int>(RepairMission::RepairSeconds / .05f) + 2; ++i)
                // 経過時間を使って状態を1フレーム分進める。
                mission.Update(stage, approach(terminal), forward, true, .05f);
        require(mission.Completed() == 3, "Three repairs did not complete.");
        // 経過時間を使って状態を1フレーム分進める。
        mission.Update(stage, exit, forward, true, .05f);
        require(mission.escaped, "Repaired exit did not finish mission.");
        auto old = mission.placements;
        // 状態を開始時の値へ戻す。
        mission.Reset(stage);
        auto next = mission.placements;
        std::sort(old.begin(), old.end());
        std::sort(next.begin(), next.end());
        require(old != next, "Restart repeated same three rooms.");
        require(stage.boxes.size() == boxCount, "Restart duplicated terminal geometry.");
        require(!mission.escaped && mission.Completed() == 0 && mission.progress == 0 &&
                    mission.focused == -1,
                "Restart did not clear mission.");
        // 同じseedなら同じ抽選。原因調査の際に再現できることを保証する。
        Stage repeatStage;
        RepairMission repeat(repeatStage, seed);
        Stage secondStage;
        RepairMission second(secondStage, seed);
        require(repeat.placements == second.placements, "Seed is not reproducible.");
    }
    require(seen.size() == RepairMission::Candidates.size(), "Not all candidate rooms were exercised.");
}
