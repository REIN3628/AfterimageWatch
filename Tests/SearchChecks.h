// 【このファイルの役割】自動検証。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../Enemy/EnemyController.h" から読み込む。
#include "../Enemy/EnemyController.h"
// このファイルで使用する宣言を <stdexcept> から読み込む。
#include <stdexcept>
// ValidateSearch関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
inline void ValidateSearch(const Stage &stage, const Navigation &navigation)
// ここから処理・データのまとまりを開始する。
{
    // requireという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto require = [](bool ok, const char *message) {
        // 条件 (!ok) が成立すると、続く処理へ進む。
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error(message);
        // ここまでで処理・データのまとまりを閉じる。
    };
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    EnemyController enemy;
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
    require(enemy.state == EnemyController::State::Chase, "Search setup failed to acquire player");
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 30; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state == EnemyController::State::Search, "Lost player did not start search");
    // otherという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto other = enemy; // 同じ記憶で、見えないプレイヤーの位置だけを変えて比較する。
    // furthestという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float furthest = 0;
    // returnedという名前の作業用データを用意する。右辺の値を初期値として設定する。
    bool returned = false;
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 400; ++i)
    // ここから処理・データのまとまりを開始する。
    {
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
        // 経過時間を使って状態を1フレーム分進める。
        other.Update(stage, navigation, {-200, 1.65f, -200}, .05f);
        // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        require(SearchBehavior::Distance(enemy.position, other.position) < .0001f,
                // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                "Search tracked hidden player");
        // その座標で人物が壁や家具に重ならず立てるかを調べる。
        require(stage.CanStand(enemy.position.x, enemy.position.z), "Search entered obstacle");
        // 条件 (enemy.position.z > 21) が成立すると、続く処理へ進む。
        if (enemy.position.z > 21)
            // 2つの値の大きい方を選ぶ。
            furthest = std::max(furthest, enemy.position.z - 21);
        // 条件 (enemy.state == EnemyController::State::Patrol) が成立すると、続く処理へ進む。
        if (enemy.state == EnemyController::State::Patrol)
        // ここから処理・データのまとまりを開始する。
        {
            // returnedを、右辺の値へ更新する。
            returned = true;
            // 現在の繰り返し、またはswitchの分岐から抜ける。
            break;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(furthest > .9f, "Enemy did not investigate around last seen position");
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(returned, "Search never returned to patrol");
    // 到達不能でもタイムアウトで終了する。位置を動かさず計画だけ進める。
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    SearchBehavior plan;
    // 今回の処理や画面の開始準備をする。
    plan.Begin(navigation, {15.75f, 0, 16}, {15.75f, 0, 21}, 0);
    // actionという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto action = SearchBehavior::Action::Move;
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 400; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        action = plan.Update({-100, 0, -100}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(action == SearchBehavior::Action::Finished, "Blocked search did not expire");
    // 捜索中でも新しい足音に反応する。
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    enemy.Hear({15.75f, 0, 30.75f}, 100);
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state == EnemyController::State::Search, "Sound search did not start");
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    enemy.Hear({15.75f, 0, 25}, 100);
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state == EnemyController::State::Investigate, "Search ignored new sound");
    // 探索からも視認時は既存の猶予時間後に追跡できる。
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // enemy.positionを、右辺の値へ更新する。
    enemy.position = {15.75f, 0, 16};
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    enemy.Hear(enemy.position, 100);
    // 経過時間を使って状態を1フレーム分進める。
    enemy.Update(stage, navigation, {-100, 1.65f, -100}, .05f);
    // enemy.yawを、右辺の値へ更新する。
    enemy.yaw = 0;
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 20; ++i)
        // 経過時間を使って状態を1フレーム分進める。
        enemy.Update(stage, navigation, {15.75f, 1.65f, 21}, .05f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state == EnemyController::State::Chase, "Search failed to reacquire player");
    // 状態を開始時の値へ戻す。
    enemy.Reset();
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(enemy.state == EnemyController::State::Patrol, "Search reset failed");
    // ここまでで処理・データのまとまりを閉じる。
}
