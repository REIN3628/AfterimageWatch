// 【このファイルの役割】敵の知覚・探索・経路。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "Navigation.h"
#include "RepairHearing.h"
#include "SearchBehavior.h"
#include <random>
// 状態と「知っている位置」を分離。壁越しの現在位置をAIへ教えない。
class EnemyController
{
  public:
    // 巡回 → 音源調査 → 追跡 → 見失った場所の捜索、という4状態。
    enum class State
    {
        Patrol,
        Investigate,
        Chase,
        Search
    };
    // 位置を用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 position{15.75f, 0, 30.75f};
    float yaw = 3.14159f;
    State state = State::Patrol;
    bool caught = false;
    bool footstep = false, alert = false; // そのフレームに音を鳴らす合図。Updateの冒頭で解除する。
    // 各部屋の修復端末の手前と監視室。箱の中に目的地を置かない。
    inline static const std::array<DirectX::XMFLOAT3, 9> PatrolPoints{
        {{4, 0, 19},
         {21, 0, 19},
         {9, 0, 33},
         {53, 0, 21.5f},
         {52, 0, 33.5f},
         {53, 0, 48.5f},
         {35, 0, 50.5f},
         {9, 0, 51.5f},
         {15, 0, 5.25f}}};
    void Reset();
    void Hear(DirectX::XMFLOAT3 source, float strength);
    // 修復だけは複数回の音を蓄積して判断。足音の反応は既存のHearを使う。
    void HearRepair(const Stage &, DirectX::XMFLOAT3 source);
    void Update(const Stage &, const Navigation &, DirectX::XMFLOAT3 player, float seconds);

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    // 最後に把握した目的地を用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 remembered{15.75f, 0, 30.75f}; // 見た位置・聞いた位置・巡回の目的地。
    std::vector<DirectX::XMFLOAT3> route; // 家具を避けて通る地点を順番に保存。
    size_t waypoint = 0;
    float routeTimer = 0; // 経路の再計算までの残り時間。
    float lostTimer = 0; // 最後にプレイヤーを見てからの経過時間。
    SearchBehavior search; // 最後の手掛かりの周囲を歩いて探す計画。
    void BeginSearch(const Navigation &);
    float detectTimer = 0; // プレイヤーを連続して見ている時間。
    float stepDistance = 0; // 前の足音から歩いた距離。
    RepairHearing repairHearing; // 修復音に対する疑いと再反応待ち時間。
    bool noise = false;
    DirectX::XMFLOAT3 noisePosition{};
    std::mt19937 random{std::random_device{}()};
    std::array<size_t, 9> patrolOrder{}; // 一巡するまで同じ部屋を選ばない抽選袋。
    size_t patrolCursor = 9;
    size_t previousPatrol = 9;
    void ChoosePatrol();
};
