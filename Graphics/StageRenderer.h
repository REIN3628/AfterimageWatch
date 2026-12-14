// 【このファイルの役割】DirectXによる描画。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// DirectX専用の描画処理。Stage.hの箱を三角形へ変換し、一括でGPUへ送る。
// 初心者向けに外部モデルや画像を使わず、HLSLはStageShader.hにまとめている。
#include "../World/Stage.h"
#include <d3d11.h>
#include <d3d11_1.h>
#include <d3dcompiler.h>
#include <fstream>
#include <stdexcept>
#include <string>
#include <wrl/client.h>

// 型や名前を短く記述できるようにする。
using Microsoft::WRL::ComPtr;
// 型や名前を短く記述できるようにする。
using namespace DirectX;
// ビルド時に必要なライブラリをリンカーへ指定する。
#pragma comment(lib, "d3d11.lib")
// ビルド時に必要なライブラリをリンカーへ指定する。
#pragma comment(lib, "dxgi.lib")
// ビルド時に必要なライブラリをリンカーへ指定する。
#pragma comment(lib, "d3dcompiler.lib")

inline void Check(HRESULT result)
{
    if (FAILED(result))
        // 処理の失敗を例外として通知し、通常の処理を中断する。
        throw std::runtime_error("DirectX failed: " + std::to_string(static_cast<unsigned long>(result)));
}

class Renderer
{
    struct Vertex
    {
        // 位置を用意する。後続の処理でこの値を利用する。
        XMFLOAT3 position, normal;
        // 色を用意する。後続の処理でこの値を利用する。
        XMFLOAT4 color;
    };
    struct Frame
    {
        XMFLOAT4X4 viewProjection;
        // プレイヤーの視点位置を用意する。後続の処理でこの値を利用する。
        XMFLOAT4 eye, forwardLight, modelOffset, atmosphere;
    };
    Frame lastFrame{};
    ComPtr<ID3D11Buffer> enemyVertices;
    UINT enemyCount = 0;
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IDXGISwapChain> swapChain;
    ComPtr<ID3D11RenderTargetView> target;
    ComPtr<ID3D11DepthStencilView> depth;
    ComPtr<ID3D11VertexShader> vertexShader;
    ComPtr<ID3D11PixelShader> pixelShader;
    ComPtr<ID3D11InputLayout> layout;
    ComPtr<ID3D11Buffer> vertices, constants;
    ComPtr<ID3D11RasterizerState> rasterizer;
    UINT vertexCount = 0, width = 1280, height = 720;
    // ポストエフェクト用：3Dを描く画面サイズの画像（シーンテクスチャ）と、それを画面へ貼り直すシェーダー。
    ComPtr<ID3D11Texture2D> sceneTexture;
    ComPtr<ID3D11RenderTargetView> sceneTarget;
    ComPtr<ID3D11ShaderResourceView> sceneView;
    ComPtr<ID3D11VertexShader> postVertexShader;
    ComPtr<ID3D11PixelShader> postPixelShader;
    ComPtr<ID3D11Buffer> postConstants;
    ComPtr<ID3D11SamplerState> postSampler;
    bool scenePending = false; // シーン画像へ描いたが、まだ画面へ貼っていない状態

  public:
    float roomLight = 1;
    float fogDistance = 12, exposure = 1.2f;
    // 画面全体の後処理（Graphics/PostShader.h）の設定。GameAppとタイトル画面が毎フレーム値を入れる。
    struct PostSettings
    {
        bool enabled = true; // falseなら従来どおり画面へ直接描く（比較用）
        float vignette = 1, grain = 1, aberration = 1, distortion = 1; // 各効果の強さ。0で無効
        float fear = 0;   // 恐怖度 0〜1。大きいほど効果が強くなる
        float camera = 0; // 監視カメラ映像の効果 0〜1。0なら通常の視点
        float scare = -1; // ジャンプスケアの進行 0〜1。負の値なら表示しない
    } post;
    // 3Dの描画がすべて終わった後、HUDや文字を描く前に呼ぶ。シーン画像に効果をかけて画面へ描く。
    void PostProcess();
    bool Project(DirectX::XMFLOAT3 world, DirectX::XMFLOAT2& screen) const;
    ID3D11Device *Device()
    {
        return device.Get();
    }
    ID3D11DeviceContext *Context()
    {
        return context.Get();
    }
    void BindHudSize();
    void DrawEnemy(XMFLOAT3 position, float yaw);
    void RefreshStage(const Stage &stage)
    {
        // 状態を開始時の値へ戻す。
        vertices.Reset();
        BuildMesh(stage);
    }

    // HUDの四角とバー。文字の説明はウィンドウタイトルへ表示する。
    void DrawMissionHUD(int completed, float progress, bool focused, bool escaped, bool failed = false);
    void Initialize(HWND window, const Stage &stage, bool software = false);
    void Resize(UINT w, UINT h);
    void Draw(XMFLOAT3 position, float yaw, float pitch, bool flashlight);
    void Present(bool vsync = true)
    {
        // PostProcessを呼び忘れても画面が真っ黒にならないよう、未処理なら先に貼る。
        if (scenePending)
            PostProcess();
        // 描画した画像をウィンドウへ表示する。
        Check(swapChain->Present(vsync ? 1 : 0, 0));
    }

    // 自動検証用：画面表示を操作せず、描画済みのバックバッファをBMPへ保存する。
    void SavePreview(const char *path);

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    ComPtr<ID3DBlob> Compile(const char *entry, const char *profile);
    ComPtr<ID3DBlob> CompilePost(const char *entry, const char *profile);
    void CreateTarget();
    void BuildMesh(const Stage &stage);
};
