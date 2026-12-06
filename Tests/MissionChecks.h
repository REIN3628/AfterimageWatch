// 【このファイルの役割】自動検証。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../Gameplay/RepairMission.h" から読み込む。
#include "../Gameplay/RepairMission.h"
// このファイルで使用する宣言を "StageChecks.h" から読み込む。
#include "StageChecks.h"
// このファイルで使用する宣言を <set> から読み込む。
#include <set>
// このファイルで使用する宣言を <stdexcept> から読み込む。
#include <stdexcept>

// 固定の場所を仮定せず、抽選結果から操作位置を計算する回帰チェック。
// ValidateRepairMission関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
inline void ValidateRepairMission()
// ここから処理・データのまとまりを開始する。
{
    // requireという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto require = [](bool ok, const char *why) {
        // 条件 (!ok) が成立すると、続く処理へ進む。
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error(why);
        // ここまでで処理・データのまとまりを閉じる。
    };
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::set<int> seen;
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (std::uint32_t seed = 0; seed < 16; ++seed)
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        Stage stage;
        // missionを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        RepairMission mission(stage, seed);
        // boxCountという名前の作業用データを用意する。右辺の値を初期値として設定する。
        size_t boxCount = stage.boxes.size();
        // 前後方向の入力を用意する。後続の処理でこの値を利用する。
        const DirectX::XMFLOAT3 forward{0, 0, 1}, exit{15.75f, 1.5f, 35.7f};
        // approachという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto approach = [&](int index) {
            // pという名前の作業用データを用意する。右辺の値を初期値として設定する。
            auto p = stage.boxes[mission.terminals[index].body].position;
            // 計算した DirectX::XMFLOAT3{p.x, 1.5f, p.z - 1.5f} を呼び出し元へ返す。
            return DirectX::XMFLOAT3{p.x, 1.5f, p.z - 1.5f};
            // ここまでで処理・データのまとまりを閉じる。
        };
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        std::vector<DirectX::XMFLOAT3> approaches;
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int i = 0; i < 3; ++i)
        // ここから処理・データのまとまりを開始する。
        {
            // insertを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            seen.insert(mission.placements[i]);
            // 要素を配列の末尾へ追加する。
            approaches.push_back(approach(i));
            // その座標で人物が壁や家具に重ならず立てるかを調べる。
            require(stage.CanStand(approach(i).x, approach(i).z), "Terminal approach is blocked.");
            // ここまでで処理・データのまとまりを閉じる。
        }
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(std::set<int>(mission.placements.begin(), mission.placements.end()).size() == 3,
                // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                "Duplicate room selected.");
        // ValidateStageを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        ValidateStage(stage, approaches);
        // プレイヤーの視点位置を用意する。右辺の値を初期値として設定する。
        auto eye = approach(0);
        // 経過時間を使って状態を1フレーム分進める。
        mission.Update(stage, exit, forward, true, .05f);
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(!mission.escaped, "Exit opened before repair.");
        // 経過時間を使って状態を1フレーム分進める。
        mission.Update(stage, eye, forward, true, .05f);
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(mission.focused == 0 && mission.progress > 0, "Random terminal cannot be selected.");
        // 経過時間を使って状態を1フレーム分進める。
        mission.Update(stage, eye, forward, false, .05f);
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(mission.progress == 0, "Key release did not cancel partial repair.");
        // distantという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto distant = eye;
        // distant.zを、右辺の値だけ減らす。
        distant.z -= 4;
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int i = 0; i < 60; ++i)
            // 経過時間を使って状態を1フレーム分進める。
            mission.Update(stage, distant, forward, true, .05f);
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(mission.Completed() == 0, "Distant repair was permitted.");
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int i = 0; i < 60; ++i)
            // 経過時間を使って状態を1フレーム分進める。
            mission.Update(stage, eye, {0, 0, -1}, true, .05f);
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(mission.Completed() == 0, "Repair behind camera was permitted.");
        // 要素を配列の末尾へ追加する。
        stage.boxes.push_back({{eye.x, 1.5f, eye.z + .7f}, {1, 2, .1f}, {1, 1, 1}, 0, true});
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int i = 0; i < 60; ++i)
            // 経過時間を使って状態を1フレーム分進める。
            mission.Update(stage, eye, forward, true, .05f);
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(mission.Completed() == 0, "Repair through obstacle was permitted.");
        // pop_backを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        stage.boxes.pop_back();
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int terminal = 0; terminal < 3; ++terminal)
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (int i = 0; i < static_cast<int>(RepairMission::RepairSeconds / .05f) + 2; ++i)
                // 経過時間を使って状態を1フレーム分進める。
                mission.Update(stage, approach(terminal), forward, true, .05f);
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(mission.Completed() == 3, "Three repairs did not complete.");
        // 経過時間を使って状態を1フレーム分進める。
        mission.Update(stage, exit, forward, true, .05f);
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(mission.escaped, "Repaired exit did not finish mission.");
        // oldという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto old = mission.placements;
        // 状態を開始時の値へ戻す。
        mission.Reset(stage);
        // nextという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto next = mission.placements;
        // std::sortを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        std::sort(old.begin(), old.end());
        // std::sortを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        std::sort(next.begin(), next.end());
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(old != next, "Restart repeated same three rooms.");
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(stage.boxes.size() == boxCount, "Restart duplicated terminal geometry.");
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(!mission.escaped && mission.Completed() == 0 && mission.progress == 0 &&
                    // mission.focusedを、右辺の値へ更新する。
                    mission.focused == -1,
                // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                "Restart did not clear mission.");
        // 同じseedなら同じ抽選。原因調査の際に再現できることを保証する。
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        Stage repeatStage;
        // repeatを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        RepairMission repeat(repeatStage, seed);
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        Stage secondStage;
        // secondを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        RepairMission second(secondStage, seed);
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(repeat.placements == second.placements, "Seed is not reproducible.");
        // ここまでで処理・データのまとまりを閉じる。
    }
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(seen.size() == RepairMission::Candidates.size(), "Not all candidate rooms were exercised.");
    // ここまでで処理・データのまとまりを閉じる。
}
