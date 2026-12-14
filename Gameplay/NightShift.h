// 【このファイルの役割】勤務・異変・恐怖の進行。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../World/Stage.h"
#include <random>
#include <string>
// 時間・恐怖・異常度の調整場所。時間単位は現実の秒。
class NightShift
{
  public:
    static constexpr float Duration = 180;
    float elapsed = 0, fear = 0, abnormal = 0;
    // 探索中に増える恐怖度（1秒あたり）。調整画面からも変更できる。
    float explorationFear = .12f;
    bool paused = false;
    bool dutyFiled = false; // 点検と異変対応を済ませ端末で報告したか
    bool attacked = false; // 襲撃中の接触で敗北する。
    int resolved = 0;
    bool Failed() const
    {
        return attacked || (elapsed >= Duration && !dutyFiled);
    }
    bool Won() const
    {
        return elapsed >= Duration && dutyFiled && !Failed();
    }
    bool Finished() const
    {
        return Failed() || Won();
    }
    void AddFear(float amount)
    {
        // 値を指定した最小値から最大値の範囲へ収める。
        fear = std::clamp(fear + amount, 0.0f, 100.0f);
    }
    void Update(float dt, bool safe, int unresolved)
    {
        if (paused || Finished())
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        elapsed = std::min(Duration, elapsed + dt);
        // 値を指定した最小値から最大値の範囲へ収める。
        abnormal = std::clamp(abnormal + dt * (unresolved ? .7f * unresolved : -.3f), 0.0f, 100.0f);
        // 現場の放置で恐怖が増える 安全地帯で待つだけのクリアは報告条件で防ぐ
        // 恐怖度を増減し、0〜100に収める。
        AddFear(dt * (unresolved ? 1.0f : safe ? -.6f : explorationFear));
    }
    void Resolve()
    {
        // 番号や回数を1つ進める、または戻す。
        ++resolved;
        // 恐怖度を増減し、0〜100に収める。
        AddFear(-5);
        abnormal = std::max(0.0f, abnormal - 20);
    }
    // ゲーム内の時刻はAM 0:00〜6:00（360分）。勤務時間（Duration）を変えても朝6時で終わるよう換算する。
    static constexpr float GameMinutes(float seconds) { return seconds * 360.0f / Duration; }
    // ゲーム内の時刻（分）から現実の秒へ換算する。例：AM 0:15 → GameSeconds(15)
    static constexpr float GameSeconds(float minutes) { return minutes * Duration / 360.0f; }
    std::wstring Clock() const
    {
        int minute = static_cast<int>(GameMinutes(elapsed));
        wchar_t text[32];
        swprintf_s(text, L"AM %d:%02d", minute / 60, minute % 60);
        return text;
    }
};
