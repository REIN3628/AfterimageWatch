// 【このファイルの役割】以前の互換用コード。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 【注意】旧版の実装です。現在の編集対象はWorld・Graphics・Gameplay・Tests内の同名ファイルです。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "Stage.h" から読み込む。
#include "Stage.h"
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
    // RepairSecondsという名前の作業用データを用意する。右辺の値を初期値として設定する。
    static constexpr float RepairSeconds = 2.5f;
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
    explicit RepairMission(Stage &stage, std::uint32_t seed = std::random_device{}()) : random(seed)
    // ここから処理・データのまとまりを開始する。
    {
        // terminals[0]を、右辺の値へ更新する。
        terminals[0] = Add(stage, L"研究室", {4, 1.15f, 20.5f});
        // terminals[1]を、右辺の値へ更新する。
        terminals[1] = Add(stage, L"倉庫", {21, 1.15f, 20.5f});
        // terminals[2]を、右辺の値へ更新する。
        terminals[2] = Add(stage, L"電源室", {9, 1.15f, 34.5f});
        // terminals[3]を、右辺の値へ更新する。
        terminals[3] = Add(stage, L"出口", {15.75f, 1.15f, 37.2f});
        // 状態を開始時の値へ戻す。
        Reset(stage);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Completed関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    int Completed() const
    // ここから処理・データのまとまりを開始する。
    {
        // countという名前の作業用データを用意する。右辺の値を初期値として設定する。
        int count = 0;
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int i = 0; i < 3; ++i)
            // 条件 (terminals[i].repaired) が成立すると、続く処理へ進む。
            if (terminals[i].repaired)
                // 番号や回数を1つ進める、または戻す。
                ++count;
        // 計算した count を呼び出し元へ返す。
        return count;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // trueなら色が変わったので、呼び出し側でGPUのステージデータを更新する。
    // Update関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool Update(Stage &stage, DirectX::XMFLOAT3 eye, DirectX::XMFLOAT3 direction, bool held, float seconds)
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (escaped) が成立すると、続く処理へ進む。
        if (escaped)
            // 計算した false を呼び出し元へ返す。
            return false;
        // nextという名前の作業用データを用意する。右辺の値を初期値として設定する。
        int next = FindTarget(stage, eye, direction);
        // 条件 (next != focused) が成立すると、続く処理へ進む。
        if (next != focused)
            // 操作の進捗を、右辺の値へ更新する。
            progress = 0; // 別の装置へ進捗を持ち越さない。
        // focusedを、右辺の値へ更新する。
        focused = next;
        // 条件 (!held || focused < 0) が成立すると、続く処理へ進む。
        if (!held || focused < 0)
        // ここから処理・データのまとまりを開始する。
        {
            // 操作の進捗を、右辺の値へ更新する。
            progress = 0;
            // 計算した false を呼び出し元へ返す。
            return false;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 条件 (focused == 3) が成立すると、続く処理へ進む。
        if (focused == 3)
        // ここから処理・データのまとまりを開始する。
        {
            // 操作の進捗を、右辺の値へ更新する。
            progress = 0;
            // 条件 (Completed() == 3) が成立すると、続く処理へ進む。
            if (Completed() == 3)
                // escapedを、右辺の値へ更新する。
                escaped = true;
            // 計算した false を呼び出し元へ返す。
            return false;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 条件 (terminals[focused].repaired) が成立すると、続く処理へ進む。
        if (terminals[focused].repaired)
        // ここから処理・データのまとまりを開始する。
        {
            // 操作の進捗を、右辺の値へ更新する。
            progress = 0;
            // 計算した false を呼び出し元へ返す。
            return false;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 値を指定した最小値から最大値の範囲へ収める。
        progress = std::min(RepairSeconds, progress + std::clamp(seconds, 0.0f, .05f));
        // 条件 (progress < RepairSeconds) が成立すると、続く処理へ進む。
        if (progress < RepairSeconds)
            // 計算した false を呼び出し元へ返す。
            return false;
        // terminals[focused].repairedを、右辺の値へ更新する。
        terminals[focused].repaired = true;
        // 操作の進捗を、右辺の値へ更新する。
        progress = 0;
        // stage.boxes[terminals[focused].screen].colorを、右辺の値へ更新する。
        stage.boxes[terminals[focused].screen].color = {.12f, .9f, .35f};
        // 条件 (Completed() == 3) が成立すると、続く処理へ進む。
        if (Completed() == 3)
            // stage.boxes[terminals[3].screen].colorを、右辺の値へ更新する。
            stage.boxes[terminals[3].screen].color = {.12f, .9f, .35f};
        // 計算した true を呼び出し元へ返す。
        return true;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Reset関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Reset(Stage &stage)
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        std::array<int, 8> order{};
        // std::iotaを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        std::iota(order.begin(), order.end(), 0);
        // 要素の順番をランダムに並べ替える。
        std::shuffle(order.begin(), order.end(), random);
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        std::array<int, 3> next{{order[0], order[1], order[2]}};
        // oldSetという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto oldSet = placements, newSet = next;
        // std::sortを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        std::sort(oldSet.begin(), oldSet.end());
        // std::sortを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        std::sort(newSet.begin(), newSet.end());
        // 同じ3室が連続した場合だけ、未選択の候補と交換する。
        // アプリを閉じて再起動した場合は前回の抽選を保存していないため、一致する可能性はある。
        // 条件 (oldSet == newSet) が成立すると、続く処理へ進む。
        if (oldSet == newSet)
            // next[2]を、右辺の値へ更新する。
            next[2] = order[3];
        // placementsを、右辺の値へ更新する。
        placements = next;
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int i = 0; i < 3; ++i)
        // ここから処理・データのまとまりを開始する。
        {
            // candidateという名前の作業用データを用意する。右辺の値を初期値として設定する。
            const auto &candidate = Candidates[placements[i]];
            // terminalという名前の作業用データを用意する。右辺の値を初期値として設定する。
            auto &terminal = terminals[i];
            // terminal.nameを、右辺の値へ更新する。
            terminal.name = candidate.name;
            // stage.boxes[terminal.body].positionを、右辺の値へ更新する。
            stage.boxes[terminal.body].position = candidate.position;
            // screenPositionという名前の作業用データを用意する。右辺の値を初期値として設定する。
            auto screenPosition = candidate.position;
            // screenPosition.yを、右辺の値だけ増やす。
            screenPosition.y += .35f;
            // screenPosition.zを、右辺の値だけ減らす。
            screenPosition.z -= .215f;
            // stage.boxes[terminal.screen].positionを、右辺の値へ更新する。
            stage.boxes[terminal.screen].position = screenPosition;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 箱を追加し直さず既存の番号を使う。Rのたびに古い端末やColliderが残るのを防ぐ。
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (auto &terminal : terminals)
        // ここから処理・データのまとまりを開始する。
        {
            // terminal.repairedを、右辺の値へ更新する。
            terminal.repaired = false;
            // stage.boxes[terminal.screen].colorを、右辺の値へ更新する。
            stage.boxes[terminal.screen].color = {1, .25f, .06f};
            // ここまでで処理・データのまとまりを閉じる。
        }
        // focusedを、右辺の値へ更新する。
        focused = -1;
        // 操作の進捗を、右辺の値へ更新する。
        progress = 0;
        // escapedを、右辺の値へ更新する。
        escaped = false;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Status関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    std::wstring Status() const
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (escaped) が成立すると、続く処理へ進む。
        if (escaped)
            // 計算した L"脱出成功！ R：もう一度 / Esc：終了" を呼び出し元へ返す。
            return L"脱出成功！ R：もう一度 / Esc：終了";
        // textという名前の作業用データを用意する。右辺の値を初期値として設定する。
        std::wstring text = L"修復 " + std::to_wstring(Completed()) + L"/3 | ";
        // 条件 (focused < 0) が成立すると、続く処理へ進む。
        if (focused < 0)
            // 計算した text + (Completed() == 3 ? L"廊下の奥の出口端末へ" を呼び出し元へ返す。
            return text +
                   (Completed() == 3
                        ? L"廊下の奥の出口端末へ"
                        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                        : L"各部屋の橙色の端末へ近づき、画面中央で狙う");
        // textを、右辺の値だけ増やす。
        text += terminals[focused].name;
        // 条件 (focused == 3) が成立すると、続く処理へ進む。
        if (focused == 3)
            // 計算した text + (Completed() == 3 ? L"：Eで脱出" : L"：ロック中。3か所の修復が必要") を呼び出し元へ返す。
            return text + (Completed() == 3 ? L"：Eで脱出" : L"：ロック中。3か所の修復が必要");
        // 条件 (terminals[focused].repaired) が成立すると、続く処理へ進む。
        if (terminals[focused].repaired)
            // 計算した text + L"：修復済み" を呼び出し元へ返す。
            return text + L"：修復済み";
        // 計算した text + L"：E長押しで修復 " + を呼び出し元へ返す。
        return text + L"：E長押しで修復 " +
               // std::to_wstringを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
               std::to_wstring(static_cast<int>(progress / RepairSeconds * 100)) + L"%";
        // ここまでで処理・データのまとまりを閉じる。
    }

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::mt19937 random;
    // Addを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Terminal Add(Stage &stage, const wchar_t *name, DirectX::XMFLOAT3 position)
    // ここから処理・データのまとまりを開始する。
    {
        // bodyという名前の作業用データを用意する。右辺の値を初期値として設定する。
        size_t body = stage.boxes.size();
        // 要素を配列の末尾へ追加する。
        stage.boxes.push_back({position, {.85f, 1.8f, .4f}, {.10f, .14f, .17f}, 0, true});
        // screenという名前の作業用データを用意する。右辺の値を初期値として設定する。
        size_t screen = stage.boxes.size();
        // position.yを、右辺の値だけ増やす。
        position.y += .35f;
        // position.zを、右辺の値だけ減らす。
        position.z -= .215f;
        // 要素を配列の末尾へ追加する。
        stage.boxes.push_back({position, {.60f, .45f, .035f}, {1, .25f, .06f}, 1, false});
        // 計算した {name, body, screen, false} を呼び出し元へ返す。
        return {name, body, screen, false};
        // ここまでで処理・データのまとまりを閉じる。
    }
    // スラブ法：視線が箱の各軸の範囲に入る時刻を重ね合わせる。
    // 最初に当たった箱を採用するので、近くても壁や家具越しには修復できない。
    // Hit関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    static float Hit(DirectX::XMFLOAT3 origin, DirectX::XMFLOAT3 direction, const StageBox &box)
    // ここから処理・データのまとまりを開始する。
    {
        // oという名前の作業用データを用意する。右辺の値を初期値として設定する。
        const float o[] = {origin.x, origin.y, origin.z}, d[] = {direction.x, direction.y, direction.z};
        // pという名前の作業用データを用意する。右辺の値を初期値として設定する。
        const float p[] = {box.position.x, box.position.y, box.position.z},
                    // s[]を、右辺の値へ更新する。
            s[] = {box.size.x, box.size.y, box.size.z};
        // enterDistanceという名前の作業用データを用意する。右辺の値を初期値として設定する。
        float enterDistance = 0, leaveDistance = Reach;
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int axis = 0; axis < 3; ++axis)
        // ここから処理・データのまとまりを開始する。
        {
            // minimumという名前の作業用データを用意する。右辺の値を初期値として設定する。
            float minimum = p[axis] - s[axis] * .5f, maximum = p[axis] + s[axis] * .5f;
            // 条件 (std::abs(d[axis]) < .00001f) が成立すると、続く処理へ進む。
            if (std::abs(d[axis]) < .00001f)
            // ここから処理・データのまとまりを開始する。
            {
                // 条件 (o[axis] < minimum || o[axis] > maximum) が成立すると、続く処理へ進む。
                if (o[axis] < minimum || o[axis] > maximum)
                    // 計算した -1 を呼び出し元へ返す。
                    return -1;
                // 今回の繰り返しをここで終え、次の要素へ進む。
                continue;
                // ここまでで処理・データのまとまりを閉じる。
            }
            // aという名前の作業用データを用意する。右辺の値を初期値として設定する。
            float a = (minimum - o[axis]) / d[axis], b = (maximum - o[axis]) / d[axis];
            // 条件 (a > b) が成立すると、続く処理へ進む。
            if (a > b)
                // std::swapを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                std::swap(a, b);
            // 2つの値の大きい方を選ぶ。
            enterDistance = std::max(enterDistance, a);
            // 2つの値の小さい方を選ぶ。
            leaveDistance = std::min(leaveDistance, b);
            // 条件 (enterDistance > leaveDistance) が成立すると、続く処理へ進む。
            if (enterDistance > leaveDistance)
                // 計算した -1 を呼び出し元へ返す。
                return -1;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 計算した enterDistance を呼び出し元へ返す。
        return enterDistance;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // FindTarget関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    int FindTarget(const Stage &stage, DirectX::XMFLOAT3 eye, DirectX::XMFLOAT3 direction) const
    // ここから処理・データのまとまりを開始する。
    {
        // nearestという名前の作業用データを用意する。右辺の値を初期値として設定する。
        float nearest = Reach;
        // boxIndexという名前の作業用データを用意する。右辺の値を初期値として設定する。
        size_t boxIndex = stage.boxes.size();
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (size_t i = 0; i < stage.boxes.size(); ++i)
        // ここから処理・データのまとまりを開始する。
        {
            // 対象までの距離を用意する。右辺の値を初期値として設定する。
            float distance = Hit(eye, direction, stage.boxes[i]);
            // 条件 (distance >= 0 && distance < nearest) が成立すると、続く処理へ進む。
            if (distance >= 0 && distance < nearest)
            // ここから処理・データのまとまりを開始する。
            {
                // nearestを、右辺の値へ更新する。
                nearest = distance;
                // boxIndexを、右辺の値へ更新する。
                boxIndex = i;
                // ここまでで処理・データのまとまりを閉じる。
            }
            // ここまでで処理・データのまとまりを閉じる。
        }
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int i = 0; i < 4; ++i)
            // 条件 (terminals[i].body == boxIndex || terminals[i].screen == boxIndex) が成立すると、続く処理へ進む。
            if (terminals[i].body == boxIndex || terminals[i].screen == boxIndex)
                // 計算した i を呼び出し元へ返す。
                return i;
        // 計算した -1 を呼び出し元へ返す。
        return -1;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
};
