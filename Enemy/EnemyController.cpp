// 【このファイルの役割】敵の知覚・探索・経路。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// このファイルで使用する宣言を "EnemyController.h" から読み込む。
#include "EnemyController.h"
// このファイルで使用する宣言を "../Gameplay/TensionSettings.h" から読み込む。
#include "../Gameplay/TensionSettings.h"
// このファイルで使用する宣言を "../World/Collision.h" から読み込む。
#include "../World/Collision.h"
// 型や名前を短く記述できるようにする。
using namespace TensionSettings;
// この範囲の名前をまとめ、他の機能と名前が衝突するのを防ぐ。
namespace
// ここから処理・データのまとまりを開始する。
{
// Distance関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
float Distance(DirectX::XMFLOAT3 a, DirectX::XMFLOAT3 b)
// ここから処理・データのまとまりを開始する。
{
    // X方向の座標または番号を用意する。右辺の値を初期値として設定する。
    float x = a.x - b.x, z = a.z - b.z;
    // 平方根を求め、二乗から長さを計算する。
    return std::sqrt(x * x + z * z);
    // ここまでで処理・データのまとまりを閉じる。
}
// 直前のまとまりを閉じ、続く宣言や処理につなげる。
} // namespace
// EnemyController::Reset関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void EnemyController::Reset()
// ここから処理・データのまとまりを開始する。
{
    // 位置を、右辺の値へ更新する。
    position = {15.75f, 0, 30.75f};
    // 左右の向き（ラジアン）を、右辺の値へ更新する。
    yaw = 3.14159f;
    // stateを、右辺の値へ更新する。
    state = State::Patrol;
    // 捕まった状態を、右辺の値へ更新する。
    caught = false;
    // footstepを、右辺の値へ更新する。
    footstep = false;
    // alertを、右辺の値へ更新する。
    alert = false;
    // 状態を開始時の値へ戻す。
    repairHearing.Reset();
    // 状態を開始時の値へ戻す。
    search.Reset();
    // 配列の要素をすべて取り除く。
    route.clear();
    // 次に進む経路上の番号を、右辺の値へ更新する。
    waypoint = 0;
    // routeTimerを、右辺の値へ更新する。
    routeTimer = lostTimer = detectTimer = stepDistance = 0;
    // noiseを、右辺の値へ更新する。
    noise = false;
    // patrolCursorを、右辺の値へ更新する。
    patrolCursor = patrolOrder.size();
    // previousPatrolを、右辺の値へ更新する。
    previousPatrol = patrolOrder.size();
    // ChoosePatrolを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    ChoosePatrol();
    // ここまでで処理・データのまとまりを閉じる。
}
// EnemyController::BeginSearch関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void EnemyController::BeginSearch(const Navigation &navigation)
// ここから処理・データのまとまりを開始する。
{
    // stateを、右辺の値へ更新する。
    state = State::Search;
    // 今回の処理や画面の開始準備をする。
    search.Begin(navigation, position, remembered, yaw);
    // routeTimerを、右辺の値へ更新する。
    routeTimer = 0;
    // ここまでで処理・データのまとまりを閉じる。
}
// EnemyController::ChoosePatrol関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void EnemyController::ChoosePatrol()
// ここから処理・データのまとまりを開始する。
{
    // 全部屋を並べ替えて順番に巡る。単純乱数の偏りで訪れない部屋が出るのを防ぐ。
    // 条件 (patrolCursor >= patrolOrder.size()) が成立すると、続く処理へ進む。
    if (patrolCursor >= patrolOrder.size())
    // ここから処理・データのまとまりを開始する。
    {
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (size_t i = 0; i < patrolOrder.size(); ++i)
            // patrolOrder[i]を、右辺の値へ更新する。
            patrolOrder[i] = i;
        // 要素の順番をランダムに並べ替える。
        std::shuffle(patrolOrder.begin(), patrolOrder.end(), random);
        // 条件 (patrolOrder.front() == previousPatrol) が成立すると、続く処理へ進む。
        if (patrolOrder.front() == previousPatrol)
            // std::swapを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            std::swap(patrolOrder[0], patrolOrder[1]);
        // patrolCursorを、右辺の値へ更新する。
        patrolCursor = 0;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // previousPatrolを、右辺の値へ更新する。
    previousPatrol = patrolOrder[patrolCursor++];
    // 最後に把握した目的地を、右辺の値へ更新する。
    remembered = PatrolPoints[previousPatrol];
    // routeTimerを、右辺の値へ更新する。
    routeTimer = 0;
    // ここまでで処理・データのまとまりを閉じる。
}
// EnemyController::Hear関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void EnemyController::Hear(DirectX::XMFLOAT3 source, float strength)
// ここから処理・データのまとまりを開始する。
{
    // 条件 (state != State::Chase && Distance(position, source) < strength) が成立すると、続く処理へ進む。
    if (state != State::Chase && Distance(position, source) < strength)
    // ここから処理・データのまとまりを開始する。
    {
        // noiseを、右辺の値へ更新する。
        noise = true;
        // noisePositionを、右辺の値へ更新する。
        noisePosition = source;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
}
// EnemyController::HearRepair関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void EnemyController::HearRepair(const Stage &stage, DirectX::XMFLOAT3 source)
// ここから処理・データのまとまりを開始する。
{
    // 条件 (caught || state == State::Chase) が成立すると、続く処理へ進む。
    if (caught || state == State::Chase)
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // 始点と終点の間を遮る壁・家具があるか調べる。
    const bool behindWall = !ClearSight(stage, {position.x, 1.65f, position.z}, {source.x, 1.65f, source.z});
    // 条件 (repairHearing.Hear(source, Distance(position, source), behindWall)) が成立すると、続く処理へ進む。
    if (repairHearing.Hear(source, Distance(position, source), behindWall))
    // ここから処理・データのまとまりを開始する。
    {
        // noiseを、右辺の値へ更新する。
        noise = true;
        // noisePositionを、右辺の値へ更新する。
        noisePosition = source; // 聞いた時点の位置。移動後のプレイヤーを自動追尾しない。
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
}
// EnemyController::Update関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void EnemyController::Update(const Stage &stage, const Navigation &navigation, DirectX::XMFLOAT3 player,
                             // 今回進める時間（秒）を用意する。後続の処理でこの値を利用する。
                             float seconds)
// ここから処理・データのまとまりを開始する。
{
    // footstepを、右辺の値へ更新する。
    footstep = false;
    // alertを、右辺の値へ更新する。
    alert = false;
    // 条件 (caught) が成立すると、続く処理へ進む。
    if (caught)
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // 値を指定した最小値から最大値の範囲へ収める。
    seconds = std::clamp(seconds, 0.0f, .05f);
    // 経過時間を使って状態を1フレーム分進める。
    repairHearing.Update(seconds);
    // 対象までの距離を用意する。右辺の値を初期値として設定する。
    float distance = Distance(position, player);
    // enemyEyeという名前の作業用データを用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 enemyEye{position.x, 1.65f, position.z};
    // 角度から正弦を求め、向きを移動方向へ変換する。
    float dot = (std::sin(yaw) * (player.x - position.x) + std::cos(yaw) * (player.z - position.z)) /
                // 2つの値の大きい方を選ぶ。
                std::max(distance, .001f);
    // dotは正面との向きの一致度。近距離以外は背後のプレイヤーを検知しない。
    // ClearSightで壁・背の高い家具による遮蔽も調べる。
    // 見えているかの判定を用意する。右辺の値を初期値として設定する。
    bool visible = distance < SightDistance &&
                   // 角度から余弦を求め、向きを移動方向へ変換する。
                   (dot > std::cos(DirectX::XMConvertToRadians(SightAngleDegrees * .5f)) ||
                    // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                    distance < CloseNoticeDistance) &&
                   // 始点と終点の間を遮る壁・家具があるか調べる。
                   ClearSight(stage, enemyEye, player);
    // detectTimerを、右辺の値へ更新する。
    detectTimer = visible ? detectTimer + seconds : 0;
    // 条件 (visible && (state == State::Chase || detectTimer > NoticeSeconds)) が成立すると、続く処理へ進む。
    if (visible && (state == State::Chase || detectTimer > NoticeSeconds))
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (state != State::Chase) が成立すると、続く処理へ進む。
        if (state != State::Chase)
        // ここから処理・データのまとまりを開始する。
        {
            // alertを、右辺の値へ更新する。
            alert = true;
            // routeTimerを、右辺の値へ更新する。
            routeTimer = 0;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 現在位置を記憶するのは見えている間だけ。見失った後はこの値を更新しない。
        // 状態を開始時の値へ戻す。
        repairHearing.Reset(); // 見つけた後は視覚による追跡を優先。
        // stateを、右辺の値へ更新する。
        state = State::Chase;
        // 最後に把握した目的地を、右辺の値へ更新する。
        remembered = player;
        // remembered.yを、右辺の値へ更新する。
        remembered.y = 0;
        // lostTimerを、右辺の値へ更新する。
        lostTimer = 0;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 前の条件が不成立の場合に、次の条件を確認する。
    else if (state == State::Chase)
    // ここから処理・データのまとまりを開始する。
    {
        // lostTimerを、右辺の値だけ増やす。
        lostTimer += seconds;
        // 条件 (lostTimer > LoseSightSeconds) が成立すると、続く処理へ進む。
        if (lostTimer > LoseSightSeconds)
        // ここから処理・データのまとまりを開始する。
        {
            // BeginSearchを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            BeginSearch(navigation);
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 条件 (noise && state != State::Chase) が成立すると、続く処理へ進む。
    if (noise && state != State::Chase)
    // ここから処理・データのまとまりを開始する。
    {
        // 同じ場所の修復音が続いても、経路を毎回最初から作り直さない。
        // 調査中に別の場所の音を聞いた場合だけ、目的地を切り替える。
        // 条件 (state != State::Investigate || Distance(remembered, noisePosition) > 1.0f) が成立すると、続く処理へ進む。
        if (state != State::Investigate || Distance(remembered, noisePosition) > 1.0f)
        // ここから処理・データのまとまりを開始する。
        {
            // stateを、右辺の値へ更新する。
            state = State::Investigate;
            // 最後に把握した目的地を、右辺の値へ更新する。
            remembered = noisePosition;
            // remembered.yを、右辺の値へ更新する。
            remembered.y = 0;
            // routeTimerを、右辺の値へ更新する。
            routeTimer = 0;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // noiseを、右辺の値へ更新する。
    noise = false;
    // 接触にも視線判定が必要。薄い壁の向こうで距離だけ近いときは捕まえない。
    // 条件 (distance < CatchDistance && ClearSight(stage, enemyEye, player)) が成立すると、続く処理へ進む。
    if (distance < CatchDistance && ClearSight(stage, enemyEye, player))
    // ここから処理・データのまとまりを開始する。
    {
        // 捕まった状態を、右辺の値へ更新する。
        caught = true;
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 視界に入った瞬間は確認のため立ち止まる。巡回方向へ回って見落とすのを防ぐ。
    // 条件 (visible && state != State::Chase) が成立すると、続く処理へ進む。
    if (visible && state != State::Chase)
    // ここから処理・データのまとまりを開始する。
    {
        // XとZの差から対象へ向く角度を求める。
        yaw = std::atan2(player.x - position.x, player.z - position.z);
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 条件 (state == State::Search) が成立すると、続く処理へ進む。
    if (state == State::Search)
    // ここから処理・データのまとまりを開始する。
    {
        // 経過時間を使って状態を1フレーム分進める。
        const auto action = search.Update(position, seconds);
        // 条件 (action == SearchBehavior::Action::Finished) が成立すると、続く処理へ進む。
        if (action == SearchBehavior::Action::Finished)
        // ここから処理・データのまとまりを開始する。
        {
            // stateを、右辺の値へ更新する。
            state = State::Patrol;
            // ChoosePatrolを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            ChoosePatrol();
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 条件 (action == SearchBehavior::Action::Look) が成立すると、続く処理へ進む。
        if (action == SearchBehavior::Action::Look)
        // ここから処理・データのまとまりを開始する。
        {
            // 左右の向き（ラジアン）を、右辺の値だけ増やす。
            yaw += seconds * SearchSettings::TurnSpeed;
            // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
            return; // 足を止めて確認。見回し中も次フレームには視覚判定を行う。
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 操作や描画の対象を用意する。右辺の値を初期値として設定する。
        const auto target = search.Target();
        // 条件 (Distance(remembered, target) > .01f) が成立すると、続く処理へ進む。
        if (Distance(remembered, target) > .01f)
            // routeTimerを、右辺の値へ更新する。
            routeTimer = 0;
        // 最後に把握した目的地を、右辺の値へ更新する。
        remembered = target;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 条件 (Distance(position, remembered) < .8f) が成立すると、続く処理へ進む。
    if (Distance(position, remembered) < .8f)
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (state == State::Patrol) が成立すると、続く処理へ進む。
        if (state == State::Patrol)
            // ChoosePatrolを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            ChoosePatrol();
        // 前の条件が不成立の場合に、次の条件を確認する。
        else if (state == State::Investigate)
        // ここから処理・データのまとまりを開始する。
        {
            // BeginSearchを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            BeginSearch(navigation);
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // routeTimerを、右辺の値だけ減らす。
    routeTimer -= seconds;
    // 条件 (routeTimer <= 0) が成立すると、続く処理へ進む。
    if (routeTimer <= 0)
    // ここから処理・データのまとまりを開始する。
    {
        // 移動経路を、右辺の値へ更新する。
        route = navigation.Route(position, remembered);
        // 次に進む経路上の番号を、右辺の値へ更新する。
        waypoint = 0;
        // routeTimerを、右辺の値へ更新する。
        routeTimer = .6f;
        // 現在位置に近い先頭ノードは飛ばす。毎回後ろに戻る振動を防ぐ。
        // 最後の地点まで飛ばすと、低速時に目的地の手前で止まり続けるため残す。
        // 条件が成立している間、続く処理を繰り返す。
        while (waypoint + 1 < route.size() && Distance(position, route[waypoint]) < .45f)
            // 番号や回数を1つ進める、または戻す。
            ++waypoint;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 条件 (waypoint >= route.size()) が成立すると、続く処理へ進む。
    if (waypoint >= route.size())
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // destinationという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto destination = route[waypoint];
    // ベクトルの長さを用意する。右辺の値を初期値として設定する。
    float length = Distance(position, destination);
    // 条件 (length < .1f) が成立すると、続く処理へ進む。
    if (length < .1f)
    // ここから処理・データのまとまりを開始する。
    {
        // 番号や回数を1つ進める、または戻す。
        ++waypoint;
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 移動速度を用意する。右辺の値を初期値として設定する。
    float speed = state == State::Chase ? ChaseSpeed
                  // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                  : state == State::Investigate ? InvestigateSpeed
                  // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                  : state == State::Search
                      ? SearchSettings::Speed
                      // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                      : PatrolSpeed;
    // 2つの値の小さい方を選ぶ。
    float travel = std::min(length, speed * seconds);
    // 前後・左右の入力を視点の向きで回転し、今回のX移動量を求める。
    float dx = (destination.x - position.x) / length * travel,
          // Z方向の移動量を、右辺の値へ更新する。
        dz = (destination.z - position.z) / length * travel;
    // beforeという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto before = position;
    // 条件 (stage.CanStand(position.x + dx, position.z)) が成立すると、続く処理へ進む。
    if (stage.CanStand(position.x + dx, position.z))
        // position.xを、右辺の値だけ増やす。
        position.x += dx;
    // 条件 (stage.CanStand(position.x, position.z + dz)) が成立すると、続く処理へ進む。
    if (stage.CanStand(position.x, position.z + dz))
        // position.zを、右辺の値だけ増やす。
        position.z += dz;
    // XとZの差から対象へ向く角度を求める。
    yaw = std::atan2(dx, dz);
    // stepDistanceを、右辺の値だけ増やす。
    stepDistance += Distance(position, before);
    // 条件 (stepDistance > EnemyStepDistance) が成立すると、続く処理へ進む。
    if (stepDistance > EnemyStepDistance)
    // ここから処理・データのまとまりを開始する。
    {
        // stepDistanceを、右辺の値へ更新する。
        stepDistance = 0;
        // footstepを、右辺の値へ更新する。
        footstep = true;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
}
