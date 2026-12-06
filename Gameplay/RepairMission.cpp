// 【このファイルの役割】勤務・異変・恐怖の進行。
// 実装。役割と変更点は対応するヘッダーのコメントを参照。
#include "RepairMission.h"

RepairMission::RepairMission(Stage &stage, std::uint32_t seed) : random(seed)
{
    terminals[0] = Add(stage, L"研究室", {4, 1.15f, 20.5f});
    terminals[1] = Add(stage, L"倉庫", {21, 1.15f, 20.5f});
    terminals[2] = Add(stage, L"電源室", {9, 1.15f, 34.5f});
    terminals[3] = Add(stage, L"出口", {15.75f, 1.15f, 37.2f});
    // 状態を開始時の値へ戻す。
    Reset(stage);
}

int RepairMission::Completed() const
{
    int count = 0;
    for (int i = 0; i < 3; ++i)
        if (terminals[i].repaired)
            // 番号や回数を1つ進める、または戻す。
            ++count;
    return count;
}

bool RepairMission::Update(Stage &stage, DirectX::XMFLOAT3 eye, DirectX::XMFLOAT3 direction, bool held,
                           // 今回進める時間（秒）を用意する。後続の処理でこの値を利用する。
                           float seconds)
{
    if (escaped)
        return false;
    int next = FindTarget(stage, eye, direction);
    if (next != focused)
        progress = 0; // 別の装置へ進捗を持ち越さない。
    focused = next;
    if (!held || focused < 0)
    {
        progress = 0;
        return false;
    }
    if (focused == 3)
    {
        progress = 0;
        if (Completed() == 3)
            escaped = true;
        return false;
    }
    if (terminals[focused].repaired)
    {
        progress = 0;
        return false;
    }
    // 値を指定した最小値から最大値の範囲へ収める。
    progress = std::min(RepairSeconds, progress + std::clamp(seconds, 0.0f, .05f));
    if (progress < RepairSeconds)
        return false;
    terminals[focused].repaired = true;
    progress = 0;
    stage.boxes[terminals[focused].screen].color = {.12f, .9f, .35f};
    if (Completed() == 3)
        stage.boxes[terminals[3].screen].color = {.12f, .9f, .35f};
    return true;
}

void RepairMission::Reset(Stage &stage)
{
    std::array<int, 8> order{};
    std::iota(order.begin(), order.end(), 0);
    // 要素の順番をランダムに並べ替える。
    std::shuffle(order.begin(), order.end(), random);
    std::array<int, 3> next{{order[0], order[1], order[2]}};
    auto oldSet = placements, newSet = next;
    std::sort(oldSet.begin(), oldSet.end());
    std::sort(newSet.begin(), newSet.end());
    // 同じ3室が連続した場合だけ、未選択の候補と交換する。
    // アプリを閉じて再起動した場合は前回の抽選を保存していないため、一致する可能性はある。
    if (oldSet == newSet)
        next[2] = order[3];
    placements = next;
    for (int i = 0; i < 3; ++i)
    {
        const auto &candidate = Candidates[placements[i]];
        auto &terminal = terminals[i];
        terminal.name = candidate.name;
        stage.boxes[terminal.body].position = candidate.position;
        auto screenPosition = candidate.position;
        // screenPosition.yを、右辺の値だけ増やす。
        screenPosition.y += .35f;
        // screenPosition.zを、右辺の値だけ減らす。
        screenPosition.z -= .215f;
        stage.boxes[terminal.screen].position = screenPosition;
    }
    // 箱を追加し直さず既存の番号を使う。Rのたびに古い端末やColliderが残るのを防ぐ。
    for (auto &terminal : terminals)
    {
        terminal.repaired = false;
        stage.boxes[terminal.screen].color = {1, .25f, .06f};
    }
    focused = -1;
    progress = 0;
    escaped = false;
}

std::wstring RepairMission::Status() const
{
    if (escaped)
        return L"脱出成功！ R：もう一度 / Esc：終了";
    std::wstring text = L"修復 " + std::to_wstring(Completed()) + L"/3 | ";
    if (focused < 0)
        return text +
               (Completed() == 3 ? L"廊下の奥の出口端末へ" : L"各部屋の橙色の端末へ近づき、画面中央で狙う");
    // textを、右辺の値だけ増やす。
    text += terminals[focused].name;
    if (focused == 3)
        return text + (Completed() == 3 ? L"：Eで脱出" : L"：ロック中。3か所の修復が必要");
    if (terminals[focused].repaired)
        return text + L"：修復済み";
    return text + L"：E長押しで修復 " + std::to_wstring(static_cast<int>(progress / RepairSeconds * 100)) +
           L"%";
}

RepairMission::Terminal RepairMission::Add(Stage &stage, const wchar_t *name, DirectX::XMFLOAT3 position)
{
    size_t body = stage.boxes.size();
    // 要素を配列の末尾へ追加する。
    stage.boxes.push_back({position, {.85f, 1.8f, .4f}, {.10f, .14f, .17f}, 0, true});
    size_t screen = stage.boxes.size();
    // position.yを、右辺の値だけ増やす。
    position.y += .35f;
    // position.zを、右辺の値だけ減らす。
    position.z -= .215f;
    // 要素を配列の末尾へ追加する。
    stage.boxes.push_back({position, {.60f, .45f, .035f}, {1, .25f, .06f}, 1, false});
    return {name, body, screen, false};
}

float RepairMission::Hit(DirectX::XMFLOAT3 origin, DirectX::XMFLOAT3 direction, const StageBox &box)
{
    const float o[] = {origin.x, origin.y, origin.z}, d[] = {direction.x, direction.y, direction.z};
    const float p[] = {box.position.x, box.position.y, box.position.z},
        s[] = {box.size.x, box.size.y, box.size.z};
    float enterDistance = 0, leaveDistance = Reach;
    for (int axis = 0; axis < 3; ++axis)
    {
        float minimum = p[axis] - s[axis] * .5f, maximum = p[axis] + s[axis] * .5f;
        if (std::abs(d[axis]) < .00001f)
        {
            if (o[axis] < minimum || o[axis] > maximum)
                return -1;
            continue;
        }
        float a = (minimum - o[axis]) / d[axis], b = (maximum - o[axis]) / d[axis];
        if (a > b)
            std::swap(a, b);
        enterDistance = std::max(enterDistance, a);
        leaveDistance = std::min(leaveDistance, b);
        if (enterDistance > leaveDistance)
            return -1;
    }
    return enterDistance;
}

int RepairMission::FindTarget(const Stage &stage, DirectX::XMFLOAT3 eye, DirectX::XMFLOAT3 direction) const
{
    float nearest = Reach;
    size_t boxIndex = stage.boxes.size();
    for (size_t i = 0; i < stage.boxes.size(); ++i)
    {
        float distance = Hit(eye, direction, stage.boxes[i]);
        if (distance >= 0 && distance < nearest)
        {
            nearest = distance;
            boxIndex = i;
        }
    }
    for (int i = 0; i < 4; ++i)
        if (terminals[i].body == boxIndex || terminals[i].screen == boxIndex)
            return i;
    return -1;
}
