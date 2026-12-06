// 【このファイルの役割】DirectXによる描画。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 実装。役割と変更点は対応するヘッダーのコメントを参照。
// このファイルで使用する宣言を "StageRenderer.h" から読み込む。
#include "StageRenderer.h"
// このファイルで使用する宣言を "StageShader.h" から読み込む。
#include "StageShader.h"

// Renderer::Initialize関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Renderer::Initialize(HWND window, const Stage &stage, bool software)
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
        nullptr, software ? D3D_DRIVER_TYPE_WARP : D3D_DRIVER_TYPE_HARDWARE,
        // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
        nullptr, 0, levels, 1, D3D11_SDK_VERSION, &settings,
        // GetAddressOfを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        swapChain.GetAddressOf(), device.GetAddressOf(), nullptr,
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
    // 敵は原点を中心に作り、描く時だけ座標を移す。地形の衝突箱には混ぜない。
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    Stage silhouette;
    // 配列の要素をすべて取り除く。
    silhouette.boxes.clear();
    // silhouette.boxesを、右辺の値へ更新する。
    silhouette.boxes = {{{0, 1.15f, 0}, {.55f, .85f, .3f}, {.09f, .11f, .13f}},
                        // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                        {{0, 1.8f, 0}, {.33f, .4f, .33f}, {.18f, .19f, .2f}},
                        // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                        {{-.18f, .4f, 0}, {.18f, .8f, .2f}, {.07f, .08f, .1f}},
                        // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                        {{.18f, .4f, 0}, {.18f, .8f, .2f}, {.07f, .08f, .1f}},
                        // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                        {{-.39f, 1.1f, 0}, {.17f, .9f, .18f}, {.1f, .12f, .14f}},
                        // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                        {{.39f, 1.1f, 0}, {.17f, .9f, .18f}, {.1f, .12f, .14f}},
                        // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                        {{0, 1.85f, .174f}, {.22f, .04f, .02f}, {.8f, .2f, .12f}, .6f, false}};
    // BuildMeshを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    BuildMesh(silhouette);
    // enemyVerticesを、右辺の値へ更新する。
    enemyVertices = vertices;
    // enemyCountを、右辺の値へ更新する。
    enemyCount = vertexCount;
    // 状態を開始時の値へ戻す。
    vertices.Reset();
    // BuildMeshを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    BuildMesh(stage);
    // ここまでで処理・データのまとまりを閉じる。
}

// Renderer::Resize関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Renderer::Resize(UINT w, UINT h)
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

// Renderer::Draw関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Renderer::Draw(XMFLOAT3 position, float yaw, float pitch, bool flashlight)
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
    // frame.atmosphereを、右辺の値へ更新する。
    frame.atmosphere = {roomLight, 0, 0, 0};
    // lastFrameを、右辺の値へ更新する。
    lastFrame = frame;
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

// Renderer::SavePreview関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Renderer::SavePreview(const char *path)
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

// Renderer::Compileを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
ComPtr<ID3DBlob> Renderer::Compile(const char *entry, const char *profile)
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

// Renderer::CreateTarget関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Renderer::CreateTarget()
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

// Renderer::BuildMesh関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Renderer::BuildMesh(const Stage &stage)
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

// Renderer::DrawEnemy関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Renderer::DrawEnemy(XMFLOAT3 position, float yaw)
// ここから処理・データのまとまりを開始する。
{
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    Frame frame = lastFrame;
    // frame.modelOffsetを、右辺の値へ更新する。
    frame.modelOffset = {position.x, position.y, position.z, yaw};
    // CPU側の最新データをGPUリソースへ転送する。
    context->UpdateSubresource(constants.Get(), 0, nullptr, &frame, 0, 0);
    // strideという名前の作業用データを用意する。右辺の値を初期値として設定する。
    UINT stride = sizeof(Vertex), offset = 0;
    // IASetVertexBuffersを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    context->IASetVertexBuffers(0, 1, enemyVertices.GetAddressOf(), &stride, &offset);
    // 現在の状態を画面に描く。
    context->Draw(enemyCount, 0);
    // ここまでで処理・データのまとまりを閉じる。
}

// Renderer::BindHudSize関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void Renderer::BindHudSize()
// ここから処理・データのまとまりを開始する。
{
    // 関連する値や処理、状態の名前をひとつの型として定義する。
    struct Size
    // ここから処理・データのまとまりを開始する。
    {
        // wという名前の作業用データを用意する。後続の処理でこの値を利用する。
        float w, h, pad1, pad2;
        // 直前のまとまりを閉じ、続く宣言や処理につなげる。
    } size{static_cast<float>(width), static_cast<float>(height), 0, 0};
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    D3D11_BUFFER_DESC desc{};
    // desc.ByteWidthを、右辺の値へ更新する。
    desc.ByteWidth = 16;
    // desc.Usageを、右辺の値へ更新する。
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    // desc.BindFlagsを、右辺の値へ更新する。
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    D3D11_SUBRESOURCE_DATA data{};
    // data.pSysMemを、右辺の値へ更新する。
    data.pSysMem = &size;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    ComPtr<ID3D11Buffer> buffer;
    // 頂点や定数を格納するGPUバッファを作る。
    Check(device->CreateBuffer(&desc, &data, &buffer));
    // PSSetConstantBuffersを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    context->PSSetConstantBuffers(1, 1, buffer.GetAddressOf());
    // ここまでで処理・データのまとまりを閉じる。
}
