// 【このファイルの役割】自動検証。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../Audio/SpatialAudio.h"
#include <stdexcept>
// 実際の音の好みとは別に、左右反転や音量の計算ミスを検出する。
inline void ValidateAudio()
{
    // 型や名前を短く記述できるようにする。
    using SpatialAudio::Calculate;
    auto require = [](bool ok) {
        if (!ok)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Spatial audio check failed");
    };
    const auto right = Calculate(3, 0, 0, 18, 1, false);
    const auto left = Calculate(-3, 0, 0, 18, 1, false);
    require(right.right > right.left && left.left > left.right);
    const auto turned = Calculate(3, 0, 3.14159265f, 18, 1, false);
    require(turned.left > turned.right);
    require(Calculate(0, 2, 0, 18, 1, false).volume > Calculate(0, 10, 0, 18, 1, false).volume);
    require(Calculate(0, 3, 0, 18, 1, true).volume < Calculate(0, 3, 0, 18, 1, false).volume);
    require(Calculate(0, 18, 0, 18, 1, false).volume == 0);
    require(Calculate(0, 17.99f, 0, 18, 1, false).volume < 0.00001f);
    require(std::abs(right.left * right.left + right.right * right.right - 1) < 0.00001f);
    const auto center = Calculate(0, 0, 0, 18, 1, false);
    require(std::isfinite(center.volume) && center.left == center.right);
}
