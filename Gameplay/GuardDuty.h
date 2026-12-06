#pragma once
#include "../World/BuildingSystems.h"

// 警備業務の進捗だけを管理する 描画やキー入力を持たせずテストしやすくする
class GuardDuty
{
public:
    // 【調整】点検場所は通路上に置く 座標変更後は --capture で到達可能性を確認する
    inline static const std::array<DirectX::XMFLOAT3, 3> Points{{
        {15.75f, 1.2f, 22.5f}, {15.75f, 1.2f, 34.5f}, {47.25f, 1.2f, 40.5f}}};
    inline static const std::array<const wchar_t*, 3> Names{{L"中央廊下の施錠確認", L"電気室前の設備確認", L"東廊下の避難経路確認"}};
    std::array<bool, 3> checked{};
    int Count() const { return static_cast<int>(std::count(checked.begin(), checked.end(), true)); }
    bool Ready() const { return Count() == 3; }
    int Focus(const Stage& stage, DirectX::XMFLOAT3 eye) const
    {
        for (int i = 0; i < 3; ++i)
            if (!checked[i] && BuildingSystems::Distance(eye, Points[i]) < 1.9f && ClearSight(stage, eye, Points[i]))
                return i;
        return -1;
    }
    std::wstring Journal(int pending, bool filed) const
    {
        std::wstring text = L"巡回記録\n";
        for (int i = 0; i < 3; ++i) text += std::wstring(checked[i] ? L"確認済  " : L"未確認  ") + Names[i] + L"\n";
        text += L"未処理の異変 " + std::to_wstring(pending) + L"件\n";
        text += filed ? L"報告済  朝6時まで警戒を継続" : L"点検後に監視端末で G を押して報告";
        return text;
    }
};
