// 【このファイルの役割】勤務・異変・恐怖の進行。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// 怖さの調整表。単位は距離=m、時間=秒、速度=m/秒。
// まず1つだけ数値を変更して遊び、違いを確認する。複数同時に変えると原因が分かりにくい。
namespace TensionSettings
{
inline constexpr float SightDistance = 9.0f; // 敵がプレイヤーを見つけられる距離。
inline constexpr float SightAngleDegrees = 80.0f; // 視野全体の角度。左右それぞれ40度。
inline constexpr float CloseNoticeDistance = .8f; // 背後にも気づく、ごく近い距離。
inline float PlayerWalkSpeed = 3.2f; // WASDの通常移動。以前は2.6。
inline float PlayerSprintSpeed = 5.8f; // Shiftを押しながら移動。スタミナ制限なし。
inline constexpr float WalkNoiseRange = 2.0f; // 歩く音が敵に届く距離。
inline constexpr float PresenceRange = 8.0f; // 敵の低い息遣いが聞こえる距離。
inline constexpr float EnemyStepDistance = .7f; // この距離を歩くごとに足音。走るほど間隔が短くなる。
inline constexpr float NoticeSeconds = .8f; // 視界に入ってから追跡を始めるまでの猶予。
inline constexpr float LoseSightSeconds = .8f; // 見失って捜索に切り替わるまでの時間。
inline constexpr float SearchSeconds = 4.0f; // 最後に見た地点を見回す時間。
inline constexpr float CatchDistance = .7f; // この距離以内で、壁がなければ捕まる。
inline constexpr float PatrolSpeed = .9f; // 通常の巡回速度。
inline constexpr float InvestigateSpeed = 1.5f; // 音の発生地点へ向かう速度。
inline constexpr float ChaseSpeed = 2.9f; // プレイヤーより遅め。今回は逃げやすさを優先。
inline constexpr float RepairNoiseRange = 10.0f; // 修復を聞きつける範囲。壁越しでも聞こえる。
inline constexpr float RunNoiseRange = 5.0f; // 走ると敵に気づかれる範囲。
inline constexpr float RepairSeconds = 5.0f; // 中断すると、その端末の途中進捗は0へ戻る。
} // namespace TensionSettings
