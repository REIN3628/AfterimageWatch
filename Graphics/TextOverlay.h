// 【このファイルの役割】DirectXによる描画。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include "StageRenderer.h"
// 日本語のHUDをImGuiで描く。文字はフォント画像を使い回すため毎フレームの画像生成が不要。
class TextOverlay
{
  public:
    void Initialize(ID3D11Device *)
    {
    }
    void Draw(ID3D11DeviceContext *, const std::wstring &top, const std::wstring &bottom,
              const std::wstring &center, float fear, bool camera, float time, float repair = 0);
};
