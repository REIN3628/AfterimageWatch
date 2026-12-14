// タイトル専用の3D監視映像 入力 ノイズ演出 自作PCM音を管理する
#include "StartScreen.h"
#include "../Graphics/StageRenderer.h"
#include "../Input/Gamepad.h"
#include "../ThirdParty/imgui/imgui.h"
#include "../ThirdParty/imgui/imgui_impl_dx11.h"
#include "../ThirdParty/imgui/imgui_impl_win32.h"
#include <xaudio2.h>
#include <chrono>
#include <random>
#include <cmath>
#pragma comment(lib, "xaudio2.lib")
namespace
{
// 初心者向け調整場所 単位は秒 大きくすると演出が長くなる
constexpr float CutSeconds = .85f;
constexpr float GhostFirstSeconds = 4.5f;
constexpr wchar_t Property[] = L"AfterimageWatch.Title";

// 0から1への変化を曲線にする 映像を切る黒帯が滑らかに閉じる
float Smooth(float value)
{
    value = std::clamp(value, 0.f, 1.f);
    return value * value * (3.f - 2.f * value);
}
struct State
{
    WNDPROC previous = nullptr;
    int selected = 0, result = 0; // 0=選択中 1=開始要求 2=終了要求
    float cut = -1;              // 負数は通常表示 0以上は切断演出の経過秒
};
int Hit(HWND window, LPARAM value)
{
    RECT r{}; GetClientRect(window, &r);
    const float x = float(short(LOWORD(value))) / std::max(1L, r.right);
    const float y = float(short(HIWORD(value))) / std::max(1L, r.bottom);
    if (y < .76f || y > .84f) return -1;
    if (x >= .07f && x <= .32f) return 0;
    if (x >= .35f && x <= .49f) return 1;
    return -1;
}
LRESULT CALLBACK Procedure(HWND window, UINT message, WPARAM key, LPARAM param)
{
    auto* s = static_cast<State*>(GetPropW(window, Property));
    if (!s) return DefWindowProcW(window, message, key, param);
    if (message == WM_CLOSE) { s->result = 2; return 0; }
    if (message == WM_KEYDOWN)
    {
        if (param & (1LL << 30)) return 0; // 長押しで開始を繰り返さない
        if (key == VK_ESCAPE) s->result = 2;
        if (s->cut >= 0) return 0; // 切断中は選択を固定する
        if (key == VK_RETURN) s->result = s->selected + 1;
        if (key == VK_TAB || key == VK_LEFT || key == VK_RIGHT || key == VK_UP || key == VK_DOWN)
            s->selected = 1 - s->selected;
        return 0;
    }
    if (message == WM_MOUSEMOVE || message == WM_LBUTTONUP)
    {
        if (s->cut < 0)
            if (int hit = Hit(window, param); hit >= 0)
            {
                s->selected = hit;
                if (message == WM_LBUTTONUP) s->result = hit + 1;
            }
        return 0;
    }
    if (message == WM_ERASEBKGND) return 1;
    return CallWindowProcW(s->previous, window, message, key, param);
}
struct Binding
{
    HWND window; State state;
    explicit Binding(HWND w) : window(w)
    {
        if (!SetPropW(w, Property, &state)) throw std::runtime_error("Title binding failed");
        state.previous = reinterpret_cast<WNDPROC>(SetWindowLongPtrW(w, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(Procedure)));
    }
    ~Binding()
    {
        if (IsWindow(window))
        {
            SetWindowLongPtrW(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(state.previous));
            RemovePropW(window, Property);
        }
    }
};
// 外部音源を使わず 空調の低音と受信ノイズのPCM波形を最初に一度作る
// 再生中は生成し直さないので ノイズの発生時に処理が重くならない
class TitleSound
{
    ComPtr<IXAudio2> engine;
    IXAudio2MasteringVoice* master = nullptr;
    IXAudio2SourceVoice* hum = nullptr;
    IXAudio2SourceVoice* noise = nullptr;
    std::vector<short> ambient, burst;
public:
    TitleSound()
    {
        if (FAILED(XAudio2Create(engine.GetAddressOf()))) return;
        if (FAILED(engine->CreateMasteringVoice(&master))) return;
        WAVEFORMATEX format{WAVE_FORMAT_PCM, 1, 44100, 88200, 2, 16, 0};
        if (FAILED(engine->CreateSourceVoice(&hum, &format))) return;
        if (FAILED(engine->CreateSourceVoice(&noise, &format))) return;
        std::mt19937 rng(83); std::uniform_real_distribution<float> random(-1, 1);
        ambient.resize(44100 * 4); burst.resize(22050);
        for (size_t i = 0; i < ambient.size(); ++i)
        {
            float t = float(i) / 44100;
            // 50Hzの空調音と100Hzの倍音 音量は小さくして驚かせるだけの音にしない
            ambient[i] = short(1100 * std::sin(6.2831853f * 50 * t) + 350 * std::sin(6.2831853f * 100 * t));
        }
        for (size_t i = 0; i < burst.size(); ++i)
        {
            float t = float(i) / float(burst.size());
            burst[i] = short(4200 * random(rng) * std::sin(3.1415926f * t));
        }
        XAUDIO2_BUFFER buffer{};
        buffer.AudioBytes = UINT32(ambient.size() * sizeof(short));
        buffer.pAudioData = reinterpret_cast<const BYTE*>(ambient.data());
        buffer.LoopCount = XAUDIO2_LOOP_INFINITE;
        hum->SubmitSourceBuffer(&buffer); hum->Start();
    }
    void Glitch()
    {
        if (!noise || burst.empty()) return;
        noise->Stop(); noise->FlushSourceBuffers();
        XAUDIO2_BUFFER buffer{}; buffer.AudioBytes = UINT32(burst.size() * sizeof(short));
        buffer.pAudioData = reinterpret_cast<const BYTE*>(burst.data());
        buffer.Flags = XAUDIO2_END_OF_STREAM;
        noise->SubmitSourceBuffer(&buffer); noise->Start();
    }
    void Volume(float value) { if (hum) hum->SetVolume(value); }
    ~TitleSound()
    {
        // PCM配列より先に音声を破棄し 再生中のメモリ参照を残さない
        if (noise) noise->DestroyVoice();
        if (hum) hum->DestroyVoice();
        if (master) master->DestroyVoice();
    }
};

void Draw(HWND window, Renderer& renderer, float seconds, bool ghost, const State& state)
{
    RECT client{}; GetClientRect(window, &client);
    const float w = float(std::max(1L, client.right)), h = float(std::max(1L, client.bottom));
    renderer.Resize(UINT(w), UINT(h));
    renderer.roomLight = .36f; renderer.fogDistance = 24; renderer.exposure = .85f;
    // 固定監視カメラの高い視点 実際のステージを毎フレーム描く
    // タイトルも監視映像なので、監視カメラ効果を弱めにかける。人影が映る瞬間は乱れを強くする。
    renderer.post.camera = .6f;
    renderer.post.fear = ghost ? .65f : 0.f;
    renderer.Draw({16, 2.8f, 10.8f}, 0, -.12f, false);
    if (ghost) renderer.DrawEnemy({15.8f, 0, 23.5f}, 3.14159f);
    // 3Dの描画が終わったので効果をかける。この後のImGuiの文字は歪ませない。
    renderer.PostProcess();
    ImGui_ImplDX11_NewFrame(); ImGui_ImplWin32_NewFrame(); ImGui::NewFrame();
    auto* d = ImGui::GetBackgroundDrawList();
    auto point = [&](float x, float y) { return ImVec2(x*w,y*h); };
    // 半透明の青緑と暗い縁を重ね 監視モニターの色味を作る
    d->AddRectFilled(point(0,0),point(1,1),IM_COL32(8,24,23,45));
    for (int i=0; i<32; ++i)
    {
        float edge = i/900.f;
        d->AddRect(point(edge,edge),point(1-edge,1-edge),IM_COL32(0,0,0,9),0,0,3);
    }
    for (float y=0; y<h; y+=4)
        d->AddLine({0,y},{w,y},IM_COL32(0,0,0,36));
    // ノイズ粒子はフレームごとの種で位置を変える 同じ時刻なら同じ画像を再現可能
    std::mt19937 rng(unsigned(seconds*24)+51);
    const bool glitch = ghost || (state.cut >= 0 && state.cut < .28f);
    int count = glitch ? 1700 : 160;
    for (int i=0; i<count; ++i)
    {
        float x=float(rng()%10000)/10000*w, y=float(rng()%10000)/10000*h;
        int alpha=glitch?90:22;
        d->AddRectFilled({x,y},{x+float(glitch?9:2),y+2},IM_COL32(200,220,210,alpha));
    }
    float band = std::fmod(seconds*.09f,1.f);
    d->AddRectFilled(point(0,band),point(1,band+.012f),IM_COL32(160,200,180,glitch?100:15));
    if (glitch)
        for(int i=0;i<5;++i)
        {
            float y=float(rng()%1000)/1000;
            d->AddRectFilled(point(0,y),point(1,y+.006f),IM_COL32(180,210,200,80));
        }
    // 文字の背面だけ暗くして 遠くの人影を隠さず読みやすさを保つ
    d->AddRectFilledMultiColor(point(0,0),point(.62f,1),IM_COL32(0,4,5,220),IM_COL32(0,4,5,0),IM_COL32(0,4,5,0),IM_COL32(0,4,5,220));
    auto text=[&](float x,float y,float size,ImU32 color,const char* value)
    { d->AddText(ImGui::GetFont(),size*h/720,point(x,y),color,value); };
    const ImU32 white=IM_COL32(218,231,224,255), muted=IM_COL32(137,167,155,255);
    text(.04f,.045f,20,white,"CAM 01   /   CENTRAL CORRIDOR");
    char time[64]; snprintf(time,sizeof(time),"02:%02d:%02d   LIVE",int(seconds/60)%60,int(seconds)%60);
    text(.77f,.045f,19,white,time);
    if (std::fmod(seconds,2.f)<1.2f) d->AddCircleFilled(point(.745f,.061f),4*h/720,IM_COL32(190,60,54,255));
    text(.07f,.40f,18,muted,"AFTERIMAGE WATCH");
    text(.067f,.455f,58,white,"残像監視室");
    text(.07f,.57f,21,muted,"誰もいないはずの夜を 監視する");
    for(int i=0;i<2;++i)
    {
        float x=i==0?.07f:.35f, right=i==0?.32f:.49f;
        d->AddRectFilled(point(x,.76f),point(right,.84f),i==state.selected?IM_COL32(120,160,144,100):IM_COL32(4,12,10,140));
        d->AddRect(point(x,.76f),point(right,.84f),i==state.selected?white:muted);
        text(x+.018f,.78f,23,white,i==0?"監視を開始  /  ENTER":"終了");
    }
    text(.07f,.9f,16,muted,"左右キーで選択  /  クリックでも決定できます");
    text(.07f,.94f,16,muted,"コントローラー：十字キー・スティックで選択  /  A で決定");
    text(.77f,.92f,16,muted,"SIGNAL  /  CH 01");
    if (state.cut>=0)
    {
        // 0.28秒で上下の黒帯を閉じる その後は短い黒画面を挟んでゲームへ
        float close=Smooth(state.cut/.28f);
        d->AddRectFilled(point(0,0),point(1,close*.5f),IM_COL32(0,0,0,255));
        d->AddRectFilled(point(0,1-close*.5f),point(1,1),IM_COL32(0,0,0,255));
        if(state.cut<.36f) d->AddLine(point(.1f,.5f),point(.9f,.5f),IM_COL32(210,240,226,int(255*(1-Smooth(state.cut/.36f)))),2);
    }
    ImGui::Render(); ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}
// 共用描画装置の設定をタイトル終了時に戻す ゲームの明るさに影響させない
struct Restore
{
    Renderer& r; float light, fog, exposure;
    Restore(Renderer& value):r(value),light(r.roomLight),fog(r.fogDistance),exposure(r.exposure){}
    ~Restore(){r.roomLight=light;r.fogDistance=fog;r.exposure=exposure;r.post.camera=0;r.post.fear=0;}
};
}
bool StartScreen::Show(HWND window,int showCommand,Renderer& renderer)
{
    Restore restore(renderer); Binding binding(window); TitleSound sound;
    SetWindowTextW(window,L"残像監視室 / 監視映像"); ShowWindow(window,showCommand);
    auto previous=std::chrono::steady_clock::now();
    float seconds=0, nextGhost=GhostFirstSeconds, ghostLife=0;
    std::mt19937 random(std::random_device{}());
    while(binding.state.result!=2)
    {
        MSG message{};
        while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE))
        {
            if(message.message==WM_QUIT){PostQuitMessage(int(message.wParam));return false;}
            TranslateMessage(&message); DispatchMessageW(&message);
        }
        if(binding.state.result==2) break;
        auto now=std::chrono::steady_clock::now();
        float dt=std::min(.05f,std::chrono::duration<float>(now-previous).count()); previous=now;
        // 最小化や別アプリ操作中は音とアニメーションを止める
        if(IsIconic(window)||GetForegroundWindow()!=window){sound.Volume(0);Sleep(20);continue;}
        sound.Volume(binding.state.cut<0?1.f:0.f);
        // コントローラー：十字キー・左スティック・LB/RBで選択、AかStartで決定、Backで終了
        Gamepad::Poll();
        if(binding.state.cut<0)
        {
            const unsigned move=Gamepad::DPadLeft|Gamepad::DPadRight|Gamepad::DPadUp|Gamepad::DPadDown|
                Gamepad::StickLeft|Gamepad::StickRight|Gamepad::StickUp|Gamepad::StickDown|Gamepad::LB|Gamepad::RB;
            if(Gamepad::Pressed(move)) binding.state.selected=1-binding.state.selected;
            if(Gamepad::Pressed(Gamepad::A|Gamepad::Start)) binding.state.result=binding.state.selected+1;
        }
        if(Gamepad::Pressed(Gamepad::Back)) binding.state.result=2;
        seconds+=dt; ghostLife=std::max(0.f,ghostLife-dt);
        if(seconds>=nextGhost && binding.state.cut<0)
        {
            ghostLife=.35f; nextGhost=seconds+float(7+random()%9); sound.Glitch();
        }
        if(binding.state.result==1 && binding.state.cut<0){binding.state.cut=0;sound.Glitch();}
        if(binding.state.cut>=0)
        {
            binding.state.cut+=dt;
            if(binding.state.cut>=CutSeconds) return true;
        }
        Draw(window,renderer,seconds,ghostLife>0,binding.state); renderer.Present(true);
    }
    return false;
}
void StartScreen::ValidateAndCapture(HWND window,Renderer& renderer)
{
    Restore restore(renderer); Binding binding(window);
    auto require=[](bool ok){if(!ok)throw std::runtime_error("Title check failed");};
    SendMessageW(window,WM_KEYDOWN,VK_RETURN,0); require(binding.state.result==1);
    binding.state.result=0; SendMessageW(window,WM_KEYDOWN,VK_TAB,0);
    SendMessageW(window,WM_KEYDOWN,VK_RETURN,0); require(binding.state.result==2);
    binding.state.cut=.1f; binding.state.result=1;
    SendMessageW(window,WM_KEYDOWN,VK_TAB,0);require(binding.state.selected==1);
    binding.state.cut=-1;binding.state.selected=0;
    RECT client{}; GetClientRect(window,&client);
    binding.state.result=0;
    SendMessageW(window,WM_LBUTTONUP,0,MAKELPARAM(int(client.right*.1f),int(client.bottom*.8f)));
    require(binding.state.result==1);
    binding.state.result=0;
    SendMessageW(window,WM_LBUTTONUP,0,MAKELPARAM(0,0)); require(binding.state.result==0);
    SendMessageW(window,WM_KEYDOWN,VK_ESCAPE,0); require(binding.state.result==2);
    binding.state.result=0; SendMessageW(window,WM_CLOSE,0,0); require(binding.state.result==2);
    Draw(window,renderer,2,false,binding.state); renderer.SavePreview("title-preview.bmp");
    Draw(window,renderer,4.6f,true,binding.state); renderer.SavePreview("title-ghost.bmp");
    binding.state.cut=.14f;Draw(window,renderer,5,true,binding.state);renderer.SavePreview("title-cut.bmp");
    binding.state.cut=.5f;Draw(window,renderer,5,false,binding.state);renderer.SavePreview("title-black.bmp");
    require(Smooth(0)==0 && Smooth(1)==1);
}
