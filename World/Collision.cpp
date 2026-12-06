// 【このファイルの役割】ステージの配置と衝突。
#include "Collision.h"
bool ClearSight(const Stage &stage, DirectX::XMFLOAT3 from, DirectX::XMFLOAT3 to)
{
    float origin[] = {from.x, from.y, from.z}, delta[] = {to.x - from.x, to.y - from.y, to.z - from.z};
    for (const auto &box : stage.boxes)
    {
        if (!box.solid)
            continue;
        float center[] = {box.position.x, box.position.y, box.position.z},
            size[] = {box.size.x, box.size.y, box.size.z};
        float enter = 0, leave = 1;
        bool intersects = true;
        for (int axis = 0; axis < 3; ++axis)
        {
            float low = center[axis] - size[axis] * .5f, high = center[axis] + size[axis] * .5f;
            if (std::abs(delta[axis]) < .00001f)
            {
                if (origin[axis] < low || origin[axis] > high)
                {
                    intersects = false;
                    break;
                    //
                }
            }
            // 直前の条件が成立しなかった場合の処理を行う。
            else
            {
                float a = (low - origin[axis]) / delta[axis], b = (high - origin[axis]) / delta[axis];
                if (a > b)
                    std::swap(a, b);
                enter = std::max(enter, a);
                leave = std::min(leave, b);
                if (enter > leave)
                {
                    intersects = false;
                    break;
                }
            }
        }
        if (intersects && leave > .001f && enter < .999f)
            return false;
    }
    return true;
}
