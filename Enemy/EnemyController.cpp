// 【このファイルの役割】敵の知覚・探索・経路。
#include "EnemyController.h"
#include "../Gameplay/TensionSettings.h"
#include "../World/Collision.h"
// 型や名前を短く記述できるようにする。
using namespace TensionSettings;
namespace
{
float Distance(DirectX::XMFLOAT3 a, DirectX::XMFLOAT3 b)
{
    float x = a.x - b.x, z = a.z - b.z;
    // 平方根を求め、二乗から長さを計算する。
    return std::sqrt(x * x + z * z);
}
} // namespace
void EnemyController::Reset()
{
    position = {15.75f, 0, 30.75f};
    yaw = 3.14159f;
    state = State::Patrol;
    caught = false;
    footstep = false;
    alert = false;
    // 状態を開始時の値へ戻す。
    repairHearing.Reset();
    // 状態を開始時の値へ戻す。
    search.Reset();
    // 配列の要素をすべて取り除く。
    route.clear();
    waypoint = 0;
    routeTimer = lostTimer = detectTimer = stepDistance = 0;
    noise = false;
    patrolCursor = patrolOrder.size();
    previousPatrol = patrolOrder.size();
    ChoosePatrol();
}
void EnemyController::BeginSearch(const Navigation &navigation)
{
    state = State::Search;
    // 今回の処理や画面の開始準備をする。
    search.Begin(navigation, position, remembered, yaw);
    routeTimer = 0;
}
void EnemyController::ChoosePatrol()
{
    // 全部屋を並べ替えて順番に巡る。単純乱数の偏りで訪れない部屋が出るのを防ぐ。
    if (patrolCursor >= patrolOrder.size())
    {
        for (size_t i = 0; i < patrolOrder.size(); ++i)
            patrolOrder[i] = i;
        // 要素の順番をランダムに並べ替える。
        std::shuffle(patrolOrder.begin(), patrolOrder.end(), random);
        if (patrolOrder.front() == previousPatrol)
            std::swap(patrolOrder[0], patrolOrder[1]);
        patrolCursor = 0;
    }
    previousPatrol = patrolOrder[patrolCursor++];
    remembered = PatrolPoints[previousPatrol];
    routeTimer = 0;
}
void EnemyController::Hear(DirectX::XMFLOAT3 source, float strength)
{
    if (state != State::Chase && Distance(position, source) < strength)
    {
        noise = true;
        noisePosition = source;
    }
}
void EnemyController::HearRepair(const Stage &stage, DirectX::XMFLOAT3 source)
{
    if (caught || state == State::Chase)
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // 始点と終点の間を遮る壁・家具があるか調べる。
    const bool behindWall = !ClearSight(stage, {position.x, 1.65f, position.z}, {source.x, 1.65f, source.z});
    if (repairHearing.Hear(source, Distance(position, source), behindWall))
    {
        noise = true;
        noisePosition = source; // 聞いた時点の位置。移動後のプレイヤーを自動追尾しない。
    }
}
void EnemyController::Update(const Stage &stage, const Navigation &navigation, DirectX::XMFLOAT3 player,
                             // 今回進める時間（秒）を用意する。後続の処理でこの値を利用する。
                             float seconds)
{
    footstep = false;
    alert = false;
    if (caught)
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // 値を指定した最小値から最大値の範囲へ収める。
    seconds = std::clamp(seconds, 0.0f, .05f);
    // 経過時間を使って状態を1フレーム分進める。
    repairHearing.Update(seconds);
    float distance = Distance(position, player);
    DirectX::XMFLOAT3 enemyEye{position.x, 1.65f, position.z};
    // 角度から正弦を求め、向きを移動方向へ変換する。
    float dot = (std::sin(yaw) * (player.x - position.x) + std::cos(yaw) * (player.z - position.z)) /
                std::max(distance, .001f);
    // dotは正面との向きの一致度。近距離以外は背後のプレイヤーを検知しない。
    // ClearSightで壁・背の高い家具による遮蔽も調べる。
    bool visible = distance < SightDistance &&
                   // 角度から余弦を求め、向きを移動方向へ変換する。
                   (dot > std::cos(DirectX::XMConvertToRadians(SightAngleDegrees * .5f)) ||
                    distance < CloseNoticeDistance) &&
                   // 始点と終点の間を遮る壁・家具があるか調べる。
                   ClearSight(stage, enemyEye, player);
    detectTimer = visible ? detectTimer + seconds : 0;
    if (visible && (state == State::Chase || detectTimer > NoticeSeconds))
    {
        if (state != State::Chase)
        {
            alert = true;
            routeTimer = 0;
        }
        // 現在位置を記憶するのは見えている間だけ。見失った後はこの値を更新しない。
        // 状態を開始時の値へ戻す。
        repairHearing.Reset(); // 見つけた後は視覚による追跡を優先。
        state = State::Chase;
        remembered = player;
        remembered.y = 0;
        lostTimer = 0;
    }
    // 前の条件が不成立の場合に、次の条件を確認する。
    else if (state == State::Chase)
    {
        // lostTimerを、右辺の値だけ増やす。
        lostTimer += seconds;
        if (lostTimer > LoseSightSeconds)
        {
            BeginSearch(navigation);
        }
    }
    if (noise && state != State::Chase)
    {
        // 同じ場所の修復音が続いても、経路を毎回最初から作り直さない。
        // 調査中に別の場所の音を聞いた場合だけ、目的地を切り替える。
        if (state != State::Investigate || Distance(remembered, noisePosition) > 1.0f)
        {
            state = State::Investigate;
            remembered = noisePosition;
            remembered.y = 0;
            routeTimer = 0;
        }
    }
    noise = false;
    // 接触にも視線判定が必要。薄い壁の向こうで距離だけ近いときは捕まえない。
    if (distance < CatchDistance && ClearSight(stage, enemyEye, player))
    {
        caught = true;
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    }
    // 視界に入った瞬間は確認のため立ち止まる。巡回方向へ回って見落とすのを防ぐ。
    if (visible && state != State::Chase)
    {
        // XとZの差から対象へ向く角度を求める。
        yaw = std::atan2(player.x - position.x, player.z - position.z);
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    }
    if (state == State::Search)
    {
        // 経過時間を使って状態を1フレーム分進める。
        const auto action = search.Update(position, seconds);
        if (action == SearchBehavior::Action::Finished)
        {
            state = State::Patrol;
            ChoosePatrol();
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        }
        if (action == SearchBehavior::Action::Look)
        {
            // 左右の向き（ラジアン）を、右辺の値だけ増やす。
            yaw += seconds * SearchSettings::TurnSpeed;
            return; // 足を止めて確認。見回し中も次フレームには視覚判定を行う。
        }
        const auto target = search.Target();
        if (Distance(remembered, target) > .01f)
            routeTimer = 0;
        remembered = target;
    }
    if (Distance(position, remembered) < .8f)
    {
        if (state == State::Patrol)
            ChoosePatrol();
        // 前の条件が不成立の場合に、次の条件を確認する。
        else if (state == State::Investigate)
        {
            BeginSearch(navigation);
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        }
    }
    // routeTimerを、右辺の値だけ減らす。
    routeTimer -= seconds;
    if (routeTimer <= 0)
    {
        route = navigation.Route(position, remembered);
        waypoint = 0;
        routeTimer = .6f;
        // 現在位置に近い先頭ノードは飛ばす。毎回後ろに戻る振動を防ぐ。
        // 最後の地点まで飛ばすと、低速時に目的地の手前で止まり続けるため残す。
        while (waypoint + 1 < route.size() && Distance(position, route[waypoint]) < .45f)
            // 番号や回数を1つ進める、または戻す。
            ++waypoint;
    }
    if (waypoint >= route.size())
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    auto destination = route[waypoint];
    float length = Distance(position, destination);
    if (length < .1f)
    {
        // 番号や回数を1つ進める、または戻す。
        ++waypoint;
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    }
    float speed = state == State::Chase ? ChaseSpeed
                  : state == State::Investigate ? InvestigateSpeed
                  : state == State::Search
                      ? SearchSettings::Speed
                      : PatrolSpeed;
    float travel = std::min(length, speed * seconds);
    // 前後・左右の入力を視点の向きで回転し、今回のX移動量を求める。
    float dx = (destination.x - position.x) / length * travel,
        dz = (destination.z - position.z) / length * travel;
    auto before = position;
    if (stage.CanStand(position.x + dx, position.z))
        // position.xを、右辺の値だけ増やす。
        position.x += dx;
    if (stage.CanStand(position.x, position.z + dz))
        // position.zを、右辺の値だけ増やす。
        position.z += dz;
    // XとZの差から対象へ向く角度を求める。
    yaw = std::atan2(dx, dz);
    // stepDistanceを、右辺の値だけ増やす。
    stepDistance += Distance(position, before);
    if (stepDistance > EnemyStepDistance)
    {
        stepDistance = 0;
        footstep = true;
    }
}
