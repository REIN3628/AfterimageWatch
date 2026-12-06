// 【このファイルの役割】DirectXによる描画。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// DirectX専用の描画処理。Stage.hの箱を三角形へ変換し、一括でGPUへ送る。
// 初心者向けに外部モデルや画像を使わず、HLSLはStageShader.hにまとめている。
// このファイルで使用する宣言を "../World/Stage.h" から読み込む。
#include "../World/Stage.h"
// このファイルで使用する宣言を <d3d11.h> から読み込む。
#include <d3d11.h>
// このファイルで使用する宣言を <d3d11_1.h> から読み込む。
#include <d3d11_1.h>
// このファイルで使用する宣言を <d3dcompiler.h> から読み込む。
#include <d3dcompiler.h>
// このファイルで使用する宣言を <fstream> から読み込む。
#include <fstream>
// このファイルで使用する宣言を <stdexcept> から読み込む。
#include <stdexcept>
// このファイルで使用する宣言を <string> から読み込む。
#include <string>
// このファイルで使用する宣言を <wrl/client.h> から読み込む。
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

// Check関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
inline void Check(HRESULT result)
// ここから処理・データのまとまりを開始する。
{
    // 条件 (FAILED(result)) が成立すると、続く処理へ進む。
    if (FAILED(result))
        // 処理の失敗を例外として通知し、通常の処理を中断する。
        throw std::runtime_error("DirectX failed: " + std::to_string(static_cast<unsigned long>(result)));
    // ここまでで処理・データのまとまりを閉じる。
}

// 関連する値や処理、状態の名前をひとつの型として定義する。
class Renderer
// ここから処理・データのまとまりを開始する。
{
    // 関連する値や処理、状態の名前をひとつの型として定義する。
    struct Vertex
    // ここから処理・データのまとまりを開始する。
    {
        // 位置を用意する。後続の処理でこの値を利用する。
        XMFLOAT3 position, normal;
        // 色を用意する。後続の処理でこの値を利用する。
        XMFLOAT4 color;
        // ここまでで処理・データのまとまりを閉じる。
    };
    // 関連する値や処理、状態の名前をひとつの型として定義する。
    struct Frame
    // ここから処理・データのまとまりを開始する。
    {
        // X4という名前の作業用データを用意する。後続の処理でこの値を利用する。
        XMFLOAT4X4 viewProjection;
        // プレイヤーの視点位置を用意する。後続の処理でこの値を利用する。
        XMFLOAT4 eye, forwardLight, modelOffset, atmosphere;
        // ここまでで処理・データのまとまりを閉じる。
    };
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    Frame lastFrame{};
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11Buffer> enemyVertices;
    // enemyCountという名前の作業用データを用意する。右辺の値を初期値として設定する。
    UINT enemyCount = 0;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11Device> device;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11DeviceContext> context;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<IDXGISwapChain> swapChain;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11RenderTargetView> target;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11DepthStencilView> depth;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11VertexShader> vertexShader;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11PixelShader> pixelShader;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11InputLayout> layout;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11Buffer> vertices, constants;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11RasterizerState> rasterizer;
    // vertexCountという名前の作業用データを用意する。右辺の値を初期値として設定する。
    UINT vertexCount = 0, width = 1280, height = 720;

    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // roomLightという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float roomLight = 1;
    // Deviceを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    ID3D11Device *Device()
    // ここから処理・データのまとまりを開始する。
    {
        // 計算した device.Get() を呼び出し元へ返す。
        return device.Get();
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Contextを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    ID3D11DeviceContext *Context()
    // ここから処理・データのまとまりを開始する。
    {
        // 計算した context.Get() を呼び出し元へ返す。
        return context.Get();
        // ここまでで処理・データのまとまりを閉じる。
    }
    // BindHudSize関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void BindHudSize();
    // DrawEnemy関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void DrawEnemy(XMFLOAT3 position, float yaw);
    // RefreshStage関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void RefreshStage(const Stage &stage)
    // ここから処理・データのまとまりを開始する。
    {
        // 状態を開始時の値へ戻す。
        vertices.Reset();
        // BuildMeshを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        BuildMesh(stage);
        // ここまでで処理・データのまとまりを閉じる。
    }

    // HUDの四角とバー。文字の説明はウィンドウタイトルへ表示する。
    // DrawMissionHUD関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void DrawMissionHUD(int completed, float progress, bool focused, bool escaped, bool failed = false);
    // Initialize関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Initialize(HWND window, const Stage &stage, bool software = false);
    // Resize関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Resize(UINT w, UINT h);
    // Draw関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Draw(XMFLOAT3 position, float yaw, float pitch, bool flashlight);
    // Present関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Present(bool vsync = true)
    // ここから処理・データのまとまりを開始する。
    {
        // 描画した画像をウィンドウへ表示する。
        Check(swapChain->Present(vsync ? 1 : 0, 0));
        // ここまでで処理・データのまとまりを閉じる。
    }

    // 自動検証用：画面表示を操作せず、描画済みのバックバッファをBMPへ保存する。
    // SavePreview関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void SavePreview(const char *path);

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    // Compileを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    ComPtr<ID3DBlob> Compile(const char *entry, const char *profile);
    // CreateTarget関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void CreateTarget();
    // BuildMesh関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void BuildMesh(const Stage &stage);
    // ここまでで処理・データのまとまりを閉じる。
};
