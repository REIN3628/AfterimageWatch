// 【このファイルの役割】効果音の生成と再生。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// プレイヤーに「聞こえる音」の調整表。敵の聴覚や索敵範囲には影響しない。
// 距離の単位はm。音量はまず小さく変更して、ヘッドホンとスピーカーで確認する。
namespace AudioSettings
{
inline constexpr float EnemyStepRange = 18.0f; // 足音が徐々に消える距離。
inline constexpr float PresenceRange = 8.0f; // 息遣いは近距離だけで聞かせる。
inline constexpr float EnemyStepGain = 0.95f; // 敵の足音の最大音量。
inline constexpr float PresenceGain = 0.42f; // 息遣い。足音を隠さない音量にする。
inline constexpr float PlayerStepGain = 0.14f; // 自分の足音は敵より控えめ。
inline constexpr float RepairGain = 0.20f; // 修復中にも敵の足音を聞ける音量。
inline constexpr float DistanceFalloff = 0.015f; // 大きくすると遠くの音が小さくなる。
inline constexpr float WallGain = 0.65f; // 壁越しでも気配は残す。0なら無音。
inline constexpr float PanWidth = 0.85f; // 真横でも反対側の耳に少し音を残す。
inline constexpr float WallCutoffHz = 900.0f; // 壁越しで高音を落とす境界。
inline constexpr float ClearCutoffHz = 7350.0f; // 遮蔽物がない時の上限。44100Hzの1/6。
} // namespace AudioSettings
