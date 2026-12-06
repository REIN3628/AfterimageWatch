// 【このファイルの役割】自動検証。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../Enemy/EnemyController.h"
#include <stdexcept>
inline void ValidateSearch(const Stage &stage, const Navigation &navigation)
{
    auto require = [](bool ok, const char *message) {
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error(message);
    };
    EnemyController enemy;
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    enemy.position = {15.75f, 0, 16};
    enemy.yaw = 0;
    for (int i = 0; i < 20; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {15.75f, 1.65f, 21}, .05f);
    require(enemy.state == EnemyController::State::Chase, "Search setup failed to acquire player");
    for (int i = 0; i < 30; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    require(enemy.state == EnemyController::State::Search, "Lost player did not start search");
    auto other = enemy; // 同じ記憶で、見えないプレイヤーの位置だけを変えて比較する。
    float furthest = 0;
    bool returned = false;
    for (int i = 0; i < 400; ++i)
    {
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
        // 経過時間を使って状態を1フレーム分進める。
        other.Update(stage, navigation, {-200, 1.65f, -200}, .05f);
        require(SearchBehavior::Distance(enemy.position, other.position) < .0001f,
                "Search tracked hidden player");
        // その座標で人物が壁や家具に重ならず立てるかを調べる。
        require(stage.CanStand(enemy.position.x, enemy.position.z), "Search entered obstacle");
        if (enemy.position.z > 21)
            furthest = std::max(furthest, enemy.position.z - 21);
        if (enemy.state == EnemyController::State::Patrol)
        {
            returned = true;
            break;
        }
    }
    require(furthest > .9f, "Enemy did not investigate around last seen position");
    require(returned, "Search never returned to patrol");
    // 到達不能でもタイムアウトで終了する。位置を動かさず計画だけ進める。
    SearchBehavior plan;
    // 今回の処理や画面の開始準備をする。
    plan.Begin(navigation, {15.75f, 0, 16}, {15.75f, 0, 21}, 0);
    auto action = SearchBehavior::Action::Move;
    for (int i = 0; i < 400; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        action = plan.Update({-100, 0, -100}, .05f);
    require(action == SearchBehavior::Action::Finished, "Blocked search did not expire");
    // 捜索中でも新しい足音に反応する。
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    enemy.Hear({15.75f, 0, 30.75f}, 100);
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    require(enemy.state == EnemyController::State::Search, "Sound search did not start");
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    enemy.Hear({15.75f, 0, 25}, 100);
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    require(enemy.state == EnemyController::State::Investigate, "Search ignored new sound");
    // 探索からも視認時は既存の猶予時間後に追跡できる。
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    enemy.position = {15.75f, 0, 16};
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    enemy.Hear(enemy.position, 100);
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    enemy.yaw = 0;
    for (int i = 0; i < 20; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {15.75f, 1.65f, 21}, .05f);
    require(enemy.state == EnemyController::State::Chase, "Search failed to reacquire player");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    require(enemy.state == EnemyController::State::Patrol, "Search reset failed");
}
