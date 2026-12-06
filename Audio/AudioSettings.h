// 【このファイルの役割】効果音の生成と再生。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// プレイヤーに「聞こえる音」の調整表。敵の聴覚や索敵範囲には影響しない。
// 距離の単位はm。音量はまず小さく変更して、ヘッドホンとスピーカーで確認する。
// この範囲の名前をまとめ、他の機能と名前が衝突するのを防ぐ。
namespace AudioSettings
// ここから処理・データのまとまりを開始する。
{
// EnemyStepRangeという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float EnemyStepRange = 18.0f; // 足音が徐々に消える距離。
// PresenceRangeという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float PresenceRange = 8.0f; // 息遣いは近距離だけで聞かせる。
// EnemyStepGainという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float EnemyStepGain = 0.95f; // 敵の足音の最大音量。
// PresenceGainという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float PresenceGain = 0.42f; // 息遣い。足音を隠さない音量にする。
// PlayerStepGainという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float PlayerStepGain = 0.14f; // 自分の足音は敵より控えめ。
// RepairGainという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float RepairGain = 0.20f; // 修復中にも敵の足音を聞ける音量。
// DistanceFalloffという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float DistanceFalloff = 0.015f; // 大きくすると遠くの音が小さくなる。
// WallGainという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float WallGain = 0.65f; // 壁越しでも気配は残す。0なら無音。
// PanWidthという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float PanWidth = 0.85f; // 真横でも反対側の耳に少し音を残す。
// WallCutoffHzという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float WallCutoffHz = 900.0f; // 壁越しで高音を落とす境界。
// ClearCutoffHzという名前の作業用データを用意する。右辺の値を初期値として設定する。
inline constexpr float ClearCutoffHz = 7350.0f; // 遮蔽物がない時の上限。44100Hzの1/6。
// 直前のまとまりを閉じ、続く宣言や処理につなげる。
} // namespace AudioSettings
