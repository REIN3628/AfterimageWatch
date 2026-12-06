// 【このファイルの役割】以前の互換用コード。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 【注意】旧版の実装です。現在の編集対象はWorld・Graphics・Gameplay・Tests内の同名ファイルです。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// DirectX専用の描画処理。Stage.hの箱を三角形へ変換し、一括でGPUへ送る。
// 初心者向けに外部モデルや画像を使わず、HLSLもこのファイルへまとめている。
// このファイルで使用する宣言を "Stage.h" から読み込む。
#include "Stage.h"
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

// HLSLはGPUで動くプログラム。VSは頂点位置、PSは画素の色を計算する。
// GPU用シェーダーのソース文字列。内部の計算はGPU上で動きます。
inline constexpr char StageShader[] = R"(
// registerを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
cbuffer Frame : register(b0) {
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    row_major float4x4 viewProjection;
    // 4という名前の作業用データを用意する。後続の処理でこの値を利用する。
    float4 eye;
    // 4という名前の作業用データを用意する。後続の処理でこの値を利用する。
    float4 forwardLight;
// ここまでで処理・データのまとまりを閉じる。
};
// 関連する値や処理、状態の名前をひとつの型として定義する。
struct Input { float3 position:POSITION; float3 normal:NORMAL; float4 color:COLOR; };
// 関連する値や処理、状態の名前をひとつの型として定義する。
struct Output { float4 position:SV_POSITION; float3 world:TEXCOORD0; float3 normal:TEXCOORD1; float4 color:COLOR; };
// VSを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
Output VS(Input v) {
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    Output o;
    // o.positionを、右辺の値へ更新する。
    o.position=mul(float4(v.position,1),viewProjection);
    // o.worldを、右辺の値へ更新する。
    o.world=v.position; o.normal=v.normal; o.color=v.color; return o;
// ここまでで処理・データのまとまりを閉じる。
}
// 4という名前の作業用データを用意する。後続の処理でこの値を利用する。
float4 PS(Output i):SV_TARGET {
    // 3という名前の作業用データを用意する。右辺の値を初期値として設定する。
    float3 toSurface=i.world-eye.xyz;
    // distanceToEyeという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float distanceToEye=max(length(toSurface),.001);
    // 3という名前の作業用データを用意する。右辺の値を初期値として設定する。
    float3 ray=toSurface/distanceToEye;
    // diffuseという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float diffuse=.25+.3*saturate(dot(normalize(i.normal),normalize(float3(.4,.9,-.3))));
    // カメラ方向の円錐光。影を生成する方式ではない簡易懐中電灯。
    // coneという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float cone=smoothstep(.80,.96,dot(ray,forwardLight.xyz));
    // incidenceという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float incidence=saturate(dot(normalize(i.normal),-ray));
    // 懐中電灯の点灯状態を用意する。右辺の値を初期値として設定する。
    float flashlight=cone*incidence*forwardLight.w*2.4/(1+distanceToEye*distanceToEye*.045);
    // 表示灯は懐中電灯で白飛びさせず、未修復/修復済みの色を保つ。
    // 3という名前の作業用データを用意する。右辺の値を初期値として設定する。
    float3 color=i.color.a>0 ? i.color.rgb*(.65+.3*i.color.a) : i.color.rgb*(diffuse+flashlight);
    // fogという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float fog=1-exp(-distanceToEye*.025);
    // 色を、右辺の値へ更新する。
    color=lerp(color,float3(.018,.028,.04),fog);
    // 計算した float4(pow(saturate(color),1/2.2),1) を呼び出し元へ返す。
    return float4(pow(saturate(color),1/2.2),1);
// ここまでで処理・データのまとまりを閉じる。
}
)";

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
        XMFLOAT4 eye, forwardLight;
        // ここまでで処理・データのまとまりを閉じる。
    };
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
    void DrawMissionHUD(int completed, float progress, bool focused, bool escaped)
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        ComPtr<ID3D11DeviceContext1> overlay;
        // DirectX処理が失敗した場合に例外を発生させる。
        Check(context.As(&overlay));
        // rectangleという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto rectangle = [&](LONG x, LONG y, LONG w, LONG h, const std::array<float, 4> &color) {
            // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
            D3D11_RECT rect{x, y, x + w, y + h};
            // ClearViewを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            overlay->ClearView(target.Get(), color.data(), &rect, 1);
            // ここまでで処理・データのまとまりを閉じる。
        };
        // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        rectangle(16, 16, 132, 36, {.025f, .04f, .06f, 1});
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int i = 0; i < 3; ++i)
            // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            rectangle(
                24 + i * 40, 24, 30, 20,
                // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                i < completed
                    ? std::array<float, 4>{.12f, .85f, .35f, 1}
                    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                    : std::array<float, 4>{.6f, .19f, .06f, 1});
        // X方向の座標または番号を用意する。右辺の値を初期値として設定する。
        LONG x = static_cast<LONG>(width / 2), y = static_cast<LONG>(height / 2);
        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
        std::array<float, 4> color =
            // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
            focused ? std::array<float, 4>{.1f, 1, .4f, 1} : std::array<float, 4>{.8f, .85f, .9f, 1};
        // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        rectangle(x - 7, y - 1, 15, 3, color);
        // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        rectangle(x - 1, y - 7, 3, 15, color);
        // 条件 (focused || escaped) が成立すると、続く処理へ進む。
        if (focused || escaped)
        // ここから処理・データのまとまりを開始する。
        {
            // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            rectangle(x - 101, y + 29, 202, 12, {.03f, .05f, .07f, 1});
            // rectangleを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            rectangle(x - 100, y + 30,
                      // 値を指定した最小値から最大値の範囲へ収める。
                      static_cast<LONG>(200 * (escaped ? 1 : std::clamp(progress, 0.0f, 1.0f))), 10,
                      // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                      {.15f, .9f, .4f, 1});
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Initialize関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Initialize(HWND window, const Stage &stage, bool software = false)
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        RECT client{};
        // ウィンドウの描画可能な内側の大きさを取得する。
        GetClientRect(window, &client);
        // widthを、右辺の値へ更新する。
        width = static_cast<UINT>(client.right);
        // heightを、右辺の値へ更新する。
        height = static_cast<UINT>(client.bottom);
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        DXGI_SWAP_CHAIN_DESC settings{};
        // settings.BufferDesc.Widthを、右辺の値へ更新する。
        settings.BufferDesc.Width = width;
        // settings.BufferDesc.Heightを、右辺の値へ更新する。
        settings.BufferDesc.Height = height;
        // settings.BufferDesc.Formatを、右辺の値へ更新する。
        settings.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        // settings.SampleDesc.Countを、右辺の値へ更新する。
        settings.SampleDesc.Count = 1;
        // settings.BufferUsageを、右辺の値へ更新する。
        settings.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        // settings.BufferCountを、右辺の値へ更新する。
        settings.BufferCount = 2;
        // settings.OutputWindowを、右辺の値へ更新する。
        settings.OutputWindow = window;
        // settings.Windowedを、右辺の値へ更新する。
        settings.Windowed = TRUE;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_0};
        // DirectX処理が失敗した場合に例外を発生させる。
        Check(D3D11CreateDeviceAndSwapChain(
            // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
            nullptr, software ? D3D_DRIVER_TYPE_WARP : D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, levels, 1,
            // GetAddressOfを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            D3D11_SDK_VERSION, &settings, swapChain.GetAddressOf(), device.GetAddressOf(), nullptr,
            // GetAddressOfを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            context.GetAddressOf()));
        // CreateTargetを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        CreateTarget();
        // vsという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto vs = Compile("VS", "vs_5_0"), ps = Compile("PS", "ps_5_0");
        // コンパイルした頂点シェーダーをGPUで使用可能にする。
        Check(device->CreateVertexShader(
            vs->GetBufferPointer(), vs->GetBufferSize(), nullptr,
            // GetAddressOfを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            vertexShader.GetAddressOf()));
        // コンパイルしたピクセルシェーダーをGPUで使用可能にする。
        Check(device->CreatePixelShader(
            ps->GetBufferPointer(), ps->GetBufferSize(), nullptr,
            // GetAddressOfを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            pixelShader.GetAddressOf()));
        // C++のVertexのどの位置に、HLSLの各入力が入っているかを宣言する。
        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
        const D3D11_INPUT_ELEMENT_DESC elements[] = {
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0}};
        // DirectX処理が失敗した場合に例外を発生させる。
        Check(device->CreateInputLayout(
            elements, 3, vs->GetBufferPointer(), vs->GetBufferSize(),
            // GetAddressOfを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            layout.GetAddressOf()));
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        D3D11_BUFFER_DESC cb{};
        // cb.ByteWidthを、右辺の値へ更新する。
        cb.ByteWidth = sizeof(Frame);
        // cb.Usageを、右辺の値へ更新する。
        cb.Usage = D3D11_USAGE_DEFAULT;
        // cb.BindFlagsを、右辺の値へ更新する。
        cb.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        // 頂点や定数を格納するGPUバッファを作る。
        Check(device->CreateBuffer(&cb, nullptr, constants.GetAddressOf()));
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        D3D11_RASTERIZER_DESC rs{};
        // rs.FillModeを、右辺の値へ更新する。
        rs.FillMode = D3D11_FILL_SOLID;
        // rs.CullModeを、右辺の値へ更新する。
        rs.CullMode = D3D11_CULL_NONE;
        // rs.DepthClipEnableを、右辺の値へ更新する。
        rs.DepthClipEnable = TRUE;
        // DirectX処理が失敗した場合に例外を発生させる。
        Check(device->CreateRasterizerState(&rs, rasterizer.GetAddressOf()));
        // BuildMeshを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        BuildMesh(stage);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Resize関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Resize(UINT w, UINT h)
    // ここから処理・データのまとまりを開始する。
    {
        // 条件 (!swapChain || !w || !h) が成立すると、続く処理へ進む。
        if (!swapChain || !w || !h)
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
        // OMSetRenderTargetsを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->OMSetRenderTargets(0, nullptr, nullptr);
        // 状態を開始時の値へ戻す。
        target.Reset();
        // 状態を開始時の値へ戻す。
        depth.Reset();
        // widthを、右辺の値へ更新する。
        width = w;
        // heightを、右辺の値へ更新する。
        height = h;
        // DirectX処理が失敗した場合に例外を発生させる。
        Check(swapChain->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0));
        // CreateTargetを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        CreateTarget();
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Draw関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Draw(XMFLOAT3 position, float yaw, float pitch, bool flashlight)
    // ここから処理・データのまとまりを開始する。
    {
        // XMLoadFloat3を呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        XMVECTOR eyeVector = XMLoadFloat3(&position);
        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
        XMVECTOR forward =
            // 角度から正弦を求め、向きを移動方向へ変換する。
            XMVectorSet(std::sin(yaw) * std::cos(pitch), std::sin(pitch), std::cos(yaw) * std::cos(pitch), 0);
        // XMMatrixLookToLHを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        XMMATRIX view = XMMatrixLookToLH(eyeVector, forward, XMVectorSet(0, 1, 0, 0));
        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
        XMMATRIX projection =
            // XMMatrixPerspectiveFovLHを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            XMMatrixPerspectiveFovLH(XMConvertToRadians(70), static_cast<float>(width) / height, .05f, 100);
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        Frame frame{};
        // row_major HLSLに行列をそのまま渡す。転置の有無をC++とHLSLで一致させる。
        // XMStoreFloat4x4を呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        XMStoreFloat4x4(&frame.viewProjection, view * projection);
        // frame.eyeを、右辺の値へ更新する。
        frame.eye = {position.x, position.y, position.z, 1};
        // XMStoreFloat4を呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        XMStoreFloat4(&frame.forwardLight, forward);
        // frame.forwardLight.wを、右辺の値へ更新する。
        frame.forwardLight.w = flashlight ? 1.0f : 0.0f;
        // CPU側の最新データをGPUリソースへ転送する。
        context->UpdateSubresource(constants.Get(), 0, nullptr, &frame, 0, 0);
        // clearという名前の作業用データを用意する。右辺の値を初期値として設定する。
        const float clear[] = {.018f, .028f, .04f, 1};
        // ClearRenderTargetViewを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->ClearRenderTargetView(target.Get(), clear);
        // ClearDepthStencilViewを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->ClearDepthStencilView(depth.Get(), D3D11_CLEAR_DEPTH, 1, 0);
        // OMSetRenderTargetsを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->OMSetRenderTargets(1, target.GetAddressOf(), depth.Get());
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        D3D11_VIEWPORT viewport{0, 0, static_cast<float>(width), static_cast<float>(height), 0, 1};
        // RSSetViewportsを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->RSSetViewports(1, &viewport);
        // RSSetStateを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->RSSetState(rasterizer.Get());
        // strideという名前の作業用データを用意する。右辺の値を初期値として設定する。
        UINT stride = sizeof(Vertex), offset = 0;
        // IASetVertexBuffersを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->IASetVertexBuffers(0, 1, vertices.GetAddressOf(), &stride, &offset);
        // IASetInputLayoutを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->IASetInputLayout(layout.Get());
        // IASetPrimitiveTopologyを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        // VSSetShaderを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->VSSetShader(vertexShader.Get(), nullptr, 0);
        // PSSetShaderを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->PSSetShader(pixelShader.Get(), nullptr, 0);
        // VSSetConstantBuffersを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->VSSetConstantBuffers(0, 1, constants.GetAddressOf());
        // PSSetConstantBuffersを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->PSSetConstantBuffers(0, 1, constants.GetAddressOf());
        // 現在の状態を画面に描く。
        context->Draw(vertexCount, 0);
        // ここまでで処理・データのまとまりを閉じる。
    }
    // Present関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Present()
    // ここから処理・データのまとまりを開始する。
    {
        // 描画した画像をウィンドウへ表示する。
        Check(swapChain->Present(1, 0));
        // ここまでで処理・データのまとまりを閉じる。
    }

    // 自動検証用：画面表示を操作せず、描画済みのバックバッファをBMPへ保存する。
    // SavePreview関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void SavePreview(const char *path)
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        ComPtr<ID3D11Texture2D> buffer, copy;
        // DirectX処理が失敗した場合に例外を発生させる。
        Check(swapChain->GetBuffer(0, IID_PPV_ARGS(buffer.GetAddressOf())));
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        D3D11_TEXTURE2D_DESC desc{};
        // GetDescを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        buffer->GetDesc(&desc);
        // desc.Usageを、右辺の値へ更新する。
        desc.Usage = D3D11_USAGE_STAGING;
        // desc.BindFlagsを、右辺の値へ更新する。
        desc.BindFlags = 0;
        // desc.CPUAccessFlagsを、右辺の値へ更新する。
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        // desc.MiscFlagsを、右辺の値へ更新する。
        desc.MiscFlags = 0;
        // GPUに2次元画像の保存領域を作る。
        Check(device->CreateTexture2D(&desc, nullptr, copy.GetAddressOf()));
        // CopyResourceを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->CopyResource(copy.Get(), buffer.Get());
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        D3D11_MAPPED_SUBRESOURCE mapped{};
        // DirectX処理が失敗した場合に例外を発生させる。
        Check(context->Map(copy.Get(), 0, D3D11_MAP_READ, 0, &mapped));
        // pixelsを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        std::vector<unsigned char> pixels(static_cast<size_t>(width) * height * 4);
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (UINT y = 0; y < height; ++y)
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (UINT x = 0; x < width; ++x)
            // ここから処理・データのまとまりを開始する。
            {
                // 処理の入力元を用意する。右辺の値を初期値として設定する。
                auto *source = static_cast<unsigned char *>(mapped.pData) + y * mapped.RowPitch + x * 4;
                // destという名前の作業用データを用意する。右辺の値を初期値として設定する。
                auto *dest = pixels.data() + (static_cast<size_t>(y) * width + x) * 4;
                // dest[0]を、右辺の値へ更新する。
                dest[0] = source[2];
                // dest[1]を、右辺の値へ更新する。
                dest[1] = source[1];
                // dest[2]を、右辺の値へ更新する。
                dest[2] = source[0];
                // dest[3]を、右辺の値へ更新する。
                dest[3] = 255;
                // ここまでで処理・データのまとまりを閉じる。
            }
        // Unmapを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        context->Unmap(copy.Get(), 0);
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        BITMAPFILEHEADER file{};
        // file.bfTypeを、右辺の値へ更新する。
        file.bfType = 0x4d42;
        // file.bfOffBitsを、右辺の値へ更新する。
        file.bfOffBits = sizeof(file) + sizeof(BITMAPINFOHEADER);
        // file.bfSizeを、右辺の値へ更新する。
        file.bfSize = file.bfOffBits + static_cast<DWORD>(pixels.size());
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        BITMAPINFOHEADER info{};
        // info.biSizeを、右辺の値へ更新する。
        info.biSize = sizeof(info);
        // info.biWidthを、右辺の値へ更新する。
        info.biWidth = width;
        // info.biHeightを、右辺の値へ更新する。
        info.biHeight = -static_cast<LONG>(height);
        // info.biPlanesを、右辺の値へ更新する。
        info.biPlanes = 1;
        // info.biBitCountを、右辺の値へ更新する。
        info.biBitCount = 32;
        // info.biCompressionを、右辺の値へ更新する。
        info.biCompression = BI_RGB;
        // streamを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        std::ofstream stream(path, std::ios::binary);
        // writeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        stream.write(reinterpret_cast<const char *>(&file), sizeof(file));
        // writeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        stream.write(reinterpret_cast<const char *>(&info), sizeof(info));
        // writeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        stream.write(reinterpret_cast<const char *>(pixels.data()), pixels.size());
        // 条件 (!stream) が成立すると、続く処理へ進む。
        if (!stream)
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error("Could not save preview.");
        // ここまでで処理・データのまとまりを閉じる。
    }

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    // Compileを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    ComPtr<ID3DBlob> Compile(const char *entry, const char *profile)
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        ComPtr<ID3DBlob> code, errors;
        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
        HRESULT result =
            // HLSLのソースをGPU用プログラムへコンパイルする。
            D3DCompile(StageShader, sizeof(StageShader) - 1, "StageShader", nullptr, nullptr, entry, profile,
                       // GetAddressOfを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                       D3DCOMPILE_ENABLE_STRICTNESS, 0, code.GetAddressOf(), errors.GetAddressOf());
        // 条件 (FAILED(result)) が成立すると、続く処理へ進む。
        if (FAILED(result))
            // 処理の失敗を例外として通知し、通常の処理を中断する。
            throw std::runtime_error(
                errors ? static_cast<const char *>(errors->GetBufferPointer())
                       // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
                       : "Shader compile failed.");
        // 計算した code を呼び出し元へ返す。
        return code;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // CreateTarget関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void CreateTarget()
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        ComPtr<ID3D11Texture2D> buffer, texture;
        // DirectX処理が失敗した場合に例外を発生させる。
        Check(swapChain->GetBuffer(0, IID_PPV_ARGS(buffer.GetAddressOf())));
        // DirectX処理が失敗した場合に例外を発生させる。
        Check(device->CreateRenderTargetView(buffer.Get(), nullptr, target.GetAddressOf()));
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        D3D11_TEXTURE2D_DESC desc{};
        // desc.Widthを、右辺の値へ更新する。
        desc.Width = width;
        // desc.Heightを、右辺の値へ更新する。
        desc.Height = height;
        // desc.MipLevelsを、右辺の値へ更新する。
        desc.MipLevels = 1;
        // desc.ArraySizeを、右辺の値へ更新する。
        desc.ArraySize = 1;
        // desc.Formatを、右辺の値へ更新する。
        desc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
        // desc.SampleDesc.Countを、右辺の値へ更新する。
        desc.SampleDesc.Count = 1;
        // desc.BindFlagsを、右辺の値へ更新する。
        desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        // GPUに2次元画像の保存領域を作る。
        Check(device->CreateTexture2D(&desc, nullptr, texture.GetAddressOf()));
        // DirectX処理が失敗した場合に例外を発生させる。
        Check(device->CreateDepthStencilView(texture.Get(), nullptr, depth.GetAddressOf()));
        // ここまでで処理・データのまとまりを閉じる。
    }
    // BuildMesh関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void BuildMesh(const Stage &stage)
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        std::vector<Vertex> mesh;
        // 箱の各面を4頂点で表し、0,1,2 / 0,2,3の2三角形へ展開する。
        // cornersという名前の作業用データを用意する。右辺の値を初期値として設定する。
        const XMFLOAT3 corners[6][4] = {
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {{-.5f, -.5f, -.5f}, {-.5f, .5f, -.5f}, {.5f, .5f, -.5f}, {.5f, -.5f, -.5f}},
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {{.5f, -.5f, .5f}, {.5f, .5f, .5f}, {-.5f, .5f, .5f}, {-.5f, -.5f, .5f}},
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {{-.5f, -.5f, .5f}, {-.5f, .5f, .5f}, {-.5f, .5f, -.5f}, {-.5f, -.5f, -.5f}},
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {{.5f, -.5f, -.5f}, {.5f, .5f, -.5f}, {.5f, .5f, .5f}, {.5f, -.5f, .5f}},
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {{-.5f, .5f, -.5f}, {-.5f, .5f, .5f}, {.5f, .5f, .5f}, {.5f, .5f, -.5f}},
            // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
            {{-.5f, -.5f, .5f}, {-.5f, -.5f, -.5f}, {.5f, -.5f, -.5f}, {.5f, -.5f, .5f}}};
        // normalsという名前の作業用データを用意する。右辺の値を初期値として設定する。
        const XMFLOAT3 normals[] = {{0, 0, -1}, {0, 0, 1}, {-1, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, -1, 0}};
        // indicesという名前の作業用データを用意する。右辺の値を初期値として設定する。
        const int indices[] = {0, 1, 2, 0, 2, 3};
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (const auto &box : stage.boxes)
            // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
            for (int face = 0; face < 6; ++face)
                // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
                for (int index : indices)
                // ここから処理・データのまとまりを開始する。
                {
                    // pという名前の作業用データを用意する。右辺の値を初期値として設定する。
                    const auto &p = corners[face][index];
                    // 要素を配列の末尾へ追加する。
                    mesh.push_back(
                        {{box.position.x + p.x * box.size.x, box.position.y + p.y * box.size.y,
                          // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                          box.position.z + p.z * box.size.z},
                         // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                         normals[face],
                         // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                         {box.color.x, box.color.y, box.color.z, box.emission}});
                    // ここまでで処理・データのまとまりを閉じる。
                }
        // vertexCountを、右辺の値へ更新する。
        vertexCount = static_cast<UINT>(mesh.size());
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        D3D11_BUFFER_DESC desc{};
        // desc.ByteWidthを、右辺の値へ更新する。
        desc.ByteWidth = static_cast<UINT>(mesh.size() * sizeof(Vertex));
        // desc.Usageを、右辺の値へ更新する。
        desc.Usage = D3D11_USAGE_IMMUTABLE;
        // desc.BindFlagsを、右辺の値へ更新する。
        desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        D3D11_SUBRESOURCE_DATA data{};
        // data.pSysMemを、右辺の値へ更新する。
        data.pSysMem = mesh.data();
        // 頂点や定数を格納するGPUバッファを作る。
        Check(device->CreateBuffer(&desc, &data, vertices.GetAddressOf()));
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
};
