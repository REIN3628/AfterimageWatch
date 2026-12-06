// 【このファイルの役割】自動検証。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../Enemy/RepairHearing.h" から読み込む。
#include "../Enemy/RepairHearing.h"
// このファイルで使用する宣言を <stdexcept> から読み込む。
#include <stdexcept>
// ValidateRepairHearing関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
inline void ValidateRepairHearing()
// ここから処理・データのまとまりを開始する。
{
    // requireという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto require = [](bool ok) {
        // 条件 (!ok) が成立すると、続く処理へ進む。
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Repair hearing check failed");
        // ここまでで処理・データのまとまりを閉じる。
    };
    // 処理の入力元を用意する。後続の処理でこの値を利用する。
    const DirectX::XMFLOAT3 source{0, 0, 0};
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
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
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 20; ++i)
    // ここから処理・データのまとまりを開始する。
    {
        // 音源の位置を敵へ知らせ、調査する条件を判定する。
        require(!hearing.Hear(source, 10, false));
        // 経過時間を使って状態を1フレーム分進める。
        hearing.Update(.65f);
        // ここまでで処理・データのまとまりを閉じる。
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
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int i = 0; i < 6; ++i)
    // ここから処理・データのまとまりを開始する。
    {
        // 経過時間を使って状態を1フレーム分進める。
        hearing.Update(.65f);
        // 音源の位置を敵へ知らせ、調査する条件を判定する。
        require(!hearing.Hear(source, 9, true));
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 状態を開始時の値へ戻す。
    hearing.Reset();
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear(source, 2, false));
    // 経過時間を使って状態を1フレーム分進める。
    hearing.Update(.65f);
    // 音源の位置を敵へ知らせ、調査する条件を判定する。
    require(!hearing.Hear({5, 0, 0}, 2, false)); // 別の音源には蓄積を持ち越さない。
    // ここまでで処理・データのまとまりを閉じる。
}
