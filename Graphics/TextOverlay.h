// 【このファイルの役割】DirectXによる描画。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// このファイルで使用する宣言を "StageRenderer.h" から読み込む。
#include "StageRenderer.h"
// 日本語のHUDをImGuiで描く。文字はフォント画像を使い回すため毎フレームの画像生成が不要。
// 関連する値や処理、状態の名前をひとつの型として定義する。
class TextOverlay
// ここから処理・データのまとまりを開始する。
{
    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // Initialize関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Initialize(ID3D11Device *)
    // ここから処理・データのまとまりを開始する。
    {
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Draw関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Draw(ID3D11DeviceContext *, const std::wstring &top, const std::wstring &bottom,
              // centerという名前の作業用データを用意する。後続の処理でこの値を利用する。
              const std::wstring &center, float fear, bool camera, float time);
    // ここまでで処理・データのまとまりを閉じる。
};
