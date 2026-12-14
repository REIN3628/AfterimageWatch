
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする
#pragma once
// 怖さの調整表。単位は距離=m、時間=秒、速度=m/秒。
// まず1つだけ数値を変更して遊び、違いを確認する
namespace TensionSettings
{
// 修理の件数とは別の演出間隔 安全地帯では人影を出さない
// 勤務3分（AM 0:00〜6:00）用。1秒 = ゲーム内2分。
// 予約から1〜6秒後に出るので、最初の人影はAM 0:15〜0:25ごろ（現実の7.5〜12.5秒）。
inline constexpr float ApparitionStart = 6.5f; // 以前は30秒（勤務6分用）
inline constexpr float ApparitionInterval = 8.f; // 最短間隔 ここに0〜ApparitionJitter秒の揺らぎを追加。以前は22秒
inline constexpr int ApparitionJitter = 6; // 間隔の揺らぎ（秒）。8〜14秒間隔＝ゲーム内16〜28分ごと。以前は12
// ジャンプスケア。時刻はゲーム内の分で指定し、勤務時間に合わせて換算する
inline constexpr float JumpScareSeconds = .9f; // 幽霊の顔が映る長さ（現実の秒）
inline constexpr float JumpScareFirstMinutes = 60.f; // 最初はAM 1:00〜2:00のどこか（ここに0〜60分を足す）
inline constexpr float JumpScareGapMinutes = 80.f; // 次まで最低ゲーム内80分（ここに0〜60分を足]
inline constexpr float JumpScareFear = 20.f; // 驚かせた時に増える恐怖度
// 監視カメラを見ている間のジャンプスケア
inline constexpr float MonitorScareFear = 70.f; // 恐怖度がこの値を超えたら起こりうる
inline constexpr float MonitorScareFromMinutes = 180.f; // ゲーム内AM 3:00以降
inline constexpr float MonitorScareWait = 6.f; // カメラを見ている間、最短この秒数ごと（現実の秒）
inline constexpr int MonitorScareRandom = 10; // ここに0〜10秒の揺らぎを足して、いつ来るか分からなくする
// 異変を残したまま朝6時を迎えた時の最後の演出（演出開始からの現実の秒
inline constexpr float EndingGhostAt = 1.8f; // 停電の後、幽霊が正面から近づき始める
inline constexpr float EndingScareAt = 3.2f; // 幽霊の顔が迫る（ジャンプスケア）
inline constexpr float EndingSeconds = 5.0f; // 演出の長さ。この後に結果の文字を出す
inline constexpr float AmbientFirst = 6.f; // 最初の物音までの秒数
inline constexpr float AmbientInterval = 8.f; // 以後は8〜15秒間隔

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
