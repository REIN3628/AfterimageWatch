// 【このファイルの役割】自動検証。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../Enemy/RepairHearing.h"
#include <stdexcept>
inline void ValidateRepairHearing()
{
    auto require = [](bool ok) {
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Repair hearing check failed");
    };
    // 処理の入力元を用意する。後続の処理でこの値を利用する。
    const DirectX::XMFLOAT3 source{0, 0, 0};
    RepairHearing hearing;
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear(source, 2, false)); // 一度だけでは調査しない。
    // 経過時間を使って状態を1フレーム分進める。
    hearing.Update(.65f);
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(hearing.Hear(source, 2, false)); // 近距離で繰り返すと調査する。
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear(source, 2, false)); // 同時刻に指示を連発しない。
    // 経過時間を使って状態を1フレーム分進める。
    hearing.Update(2.1f);
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear(source, 2, false));
    // 経過時間を使って状態を1フレーム分進める。
    hearing.Update(.65f);
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(hearing.Hear(source, 2, false)); // 待ち時間後は再び反応できる。
    // 状態を開始時の値へ戻す。
    hearing.Reset();
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear(source, 2, false));
    // 経過時間を使って状態を1フレーム分進める。
    hearing.Update(5);
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear(source, 2, false)); // 中断すると疑いが消える。
    // 状態を開始時の値へ戻す。
    hearing.Reset();
    for (int i = 0; i < 20; ++i)
    {
        // 音源の位置を敵へ知らせ、調査する条件を判定する。
        require(!hearing.Hear(source, 10, false));
        // 経過時間を使って状態を1フレーム分進める。
        hearing.Update(.65f);
    }
    // 状態を開始時の値へ戻す。
    hearing.Reset();
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear(source, 2, true));
    // 経過時間を使って状態を1フレーム分進める。
    hearing.Update(.65f);
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear(source, 2, true));
    // 経過時間を使って状態を1フレーム分進める。
    hearing.Update(.65f);
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(hearing.Hear(source, 2, true)); // 壁越しは近距離でも一拍遅れる。
    // 状態を開始時の値へ戻す。
    hearing.Reset();
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear(source, 9, true));
    for (int i = 0; i < 6; ++i)
    {
        // 経過時間を使って状態を1フレーム分進める。
        hearing.Update(.65f);
        // 音源の位置を敵へ知らせ、調査する条件を判定する。
        require(!hearing.Hear(source, 9, true));
    }
    // 状態を開始時の値へ戻す。
    hearing.Reset();
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear(source, 2, false));
    // 経過時間を使って状態を1フレーム分進める。
    hearing.Update(.65f);
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear({5, 0, 0}, 2, false)); // 別の音源には蓄積を持ち越さない。
}
