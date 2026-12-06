// 【このファイルの役割】勤務・異変・恐怖の進行。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "../World/Stage.h"
#include "TensionSettings.h"
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <string>

// ゲームの進行だけを管理する。Windows入力・描画APIを持たず、テストでも同じ処理を使う。
class RepairMission
{
  public:
    struct Terminal
    {
        const wchar_t *name;
        size_t body, screen;
        bool repaired = false;
    };
    std::array<Terminal, 4> terminals{};
    int focused = -1;
    float progress = 0;
    bool escaped = false;
    // 足音を聞いて「続けるか逃げるか」を判断する時間。長いほどその場に留まる危険が増す。
    static constexpr float RepairSeconds = TensionSettings::RepairSeconds;
    static constexpr float Reach = 2.7f;
    struct Placement
    {
        const wchar_t *name;
        // 位置を用意する。後続の処理でこの値を利用する。
        DirectX::XMFLOAT3 position;
    };
    // 自由な座標へ乱数で置くと、壁の中や家具の裏に出るため、安全な地点を抽選する。
    // 各候補は別の部屋。正面は-Z方向で、1.5m手前に立って操作できるようにしている。
    inline static const std::array<Placement, 8> Candidates{
        {{L"研究室", {4, 1.15f, 20.5f}},
         {L"倉庫", {21, 1.15f, 20.5f}},
         {L"電源室", {9, 1.15f, 34.5f}},
         {L"医務室", {53, 1.15f, 23}},
         {L"休憩室", {52, 1.15f, 35}},
         {L"資料室", {53, 1.15f, 50}},
         {L"会議室", {35, 1.15f, 52}},
         {L"サーバー室", {9, 1.15f, 53}}}};
    std::array<int, 3> placements{{-1, -1, -1}};

    // 通常はOS由来の乱数。テストではseedを指定して同じ抽選を再現できる。
    explicit RepairMission(Stage &stage, std::uint32_t seed = std::random_device{}());
    int Completed() const;
    // trueなら色が変わったので、呼び出し側でGPUのステージデータを更新する。
    bool Update(Stage &stage, DirectX::XMFLOAT3 eye, DirectX::XMFLOAT3 direction, bool held, float seconds);
    void Reset(Stage &stage);
    std::wstring Status() const;

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    std::mt19937 random;
    Terminal Add(Stage &stage, const wchar_t *name, DirectX::XMFLOAT3 position);
    // スラブ法：視線が箱の各軸の範囲に入る時刻を重ね合わせる。
    // 最初に当たった箱を採用するので、近くても壁や家具越しには修復できない。
    static float Hit(DirectX::XMFLOAT3 origin, DirectX::XMFLOAT3 direction, const StageBox &box);
    int FindTarget(const Stage &stage, DirectX::XMFLOAT3 eye, DirectX::XMFLOAT3 direction) const;
};
