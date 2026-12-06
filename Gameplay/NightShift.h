// 【このファイルの役割】勤務・異変・恐怖の進行。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../World/Stage.h" から読み込む。
#include "../World/Stage.h"
// このファイルで使用する宣言を <random> から読み込む。
#include <random>
// このファイルで使用する宣言を <string> から読み込む。
#include <string>
// 時間・恐怖・異常度の調整場所。時間単位は現実の秒。
// 関連する値や処理、状態の名前をひとつの型として定義する。
class NightShift
// ここから処理・データのまとまりを開始する。
{
    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // Durationという名前の作業用データを用意する。右辺の値を初期値として設定する。
    static constexpr float Duration = 360;
    // 勤務の経過秒数を用意する。右辺の値を初期値として設定する。
    float elapsed = 0, fear = 0, abnormal = 0;
    // 探索中に増える恐怖度（1秒あたり）。調整画面からも変更できる。
    // 探索中に1秒で増える恐怖度を用意する。右辺の値を初期値として設定する。
    float explorationFear = .12f;
    // 一時停止状態を用意する。右辺の値を初期値として設定する。
    bool paused = false;
    // 襲撃の接触で敗北したかを用意する。右辺の値を初期値として設定する。
    bool attacked = false; // 襲撃中の接触で敗北する。
    // 解決した異変の累計数を用意する。右辺の値を初期値として設定する。
    int resolved = 0;
    // Failed関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool Failed() const
    // ここから処理・データのまとまりを開始する。
    {
        // 計算した attacked を呼び出し元へ返す。
        return attacked;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Won関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool Won() const
    // ここから処理・データのまとまりを開始する。
    {
        // 計算した elapsed >= Duration && !Failed() を呼び出し元へ返す。
        return elapsed >= Duration && !Failed();
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Finished関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool Finished() const
    // ここから処理・データのまとまりを開始する。
    {
        // 計算した Failed() || Won() を呼び出し元へ返す。
        return Failed() || Won();
        // ここまでで処理・データのまとまりを閉じる。
    }
    // AddFear関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void AddFear(float amount)
    // ここから処理・データのまとまりを開始する。
    {
        // 値を指定した最小値から最大値の範囲へ収める。
        fear = std::clamp(fear + amount, 0.0f, 100.0f);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Update関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Update(float dt, bool safe, int unresolved)
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (paused || Finished()) が成立すると、続く処理へ進む。
        if (paused || Finished())
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        // 2つの値の小さい方を選ぶ。
        elapsed = std::min(Duration, elapsed + dt);
        // 値を指定した最小値から最大値の範囲へ収める。
        abnormal = std::clamp(abnormal + dt * (unresolved ? .7f * unresolved : -.3f), 0.0f, 100.0f);
        // 放置時は回復を止め、監視室にこもるだけでは生存できないようにする。
        // 恐怖度を増減し、0〜100に収める。
        AddFear(dt * (unresolved ? 1.0f : safe ? -.6f : explorationFear));
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Resolve関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Resolve()
    // ここから処理・データのまとまりを開始する。
    {
        // 番号や回数を1つ進める、または戻す。
        ++resolved;
        // 恐怖度を増減し、0〜100に収める。
        AddFear(-5);
        // 2つの値の大きい方を選ぶ。
        abnormal = std::max(0.0f, abnormal - 20);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Clock関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    std::wstring Clock() const
    // ここから処理・データのまとまりを開始する。
    {
        // minuteという名前の作業用データを用意する。右辺の値を初期値として設定する。
        int minute = static_cast<int>(elapsed);
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        wchar_t text[32];
        // swprintf_sを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        swprintf_s(text, L"AM %d:%02d", minute / 60, minute % 60);
        // 計算した text を呼び出し元へ返す。
        return text;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
};
