// 【このファイルの役割】勤務・異変・恐怖の進行。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "../World/Stage.h" から読み込む。
#include "../World/Stage.h"
// このファイルで使用する宣言を "TensionSettings.h" から読み込む。
#include "TensionSettings.h"
// このファイルで使用する宣言を <cstdint> から読み込む。
#include <cstdint>
// このファイルで使用する宣言を <limits> から読み込む。
#include <limits>
// このファイルで使用する宣言を <numeric> から読み込む。
#include <numeric>
// このファイルで使用する宣言を <random> から読み込む。
#include <random>
// このファイルで使用する宣言を <string> から読み込む。
#include <string>

// ゲームの進行だけを管理する。Windows入力・描画APIを持たず、テストでも同じ処理を使う。
// 関連する値や処理、状態の名前をひとつの型として定義する。
class RepairMission
// ここから処理・データのまとまりを開始する。
{
    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // 関連する値や処理、状態の名前をひとつの型として定義する。
    struct Terminal
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        const wchar_t *name;
        // bodyという名前の作業用データを用意する。後続の処理でこの値を利用する。
        size_t body, screen;
        // repairedという名前の作業用データを用意する。右辺の値を初期値として設定する。
        bool repaired = false;
        // ここまでで処理・データのまとまりを閉じる。
    };
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::array<Terminal, 4> terminals{};
    // focusedという名前の作業用データを用意する。右辺の値を初期値として設定する。
    int focused = -1;
    // 操作の進捗を用意する。右辺の値を初期値として設定する。
    float progress = 0;
    // escapedという名前の作業用データを用意する。右辺の値を初期値として設定する。
    bool escaped = false;
    // 足音を聞いて「続けるか逃げるか」を判断する時間。長いほどその場に留まる危険が増す。
    // RepairSecondsという名前の作業用データを用意する。右辺の値を初期値として設定する。
    static constexpr float RepairSeconds = TensionSettings::RepairSeconds;
    // Reachという名前の作業用データを用意する。右辺の値を初期値として設定する。
    static constexpr float Reach = 2.7f;
    // 関連する値や処理、状態の名前をひとつの型として定義する。
    struct Placement
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        const wchar_t *name;
        // 位置を用意する。後続の処理でこの値を利用する。
        DirectX::XMFLOAT3 position;
        // ここまでで処理・データのまとまりを閉じる。
    };
    // 自由な座標へ乱数で置くと、壁の中や家具の裏に出るため、安全な地点を抽選する。
    // 各候補は別の部屋。正面は-Z方向で、1.5m手前に立って操作できるようにしている。
    // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
    inline static const std::array<Placement, 8> Candidates{
        {{L"研究室", {4, 1.15f, 20.5f}},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {L"倉庫", {21, 1.15f, 20.5f}},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {L"電源室", {9, 1.15f, 34.5f}},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {L"医務室", {53, 1.15f, 23}},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {L"休憩室", {52, 1.15f, 35}},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {L"資料室", {53, 1.15f, 50}},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {L"会議室", {35, 1.15f, 52}},
         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
         {L"サーバー室", {9, 1.15f, 53}}}};
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::array<int, 3> placements{{-1, -1, -1}};

    // 通常はOS由来の乱数。テストではseedを指定して同じ抽選を再現できる。
    // RepairMissionを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    explicit RepairMission(Stage &stage, std::uint32_t seed = std::random_device{}());
    // Completed関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    int Completed() const;
    // trueなら色が変わったので、呼び出し側でGPUのステージデータを更新する。
    // Update関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool Update(Stage &stage, DirectX::XMFLOAT3 eye, DirectX::XMFLOAT3 direction, bool held, float seconds);
    // Reset関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Reset(Stage &stage);
    // Status関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    std::wstring Status() const;

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::mt19937 random;
    // Addを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Terminal Add(Stage &stage, const wchar_t *name, DirectX::XMFLOAT3 position);
    // スラブ法：視線が箱の各軸の範囲に入る時刻を重ね合わせる。
    // 最初に当たった箱を採用するので、近くても壁や家具越しには修復できない。
    // Hit関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    static float Hit(DirectX::XMFLOAT3 origin, DirectX::XMFLOAT3 direction, const StageBox &box);
    // FindTarget関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    int FindTarget(const Stage &stage, DirectX::XMFLOAT3 eye, DirectX::XMFLOAT3 direction) const;
    // ここまでで処理・データのまとまりを閉じる。
};
