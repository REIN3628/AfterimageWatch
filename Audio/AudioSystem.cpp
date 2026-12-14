// 【このファイルの役割】効果音の生成と再生。
#include "AudioSystem.h"
#include "SpatialAudio.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <random>
#include <vector>
#include <windows.h>
#include <wrl/client.h>
#include <xaudio2.h>
// ビルド時に必要なライブラリをリンカーへ指定する。
#pragma comment(lib, "xaudio2.lib")
// ビルド時に必要なライブラリをリンカーへ指定する。
#pragma comment(lib, "ole32.lib")
struct AudioSystem::Impl
{
    Microsoft::WRL::ComPtr<IXAudio2> engine;
    IXAudio2MasteringVoice *master = nullptr;
    std::array<IXAudio2SourceVoice *, 8> voices{};
    std::array<std::vector<short>, 6> samples;
    bool ready = false, ownsCom = false;
    ~Impl()
    {
        for (auto *voice : voices)
            if (voice)
                voice->DestroyVoice();
        if (master)
            master->DestroyVoice();
        // 状態を開始時の値へ戻す。
        engine.Reset();
        if (ownsCom)
            CoUninitialize();
    }
};
AudioSystem::AudioSystem() : impl(std::make_unique<Impl>())
{
    impl->ownsCom = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    if (FAILED(XAudio2Create(impl->engine.GetAddressOf(), 0)))
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    if (FAILED(impl->engine->CreateMasteringVoice(&impl->master, 2, 44100)))
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    WAVEFORMATEX format{};
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 1;
    format.nSamplesPerSec = 44100;
    format.wBitsPerSample = 16;
    format.nBlockAlign = 2;
    format.nAvgBytesPerSec = 88200;
    for (auto &voice : impl->voices)
        if (FAILED(impl->engine->CreateSourceVoice(&voice, &format, XAUDIO2_VOICE_USEFILTER)))
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
    std::mt19937 random(42);
    std::uniform_real_distribution<float> noise(-1, 1);
    // 音声波形を最初に作り、再生中はこの配列を使い回す。毎フレームの確保を避ける。
    // サンプル数44100=1秒。sinは低音、noiseは擦れ、expは時間による減衰を作る。
    float screamPhase = 0; // 悲鳴は高さが変わるので、位相を少しずつ足して波を作る
    for (int cue = 0; cue < 6; ++cue)
    {
        int count = cue == 5 ? 44100 : cue == 3 ? 35280 : cue == 2 ? 22050 : 8820;
        auto &data = impl->samples[cue];
        // 配列の要素数を指定した数へ変更する。
        data.resize(count);
        for (int i = 0; i < count; ++i)
        {
            float t = i / 44100.0f, attack = std::min(1.0f, t * 500);
            float wave = 0;
            // 敵の足音は低音の重さに中音を重ね、小さいスピーカーでも気づきやすくする。
            if (cue == 0)
                // 正弦波で音の振動を作る 周波数を大きくすると高い音になる
                wave = (.55f * std::sin(6.283185f * 75 * t) + .25f * std::sin(6.283185f * 180 * t) +
                        .20f * noise(random)) *
                       std::exp(-t * 22);
            if (cue == 1)
                // 正弦波で音の振動を作る 周波数を大きくすると高い音になる
                wave = (.5f * noise(random) + .35f * std::sin(6.283185f * 480 * t)) * std::exp(-t * 14);
            if (cue == 2)
                // 正弦波で音の振動を作る 周波数を大きくすると高い音になる
                wave = (std::sin(6.283185f * (190 * t + 120 * t * t)) + .3f * noise(random)) *
                       std::exp(-t * 7) * .6f;
            // 低い息遣いは敵の実際の位置から鳴る。足を止めた敵の気配も残す。
            if (cue == 3)
                wave =
                    // 正弦波で音の振動を作る 周波数を大きくすると高い音になる
                    (.2f * std::sin(6.283185f * 48 * t) + .1f * noise(random)) * std::sin(3.14159f * t / .8f);
            // 自分の足音は少し高く短くして、敵の重い足音と区別する。
            if (cue == 4)
                // 正弦波で音の振動を作る 周波数を大きくすると高い音になる
                wave = (.45f * std::sin(6.283185f * 130 * t) + .2f * noise(random)) * std::exp(-t * 30);
            // 悲鳴：高い声が揺れながら下がっていく。倍音を重ねてかすれた叫びにし、最初に低い衝撃音を入れる
            if (cue == 5)
            {
                float pitch = 880 - 380 * t + 70 * std::sin(t * 37);
                screamPhase += 6.283185f * pitch / 44100.0f;
                float voice = 0;
                for (int k = 1; k <= 7; ++k)
                    voice += std::sin(screamPhase * k + .3f * k) / k;
                float rasp = noise(random) * (.35f + .25f * std::sin(t * 60));
                float hit = .9f * std::sin(6.283185f * 52 * t) * std::exp(-t * 9);
                wave = ((.55f * voice + rasp) * std::min(1.0f, t * 60) * std::exp(-t * 1.8f) + hit) * .9f;
            }
            // 値を指定した最小値から最大値の範囲へ収める。
            data[i] = static_cast<short>(std::clamp(wave * attack, -1.0f, 1.0f) * 22000);
        }
    }
    impl->ready = true;
}
AudioSystem::~AudioSystem() = default;
bool AudioSystem::Available() const
{
    return impl->ready;
}
void AudioSystem::Stop()
{
    for (auto *voice : impl->voices)
        if (voice)
        {
            // 再生中の音を停止する。
            voice->Stop();
            voice->FlushSourceBuffers();
        }
}
void AudioSystem::Play(Cue cue, DirectX::XMFLOAT3 source, DirectX::XMFLOAT3 listener, float yaw,
                       // 音源との間に壁があるかを用意する。後続の処理でこの値を利用する。
                       bool behindWall)
{
    if (!impl->ready)
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    const float dx = source.x - listener.x, dz = source.z - listener.z;
    float gain = AudioSettings::EnemyStepGain;
    float range = AudioSettings::EnemyStepRange;
    if (cue == Cue::Repair)
        gain = AudioSettings::RepairGain;
    if (cue == Cue::PlayerStep)
        gain = AudioSettings::PlayerStepGain;
    if (cue == Cue::Presence)
    {
        gain = AudioSettings::PresenceGain;
        range = AudioSettings::PresenceRange;
    }
    auto mix = SpatialAudio::Calculate(dx, dz, yaw, range, gain, behindWall);
    // 発見時の通知音だけは、距離に依存しない中央の音として扱う。
    if (cue == Cue::Alert)
        mix = {0.30f, 0.70710678f, 0.70710678f};
    if (cue == Cue::Scream)
        mix = {0.95f, 0.70710678f, 0.70710678f};
    if (mix.volume <= 0.0f)
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    IXAudio2SourceVoice *selected = nullptr;
    for (auto *voice : impl->voices)
    {
        XAUDIO2_VOICE_STATE state{};
        voice->GetState(&state);
        if (state.BuffersQueued == 0)
        {
            selected = voice;
            break;
        }
    }
    if (!selected)
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // 左右の出力比率。右側の敵は右耳で大きく聞こえ、振り向くと定位も変わる。
    float matrix[] = {mix.left, mix.right};
    selected->SetOutputMatrix(impl->master, 1, 2, matrix);
    selected->SetVolume(mix.volume);
    // 再利用したボイスに前の壁フィルターが残らないよう、毎回設定する。
    // 壁の有無は既存の遮蔽物判定を使用。反響や回折のシミュレーションではない。
    XAUDIO2_FILTER_PARAMETERS filter{};
    filter.Type = LowPassFilter;
    // XAudio2のLowPassFilterが受け取る値はHzではなく、0～1の係数。
    // 上限はサンプルレート/6。SDKの変換式に合わせて範囲内に収める。
    // 値を指定した最小値から最大値の範囲へ収める。
    const float cutoff =
        std::clamp(behindWall && cue != Cue::Alert
                       ? AudioSettings::WallCutoffHz
                       : AudioSettings::ClearCutoffHz,
                   0.0f, 7350.0f);
    // カットオフ周波数をXAudio2フィルターの係数へ変換する
    filter.Frequency = 2.0f * std::sin(3.14159265f * cutoff / 44100.0f);
    filter.OneOverQ = 1.0f;
    selected->SetFilterParameters(&filter);
    const auto &data = impl->samples[static_cast<int>(cue)];
    XAUDIO2_BUFFER buffer{};
    buffer.AudioBytes = static_cast<UINT32>(data.size() * sizeof(short));
    buffer.pAudioData = reinterpret_cast<const BYTE *>(data.data());
    buffer.Flags = XAUDIO2_END_OF_STREAM;
    if (SUCCEEDED(selected->SubmitSourceBuffer(&buffer)))
        selected->Start();
}
