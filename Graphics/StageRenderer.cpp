// 【このファイルの役割】DirectXによる描画。
// 実装。役割と変更点は対応するヘッダーのコメントを参照。
#include "StageRenderer.h"
#include "StageShader.h"
#include "PostShader.h"

void Renderer::Initialize(HWND window, const Stage &stage, bool software)
{
    RECT client{};
    // ウィンドウの描画可能な内側の大きさを取得する。
    GetClientRect(window, &client);
    width = static_cast<UINT>(client.right);
    height = static_cast<UINT>(client.bottom);
    DXGI_SWAP_CHAIN_DESC settings{};
    settings.BufferDesc.Width = width;
    settings.BufferDesc.Height = height;
    settings.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    settings.SampleDesc.Count = 1;
    settings.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    settings.BufferCount = 2;
    settings.OutputWindow = window;
    settings.Windowed = TRUE;
    const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_0};
    // DirectX処理が失敗した場合に例外を発生させる。
    Check(D3D11CreateDeviceAndSwapChain(
        nullptr, software ? D3D_DRIVER_TYPE_WARP : D3D_DRIVER_TYPE_HARDWARE,
        nullptr, 0, levels, 1, D3D11_SDK_VERSION, &settings,
        swapChain.GetAddressOf(), device.GetAddressOf(), nullptr,
        context.GetAddressOf()));
    CreateTarget();
    auto vs = Compile("VS", "vs_5_0"), ps = Compile("PS", "ps_5_0");
    // コンパイルした頂点シェーダーをGPUで使用可能にする。
    Check(device->CreateVertexShader(
        vs->GetBufferPointer(), vs->GetBufferSize(), nullptr,
        vertexShader.GetAddressOf()));
    // コンパイルしたピクセルシェーダーをGPUで使用可能にする。
    Check(device->CreatePixelShader(
        ps->GetBufferPointer(), ps->GetBufferSize(), nullptr,
        pixelShader.GetAddressOf()));
    // C++のVertexのどの位置に、HLSLの各入力が入っているかを宣言する。
    const D3D11_INPUT_ELEMENT_DESC elements[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0}};
    // DirectX処理が失敗した場合に例外を発生させる。
    Check(device->CreateInputLayout(
        elements, 3, vs->GetBufferPointer(), vs->GetBufferSize(),
        layout.GetAddressOf()));
    D3D11_BUFFER_DESC cb{};
    cb.ByteWidth = sizeof(Frame);
    cb.Usage = D3D11_USAGE_DEFAULT;
    cb.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    // 頂点や定数を格納するGPUバッファを作る。
    Check(device->CreateBuffer(&cb, nullptr, constants.GetAddressOf()));
    D3D11_RASTERIZER_DESC rs{};
    rs.FillMode = D3D11_FILL_SOLID;
    rs.CullMode = D3D11_CULL_NONE;
    rs.DepthClipEnable = TRUE;
    // DirectX処理が失敗した場合に例外を発生させる。
    Check(device->CreateRasterizerState(&rs, rasterizer.GetAddressOf()));
    // ポストエフェクト用のシェーダー・定数バッファ・サンプラーを作る。
    {
        auto postVs = CompilePost("VS", "vs_5_0"), postPs = CompilePost("PS", "ps_5_0");
        Check(device->CreateVertexShader(postVs->GetBufferPointer(), postVs->GetBufferSize(), nullptr,
                                         postVertexShader.GetAddressOf()));
        Check(device->CreatePixelShader(postPs->GetBufferPointer(), postPs->GetBufferSize(), nullptr,
                                        postPixelShader.GetAddressOf()));
        D3D11_BUFFER_DESC postBuffer{};
        postBuffer.ByteWidth = sizeof(XMFLOAT4) * 4; // screen / amount / camera / scare
        postBuffer.Usage = D3D11_USAGE_DEFAULT;
        postBuffer.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        Check(device->CreateBuffer(&postBuffer, nullptr, postConstants.GetAddressOf()));
        // 画像の端を読むときは端の色を繰り返す（色収差で画面外を読んでも黒くならない）。
        D3D11_SAMPLER_DESC sampler{};
        sampler.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        sampler.AddressU = sampler.AddressV = sampler.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        sampler.MaxLOD = D3D11_FLOAT32_MAX;
        Check(device->CreateSamplerState(&sampler, postSampler.GetAddressOf()));
    }
    // 敵は原点を中心に作り、描く時だけ座標を移す。地形の衝突箱には混ぜない。
    Stage silhouette;
    // 配列の要素をすべて取り除く。
    silhouette.boxes.clear();
    // 顔を見せず 長い腕と狭い肩幅で人間との違和感を作る
    silhouette.boxes = {{{0, 1.4f, 0}, {.32f, 1.15f, .22f}, {.025f, .03f, .035f}},
                        {{.04f, 2.14f, .02f}, {.24f, .38f, .23f}, {.018f, .02f, .025f}},
                        {{-.10f, .46f, 0}, {.12f, .92f, .14f}, {.02f, .025f, .03f}},
                        {{.10f, .46f, 0}, {.12f, .92f, .14f}, {.02f, .025f, .03f}},
                        {{-.25f, 1.1f, .03f}, {.10f, 1.45f, .12f}, {.02f, .025f, .03f}},
                        {{.25f, 1.16f, -.03f}, {.10f, 1.35f, .12f}, {.02f, .025f, .03f}}};
    BuildMesh(silhouette);
    enemyVertices = vertices;
    enemyCount = vertexCount;
    // 状態を開始時の値へ戻す。
    vertices.Reset();
    BuildMesh(stage);
}

void Renderer::Resize(UINT w, UINT h)
{
    if (!swapChain || !w || !h || (w == width && h == height))
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    context->OMSetRenderTargets(0, nullptr, nullptr);
    // 状態を開始時の値へ戻す。
    target.Reset();
    // 状態を開始時の値へ戻す。
    depth.Reset();
    // 画面サイズが変わるので、シーン画像も作り直す。
    sceneView.Reset();
    sceneTarget.Reset();
    sceneTexture.Reset();
    width = w;
    height = h;
    // DirectX処理が失敗した場合に例外を発生させる。
    Check(swapChain->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0));
    CreateTarget();
}

void Renderer::Draw(XMFLOAT3 position, float yaw, float pitch, bool flashlight)
{
    XMVECTOR eyeVector = XMLoadFloat3(&position);
    XMVECTOR forward =
        // 角度から正弦を求め、向きを移動方向へ変換する。
        XMVectorSet(std::sin(yaw) * std::cos(pitch), std::sin(pitch), std::cos(yaw) * std::cos(pitch), 0);
    XMMATRIX view = XMMatrixLookToLH(eyeVector, forward, XMVectorSet(0, 1, 0, 0));
    XMMATRIX projection =
        XMMatrixPerspectiveFovLH(XMConvertToRadians(70), static_cast<float>(width) / height, .05f, 100);
    Frame frame{};
    // row_major HLSLに行列をそのまま渡す。転置の有無をC++とHLSLで一致させる。
    XMStoreFloat4x4(&frame.viewProjection, view * projection);
    frame.eye = {position.x, position.y, position.z, 1};
    XMStoreFloat4(&frame.forwardLight, forward);
    frame.forwardLight.w = flashlight ? 1.0f : 0.0f;
    frame.atmosphere = {roomLight, fogDistance, exposure, 0};
    lastFrame = frame;
    // CPU側の最新データをGPUリソースへ転送する。
    context->UpdateSubresource(constants.Get(), 0, nullptr, &frame, 0, 0);
    const float clear[] = {.018f, .028f, .04f, 1};
    // ポストエフェクトが有効ならシーン画像へ、無効なら従来どおり画面へ直接描く。
    ID3D11RenderTargetView *scene = post.enabled && sceneTarget ? sceneTarget.Get() : target.Get();
    scenePending = scene != target.Get();
    context->ClearRenderTargetView(scene, clear);
    context->ClearDepthStencilView(depth.Get(), D3D11_CLEAR_DEPTH, 1, 0);
    context->OMSetRenderTargets(1, &scene, depth.Get());
    D3D11_VIEWPORT viewport{0, 0, static_cast<float>(width), static_cast<float>(height), 0, 1};
    context->RSSetViewports(1, &viewport);
    context->RSSetState(rasterizer.Get());
    UINT stride = sizeof(Vertex), offset = 0;
    context->IASetVertexBuffers(0, 1, vertices.GetAddressOf(), &stride, &offset);
    context->IASetInputLayout(layout.Get());
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->VSSetShader(vertexShader.Get(), nullptr, 0);
    context->PSSetShader(pixelShader.Get(), nullptr, 0);
    context->VSSetConstantBuffers(0, 1, constants.GetAddressOf());
    context->PSSetConstantBuffers(0, 1, constants.GetAddressOf());
    // 現在の状態を画面に描く。
    context->Draw(vertexCount, 0);
}

void Renderer::SavePreview(const char *path)
{
    ComPtr<ID3D11Texture2D> buffer, copy;
    // DirectX処理が失敗した場合に例外を発生させる。
    Check(swapChain->GetBuffer(0, IID_PPV_ARGS(buffer.GetAddressOf())));
    D3D11_TEXTURE2D_DESC desc{};
    buffer->GetDesc(&desc);
    desc.Usage = D3D11_USAGE_STAGING;
    desc.BindFlags = 0;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    desc.MiscFlags = 0;
    // GPUに2次元画像の保存領域を作る。
    Check(device->CreateTexture2D(&desc, nullptr, copy.GetAddressOf()));
    context->CopyResource(copy.Get(), buffer.Get());
    D3D11_MAPPED_SUBRESOURCE mapped{};
    // DirectX処理が失敗した場合に例外を発生させる。
    Check(context->Map(copy.Get(), 0, D3D11_MAP_READ, 0, &mapped));
    std::vector<unsigned char> pixels(static_cast<size_t>(width) * height * 4);
    for (UINT y = 0; y < height; ++y)
        for (UINT x = 0; x < width; ++x)
        {
            auto *source = static_cast<unsigned char *>(mapped.pData) + y * mapped.RowPitch + x * 4;
            auto *dest = pixels.data() + (static_cast<size_t>(y) * width + x) * 4;
            dest[0] = source[2];
            dest[1] = source[1];
            dest[2] = source[0];
            dest[3] = 255;
        }
    context->Unmap(copy.Get(), 0);
    BITMAPFILEHEADER file{};
    file.bfType = 0x4d42;
    file.bfOffBits = sizeof(file) + sizeof(BITMAPINFOHEADER);
    file.bfSize = file.bfOffBits + static_cast<DWORD>(pixels.size());
    BITMAPINFOHEADER info{};
    info.biSize = sizeof(info);
    info.biWidth = width;
    info.biHeight = -static_cast<LONG>(height);
    info.biPlanes = 1;
    info.biBitCount = 32;
    info.biCompression = BI_RGB;
    std::ofstream stream(path, std::ios::binary);
    stream.write(reinterpret_cast<const char *>(&file), sizeof(file));
    stream.write(reinterpret_cast<const char *>(&info), sizeof(info));
    stream.write(reinterpret_cast<const char *>(pixels.data()), pixels.size());
    if (!stream)
        // 処理の失敗を例外として通知し、通常の処理を中断する。
        throw std::runtime_error("Could not save preview.");
}

ComPtr<ID3DBlob> Renderer::Compile(const char *entry, const char *profile)
{
    ComPtr<ID3DBlob> code, errors;
    HRESULT result =
        // HLSLのソースをGPU用プログラムへコンパイルする。
        D3DCompile(StageShader, sizeof(StageShader) - 1, "StageShader", nullptr, nullptr, entry, profile,
                   D3DCOMPILE_ENABLE_STRICTNESS, 0, code.GetAddressOf(), errors.GetAddressOf());
    if (FAILED(result))
        // 処理の失敗を例外として通知し、通常の処理を中断する。
        throw std::runtime_error(
            errors ? static_cast<const char *>(errors->GetBufferPointer())
                   : "Shader compile failed.");
    return code;
}

void Renderer::CreateTarget()
{
    ComPtr<ID3D11Texture2D> buffer, texture;
    // DirectX処理が失敗した場合に例外を発生させる。
    Check(swapChain->GetBuffer(0, IID_PPV_ARGS(buffer.GetAddressOf())));
    // DirectX処理が失敗した場合に例外を発生させる。
    Check(device->CreateRenderTargetView(buffer.Get(), nullptr, target.GetAddressOf()));
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    desc.SampleDesc.Count = 1;
    desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    // GPUに2次元画像の保存領域を作る。
    Check(device->CreateTexture2D(&desc, nullptr, texture.GetAddressOf()));
    // DirectX処理が失敗した場合に例外を発生させる。
    Check(device->CreateDepthStencilView(texture.Get(), nullptr, depth.GetAddressOf()));
    // ポストエフェクト用のシーン画像。描画先にもシェーダーの入力にも使えるようにする。
    // 形式は画面と同じにして、効果をすべて0にした時は従来と同じ見た目になるようにする。
    sceneView.Reset();
    sceneTarget.Reset();
    sceneTexture.Reset();
    D3D11_TEXTURE2D_DESC sceneDesc = desc;
    sceneDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sceneDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    Check(device->CreateTexture2D(&sceneDesc, nullptr, sceneTexture.GetAddressOf()));
    Check(device->CreateRenderTargetView(sceneTexture.Get(), nullptr, sceneTarget.GetAddressOf()));
    Check(device->CreateShaderResourceView(sceneTexture.Get(), nullptr, sceneView.GetAddressOf()));
}

void Renderer::BuildMesh(const Stage &stage)
{
    std::vector<Vertex> mesh;
    // 箱の各面を4頂点で表し、0,1,2 / 0,2,3の2三角形へ展開する。
    const XMFLOAT3 corners[6][4] = {
        {{-.5f, -.5f, -.5f}, {-.5f, .5f, -.5f}, {.5f, .5f, -.5f}, {.5f, -.5f, -.5f}},
        {{.5f, -.5f, .5f}, {.5f, .5f, .5f}, {-.5f, .5f, .5f}, {-.5f, -.5f, .5f}},
        {{-.5f, -.5f, .5f}, {-.5f, .5f, .5f}, {-.5f, .5f, -.5f}, {-.5f, -.5f, -.5f}},
        {{.5f, -.5f, -.5f}, {.5f, .5f, -.5f}, {.5f, .5f, .5f}, {.5f, -.5f, .5f}},
        {{-.5f, .5f, -.5f}, {-.5f, .5f, .5f}, {.5f, .5f, .5f}, {.5f, .5f, -.5f}},
        {{-.5f, -.5f, .5f}, {-.5f, -.5f, -.5f}, {.5f, -.5f, -.5f}, {.5f, -.5f, .5f}}};
    const XMFLOAT3 normals[] = {{0, 0, -1}, {0, 0, 1}, {-1, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, -1, 0}};
    const int indices[] = {0, 1, 2, 0, 2, 3};
    for (const auto &box : stage.boxes)
        for (int face = 0; face < 6; ++face)
            for (int index : indices)
            {
                const auto &p = corners[face][index];
                // 要素を配列の末尾へ追加する。
                mesh.push_back(
                    {{box.position.x + p.x * box.size.x, box.position.y + p.y * box.size.y,
                      box.position.z + p.z * box.size.z},
                     normals[face],
                     {box.color.x, box.color.y, box.color.z, box.emission}});
            }
    vertexCount = static_cast<UINT>(mesh.size());
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = static_cast<UINT>(mesh.size() * sizeof(Vertex));
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA data{};
    data.pSysMem = mesh.data();
    // 頂点や定数を格納するGPUバッファを作る。
    Check(device->CreateBuffer(&desc, &data, vertices.GetAddressOf()));
}

void Renderer::DrawEnemy(XMFLOAT3 position, float yaw)
{
    Frame frame = lastFrame;
    frame.modelOffset = {position.x, position.y, position.z, yaw};
    // CPU側の最新データをGPUリソースへ転送する。
    context->UpdateSubresource(constants.Get(), 0, nullptr, &frame, 0, 0);
    UINT stride = sizeof(Vertex), offset = 0;
    context->IASetVertexBuffers(0, 1, enemyVertices.GetAddressOf(), &stride, &offset);
    // 現在の状態を画面に描く。
    context->Draw(enemyCount, 0);
}

void Renderer::BindHudSize()
{
    struct Size
    {
        float w, h, pad1, pad2;
    } size{static_cast<float>(width), static_cast<float>(height), 0, 0};
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = 16;
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    D3D11_SUBRESOURCE_DATA data{};
    data.pSysMem = &size;
    ComPtr<ID3D11Buffer> buffer;
    // 頂点や定数を格納するGPUバッファを作る。
    Check(device->CreateBuffer(&desc, &data, &buffer));
    context->PSSetConstantBuffers(1, 1, buffer.GetAddressOf());
}

// 時計の文字を壁の時計と同じ位置へ重ねる 画面外やカメラ後方なら表示しない
bool Renderer::Project(XMFLOAT3 world, XMFLOAT2& screen) const
{
    auto clip = XMVector4Transform(XMVectorSet(world.x, world.y, world.z, 1), XMLoadFloat4x4(&lastFrame.viewProjection));
    XMFLOAT4 p; XMStoreFloat4(&p, clip);
    if (p.w <= .05f || p.z < 0 || p.z > p.w) return false;
    screen = {(p.x / p.w + 1) * width * .5f, (1 - p.y / p.w) * height * .5f};
    return screen.x >= 0 && screen.x <= width && screen.y >= 0 && screen.y <= height;
}

// シーン画像を画面全体の三角形に貼り、PostShader.hの効果をかけてバックバッファへ描く。
void Renderer::PostProcess()
{
    if (!scenePending)
        return;
    scenePending = false;
    struct PostFrame
    {
        XMFLOAT4 screen, amount, camera, scare;
    } frame{};
    // 経過時間はノイズや揺れのアニメーションに使う。1時間ごとに0へ戻して小数の精度を保つ。
    const float seconds = static_cast<float>(GetTickCount64() % 3600000) / 1000.0f;
    frame.screen = {static_cast<float>(width), static_cast<float>(height), seconds, std::clamp(post.fear, 0.0f, 1.0f)};
    frame.amount = {post.vignette, post.grain, post.aberration, post.distortion};
    frame.camera = {std::clamp(post.camera, 0.0f, 1.0f), 0, 0, 0};
    frame.scare = {std::clamp(post.scare, 0.0f, 1.0f), post.scare >= 0 ? 1.0f : 0.0f, 0, 0};
    context->UpdateSubresource(postConstants.Get(), 0, nullptr, &frame, 0, 0);
    // 描画先を画面（バックバッファ）へ戻す。全画面に描くので深度は使わない。
    context->OMSetRenderTargets(1, target.GetAddressOf(), nullptr);
    D3D11_VIEWPORT viewport{0, 0, static_cast<float>(width), static_cast<float>(height), 0, 1};
    context->RSSetViewports(1, &viewport);
    context->RSSetState(rasterizer.Get());
    // 頂点バッファは使わず、頂点シェーダーが頂点番号から三角形を作る。
    context->IASetInputLayout(nullptr);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->VSSetShader(postVertexShader.Get(), nullptr, 0);
    context->PSSetShader(postPixelShader.Get(), nullptr, 0);
    context->PSSetConstantBuffers(0, 1, postConstants.GetAddressOf());
    context->PSSetShaderResources(0, 1, sceneView.GetAddressOf());
    context->PSSetSamplers(0, 1, postSampler.GetAddressOf());
    context->Draw(3, 0);
    // 次のフレームでシーン画像へ描けるよう、入力としての割り当てを外す。
    ID3D11ShaderResourceView *none = nullptr;
    context->PSSetShaderResources(0, 1, &none);
    // 以降の描画が従来どおり動くよう、3D用の定数バッファを戻す。
    context->PSSetConstantBuffers(0, 1, constants.GetAddressOf());
}

ComPtr<ID3DBlob> Renderer::CompilePost(const char *entry, const char *profile)
{
    ComPtr<ID3DBlob> code, errors;
    // HLSLのソースをGPU用プログラムへコンパイルする。
    HRESULT result = D3DCompile(PostShader, sizeof(PostShader) - 1, "PostShader", nullptr, nullptr, entry,
                                profile, D3DCOMPILE_ENABLE_STRICTNESS, 0, code.GetAddressOf(),
                                errors.GetAddressOf());
    if (FAILED(result))
        throw std::runtime_error(errors ? static_cast<const char *>(errors->GetBufferPointer())
                                        : "Post shader compile failed.");
    return code;
}
