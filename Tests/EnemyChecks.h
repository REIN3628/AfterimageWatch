// 【このファイルの役割】自動検証。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../Enemy/EnemyController.h"
#include "../Gameplay/RepairMission.h"
#include "../Player/PlayerController.h"
#include "../World/Collision.h"
#include <stdexcept>
// --captureで実行。壁抜け、音への反応、発見・見失い・接触を機械的に確認する。
inline void ValidateEnemy(const Stage &stage, const Navigation &navigation)
{
    auto require = [](bool ok, const char *text) {
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error(text);
    };
    // 始点と終点の間を遮る壁・家具があるか調べる。
    require(!ClearSight(stage, {15.75f, 1.65f, 15}, {6, 1.65f, 15}), "Enemy sight crossed a wall");
    auto path = navigation.Route({15.75f, 0, 30.75f}, {47.25f, 0, 44});
    require(path.size() > 10, "Enemy route missing");
    for (size_t i = 1; i < path.size(); ++i)
        for (int sample = 0; sample <= 10; ++sample)
        {
            float t = sample / 10.0f;
            // その座標で人物が壁や家具に重ならず立てるかを調べる。
            require(stage.CanStand(
                        path[i - 1].x + (path[i].x - path[i - 1].x) * t,
                        path[i - 1].z + (path[i].z - path[i - 1].z) * t),
                    "Enemy route crossed furniture");
        }
    EnemyController enemy;
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    enemy.Hear({15.75f, 0, 25}, TensionSettings::RepairNoiseRange);
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    require(enemy.state == EnemyController::State::Investigate, "Repair noise ignored");
    // 修復音APIから調査状態までの連携。プレイヤーが遠くても音源へ向かう。
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    enemy.HearRepair(stage, {15.75f, 0, 28.75f});
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    require(enemy.state == EnemyController::State::Patrol, "Single repair pulse caused investigation");
    for (int pulse = 0; pulse < 5; ++pulse)
    {
        for (int frame = 0; frame < 13; ++frame)
            // 経過時間を使って状態を1フレーム分進める。
            enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
        enemy.HearRepair(stage, {15.75f, 0, 25});
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    }
    require(enemy.state == EnemyController::State::Investigate, "Repeated repair pulses ignored");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    enemy.position = {15.75f, 0, 16};
    enemy.yaw = 0;
    for (int i = 0; i < 20; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {15.75f, 1.65f, 21}, .05f);
    require(enemy.state == EnemyController::State::Chase, "Visible player not detected");
    for (int i = 0; i < 30; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    require(enemy.state == EnemyController::State::Search, "Lost player not searched");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {enemy.position.x, 1.65f, enemy.position.z}, .05f);
    require(enemy.caught, "Contact did not end game");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    require(!enemy.caught, "Retry did not reset enemy");
    // 遠距離・視野の外・背後を、敵の位置と向きを固定して検証する。
    for (const auto &player :
         std::array<DirectX::XMFLOAT3, 3>{{{15.75f, 1.65f, 29}, {17.75f, 1.65f, 18}, {15.75f, 1.65f, 14.5f}}})
    {
        // 状態を開始時の値へ戻す。
        enemy.Reset();
        for (int frame = 0; frame < 25; ++frame)
        {
            enemy.position = {15.75f, 0, 16};
            enemy.yaw = 0;
            // 経過時間を使って状態を1フレーム分進める。
            enemy.Update(stage, navigation, player, .05f);
            require(enemy.state != EnemyController::State::Chase, "Detection range too wide");
        }
    }
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    enemy.Hear({15.75f, 0, 19}, TensionSettings::RepairNoiseRange);
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    require(enemy.state == EnemyController::State::Patrol, "Distant repair noise detected");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    enemy.position = {15.75f, 0, 16};
    enemy.yaw = 0;
    for (int i = 0; i < 10; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {15.75f, 1.65f, 21}, .05f);
    require(enemy.state != EnemyController::State::Chase, "Detection grace period missing");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    std::array<bool, 9> visited{};
    for (int frame = 0; frame < 40000; ++frame)
    {
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
        for (size_t i = 0; i < visited.size(); ++i)
        {
            auto point = EnemyController::PatrolPoints[i];
            float x = point.x - enemy.position.x, z = point.z - enemy.position.z;
            if (x * x + z * z < 1.0f)
                visited[i] = true;
        }
        if (std::all_of(visited.begin(), visited.end(), [](bool v) { return v; }))
            break;
    }
    require(std::all_of(visited.begin(), visited.end(), [](bool v) { return v; }),
            ("Patrol missing; at " + std::to_string(enemy.position.x) + "," +
             std::to_string(enemy.position.z) + " visited " +
             std::to_string(std::count(visited.begin(), visited.end(), true)))
                .c_str());
    // 同じ入力でもダッシュの方が速く、斜め移動で速度が増えないことを確認。
    auto walk = stage.Spawn(), run = walk, diagonal = walk;
    for (int i = 0; i < 10; ++i)
    {
        // 入力方向を移動量に変換し、壁との衝突を調べながら移動する。
        PlayerController::MoveInput(stage, walk, 0, .05f, 1, 0, false);
        // 入力方向を移動量に変換し、壁との衝突を調べながら移動する。
        PlayerController::MoveInput(stage, run, 0, .05f, 1, 0, true);
        // 入力方向を移動量に変換し、壁との衝突を調べながら移動する。
        PlayerController::MoveInput(stage, diagonal, 0, .05f, 1, 1, false);
    }
    auto start = stage.Spawn();
    require(run.z - walk.z > 1.0f, "Sprint is not faster than walking");
    float x = diagonal.x - start.x, z = diagonal.z - start.z;
    // 平方根を求め、二乗から長さを計算する。
    require(std::abs(std::sqrt(x * x + z * z) - (walk.z - start.z)) < .01f, "Diagonal speed changed");
    // 各部屋の音源まで実際に歩かせる。経路だけ正しくても曲がり角で停止する不具合を検出。
    for (const auto &candidate : RepairMission::Candidates)
    {
        // 状態を開始時の値へ戻す。
        enemy.Reset();
        auto goal = candidate.position;
        goal.y = 0;
        // goal.zを、右辺の値だけ減らす。
        goal.z -= 1.5f;
        // 音源の位置を敵へ知らせ、調査する条件を判定する。
        enemy.Hear(goal, 100);
        for (int frame = 0; frame < 2400 && enemy.state != EnemyController::State::Search; ++frame)
        {
            // 経過時間を使って状態を1フレーム分進める。
            enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
            // その座標で人物が壁や家具に重ならず立てるかを調べる。
            require(stage.CanStand(enemy.position.x, enemy.position.z), "Enemy entered obstacle");
        }
        require(enemy.state == EnemyController::State::Search, "Enemy stuck on way to room");
    }
}
