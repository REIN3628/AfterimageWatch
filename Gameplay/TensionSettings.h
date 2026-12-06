// 【このファイルの役割】勤務・異変・恐怖の進行。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// 怖さの調整表。単位は距離=m、時間=秒、速度=m/秒。
// まず1つだけ数値を変更して遊び、違いを確認する。複数同時に変えると原因が分かりにくい。
// この範囲の名前をまとめ、他の機能と名前が衝突するのを防ぐ。
namespace TensionSettings
// ここから処理・データのまとまりを開始する。
{
// SightDistanceという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float SightDistance = 9.0f; // 敵がプレイヤーを見つけられる距離。
// SightAngleDegreesという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float SightAngleDegrees = 80.0f; // 視野全体の角度。左右それぞれ40度。
// CloseNoticeDistanceという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float CloseNoticeDistance = .8f; // 背後にも気づく、ごく近い距離。
// PlayerWalkSpeedという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float PlayerWalkSpeed = 3.2f; // WASDの通常移動。以前は2.6。
// PlayerSprintSpeedという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float PlayerSprintSpeed = 5.8f; // Shiftを押しながら移動。スタミナ制限なし。
// WalkNoiseRangeという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float WalkNoiseRange = 2.0f; // 歩く音が敵に届く距離。
// PresenceRangeという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float PresenceRange = 8.0f; // 敵の低い息遣いが聞こえる距離。
// EnemyStepDistanceという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float EnemyStepDistance = .7f; // この距離を歩くごとに足音。走るほど間隔が短くなる。
// NoticeSecondsという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float NoticeSeconds = .8f; // 視界に入ってから追跡を始めるまでの猶予。
// LoseSightSecondsという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float LoseSightSeconds = .8f; // 見失って捜索に切り替わるまでの時間。
// SearchSecondsという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float SearchSeconds = 4.0f; // 最後に見た地点を見回す時間。
// CatchDistanceという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float CatchDistance = .7f; // この距離以内で、壁がなければ捕まる。
// PatrolSpeedという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float PatrolSpeed = .9f; // 通常の巡回速度。
// InvestigateSpeedという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float InvestigateSpeed = 1.5f; // 音の発生地点へ向かう速度。
// ChaseSpeedという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float ChaseSpeed = 2.9f; // プレイヤーより遅め。今回は逃げやすさを優先。
// RepairNoiseRangeという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float RepairNoiseRange = 10.0f; // 修復を聞きつける範囲。壁越しでも聞こえる。
// RunNoiseRangeという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float RunNoiseRange = 5.0f; // 走ると敵に気づかれる範囲。
// RepairSecondsという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float RepairSeconds = 5.0f; // 中断すると、その端末の途中進捗は0へ戻る。
// 直前のまとまりを閉じ、続く宣言や処理につなげる。
} // namespace TensionSettings
