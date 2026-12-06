// 【このファイルの役割】自動検証。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../Audio/SpatialAudio.h" から読み込む。
#include "../Audio/SpatialAudio.h"
// このファイルで使用する宣言を <stdexcept> から読み込む。
#include <stdexcept>
// 実際の音の好みとは別に、左右反転や音量の計算ミスを検出する。
// ValidateAudio関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
inline void ValidateAudio()
// ここから処理・データのまとまりを開始する。
{
    // 型や名前を短く記述できるようにする。
    using SpatialAudio::Calculate;
    // requireという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto require = [](bool ok) {
        // 条件 (!ok) が成立すると、続く処理へ進む。
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Spatial audio check failed");
        // ここまでで処理・データのまとまりを閉じる。
    };
    // 左右方向の入力を用意する。右辺の値を初期値として設定する。
    const auto right = Calculate(3, 0, 0, 18, 1, false);
    // leftという名前の作業用データを用意する。右辺の値を初期値として設定する。
    const auto left = Calculate(-3, 0, 0, 18, 1, false);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(right.right > right.left && left.left > left.right);
    // turnedという名前の作業用データを用意する。右辺の値を初期値として設定する。
    const auto turned = Calculate(3, 0, 3.14159265f, 18, 1, false);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(turned.left > turned.right);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(Calculate(0, 2, 0, 18, 1, false).volume > Calculate(0, 10, 0, 18, 1, false).volume);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(Calculate(0, 3, 0, 18, 1, true).volume < Calculate(0, 3, 0, 18, 1, false).volume);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(Calculate(0, 18, 0, 18, 1, false).volume == 0);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(Calculate(0, 17.99f, 0, 18, 1, false).volume < 0.00001f);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(std::abs(right.left * right.left + right.right * right.right - 1) < 0.00001f);
    // centerという名前の作業用データを用意する。右辺の値を初期値として設定する。
    const auto center = Calculate(0, 0, 0, 18, 1, false);
    // requireを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    require(std::isfinite(center.volume) && center.left == center.right);
    // ここまでで処理・データのまとまりを閉じる。
}
