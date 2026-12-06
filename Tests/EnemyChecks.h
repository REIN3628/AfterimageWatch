// 【このファイルの役割】自動検証。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../Enemy/EnemyController.h" から読み込む。
#include "../Enemy/EnemyController.h"
// このファイルで使用する宣言を "../Gameplay/RepairMission.h" から読み込む。
#include "../Gameplay/RepairMission.h"
// このファイルで使用する宣言を "../Player/PlayerController.h" から読み込む。
#include "../Player/PlayerController.h"
// このファイルで使用する宣言を "../World/Collision.h" から読み込む。
#include "../World/Collision.h"
// このファイルで使用する宣言を <stdexcept> から読み込む。
#include <stdexcept>
// --captureで実行。壁抜け、音への反応、発見・見失い・接触を機械的に確認する。
// ValidateEnemy関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
inline void ValidateEnemy(const Stage &stage, const Navigation &navigation)
// ここから処理・データのまとまりを開始する。
{
    // requireという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto require = [](bool ok, const char *text) {
        // 条件 (!ok) が成立すると、続く処理へ進む。
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error(text);
        // ここまでで処理・データのまとまりを閉じる。
    };
    // 始点と終点の間を遮る壁・家具があるか調べる。
    require(!ClearSight(stage, {15.75f, 1.65f, 15}, {6, 1.65f, 15}), "Enemy sight crossed a wall");
    // pathという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto path = navigation.Route({15.75f, 0, 30.75f}, {47.25f, 0, 44});
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(path.size() > 10, "Enemy route missing");
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (size_t i = 1; i < path.size(); ++i)
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int sample = 0; sample <= 10; ++sample)
        // ここから処理・データのまとまりを開始する。
        {
            // tという名前の作業用データを用意する。右辺の値を初期値として設定する。
            float t = sample / 10.0f;
            // その座標で人物が壁や家具に重ならず立てるかを調べる。
            require(stage.CanStand(
                        path[i - 1].x + (path[i].x - path[i - 1].x) * t,
                        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                        path[i - 1].z + (path[i].z - path[i - 1].z) * t),
                    // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                    "Enemy route crossed furniture");
            // ここまでで処理・データのまとまりを閉じる。
        }
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    EnemyController enemy;
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    enemy.Hear({15.75f, 0, 25}, TensionSettings::RepairNoiseRange);
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state == EnemyController::State::Investigate, "Repair noise ignored");
    // 修復音APIから調査状態までの連携。プレイヤーが遠くても音源へ向かう。
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // HearRepairを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    enemy.HearRepair(stage, {15.75f, 0, 28.75f});
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state == EnemyController::State::Patrol, "Single repair pulse caused investigation");
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int pulse = 0; pulse < 5; ++pulse)
    // ここから処理・データのまとまりを開始する。
    {
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int frame = 0; frame < 13; ++frame)
            // 経過時間を使って状態を1フレーム分進める。
            enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
        // HearRepairを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        enemy.HearRepair(stage, {15.75f, 0, 25});
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state == EnemyController::State::Investigate, "Repeated repair pulses ignored");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // enemy.positionを、右辺の値へ更新する。
    enemy.position = {15.75f, 0, 16};
    // enemy.yawを、右辺の値へ更新する。
    enemy.yaw = 0;
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 20; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {15.75f, 1.65f, 21}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state == EnemyController::State::Chase, "Visible player not detected");
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 30; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state == EnemyController::State::Search, "Lost player not searched");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {enemy.position.x, 1.65f, enemy.position.z}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.caught, "Contact did not end game");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(!enemy.caught, "Retry did not reset enemy");
    // 遠距離・視野の外・背後を、敵の位置と向きを固定して検証する。
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (const auto &player :
         // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
         std::array<DirectX::XMFLOAT3, 3>{{{15.75f, 1.65f, 29}, {17.75f, 1.65f, 18}, {15.75f, 1.65f, 14.5f}}})
    // ここから処理・データのまとまりを開始する。
    {
        // 状態を開始時の値へ戻す。
        enemy.Reset();
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int frame = 0; frame < 25; ++frame)
        // ここから処理・データのまとまりを開始する。
        {
            // enemy.positionを、右辺の値へ更新する。
            enemy.position = {15.75f, 0, 16};
            // enemy.yawを、右辺の値へ更新する。
            enemy.yaw = 0;
            // 経過時間を使って状態を1フレーム分進める。
            enemy.Update(stage, navigation, player, .05f);
            // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            require(enemy.state != EnemyController::State::Chase, "Detection range too wide");
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    enemy.Hear({15.75f, 0, 19}, TensionSettings::RepairNoiseRange);
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state == EnemyController::State::Patrol, "Distant repair noise detected");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // enemy.positionを、右辺の値へ更新する。
    enemy.position = {15.75f, 0, 16};
    // enemy.yawを、右辺の値へ更新する。
    enemy.yaw = 0;
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 10; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {15.75f, 1.65f, 21}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state != EnemyController::State::Chase, "Detection grace period missing");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::array<bool, 9> visited{};
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int frame = 0; frame < 40000; ++frame)
    // ここから処理・データのまとまりを開始する。
    {
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (size_t i = 0; i < visited.size(); ++i)
        // ここから処理・データのまとまりを開始する。
        {
            // pointという名前の作業用データを用意する。右辺の値を初期値として設定する。
            auto point = EnemyController::PatrolPoints[i];
            // X方向の座標または番号を用意する。右辺の値を初期値として設定する。
            float x = point.x - enemy.position.x, z = point.z - enemy.position.z;
            // 条件 (x * x + z * z < 1.0f) が成立すると、続く処理へ進む。
            if (x * x + z * z < 1.0f)
                // visited[i]を、右辺の値へ更新する。
                visited[i] = true;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 条件 (std::all_of(visited.begin(), visited.end(), [](bool v) { return v; })) が成立すると、続く処理へ進む。
        if (std::all_of(visited.begin(), visited.end(), [](bool v) { return v; }))
            // 現在の繰り返し、またはswitchの分岐から抜ける。
            break;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(std::all_of(visited.begin(), visited.end(), [](bool v) { return v; }),
            // std::to_stringを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            ("Patrol missing; at " + std::to_string(enemy.position.x) + "," +
             // std::to_stringを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
             std::to_string(enemy.position.z) + " visited " +
             // std::to_stringを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
             std::to_string(std::count(visited.begin(), visited.end(), true)))
                // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                .c_str());
    // 同じ入力でもダッシュの方が速く、斜め移動で速度が増えないことを確認。
    // walkという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto walk = stage.Spawn(), run = walk, diagonal = walk;
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 10; ++i)
    // ここから処理・データのまとまりを開始する。
    {
        // 入力方向を移動量に変換し、壁との衝突を調べながら移動する。
        PlayerController::MoveInput(stage, walk, 0, .05f, 1, 0, false);
        // 入力方向を移動量に変換し、壁との衝突を調べながら移動する。
        PlayerController::MoveInput(stage, run, 0, .05f, 1, 0, true);
        // 入力方向を移動量に変換し、壁との衝突を調べながら移動する。
        PlayerController::MoveInput(stage, diagonal, 0, .05f, 1, 1, false);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // startという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto start = stage.Spawn();
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(run.z - walk.z > 1.0f, "Sprint is not faster than walking");
    // X方向の座標または番号を用意する。右辺の値を初期値として設定する。
    float x = diagonal.x - start.x, z = diagonal.z - start.z;
    // 平方根を求め、二乗から長さを計算する。
    require(std::abs(std::sqrt(x * x + z * z) - (walk.z - start.z)) < .01f, "Diagonal speed changed");
    // 各部屋の音源まで実際に歩かせる。経路だけ正しくても曲がり角で停止する不具合を検出。
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (const auto &candidate : RepairMission::Candidates)
    // ここから処理・データのまとまりを開始する。
    {
        // 状態を開始時の値へ戻す。
        enemy.Reset();
        // goalという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto goal = candidate.position;
        // goal.yを、右辺の値へ更新する。
        goal.y = 0;
        // goal.zを、右辺の値だけ減らす。
        goal.z -= 1.5f;
        // 音源の位置を敵へ知らせ、調査する条件を判定する。
        enemy.Hear(goal, 100);
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int frame = 0; frame < 2400 && enemy.state != EnemyController::State::Search; ++frame)
        // ここから処理・データのまとまりを開始する。
        {
            // 経過時間を使って状態を1フレーム分進める。
            enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
            // その座標で人物が壁や家具に重ならず立てるかを調べる。
            require(stage.CanStand(enemy.position.x, enemy.position.z), "Enemy entered obstacle");
            // ここまでで処理・データのまとまりを閉じる。
        }
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(enemy.state == EnemyController::State::Search, "Enemy stuck on way to room");
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
}
