// 【このファイルの役割】効果音の生成と再生。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// このファイルで使用する宣言を "AudioSystem.h" から読み込む。
#include "AudioSystem.h"
// このファイルで使用する宣言を "SpatialAudio.h" から読み込む。
#include "SpatialAudio.h"
// このファイルで使用する宣言を <algorithm> から読み込む。
#include <algorithm>
// このファイルで使用する宣言を <array> から読み込む。
#include <array>
// このファイルで使用する宣言を <cmath> から読み込む。
#include <cmath>
// このファイルで使用する宣言を <random> から読み込む。
#include <random>
// このファイルで使用する宣言を <vector> から読み込む。
#include <vector>
// このファイルで使用する宣言を <windows.h> から読み込む。
#include <windows.h>
// このファイルで使用する宣言を <wrl/client.h> から読み込む。
#include <wrl/client.h>
// このファイルで使用する宣言を <xaudio2.h> から読み込む。
#include <xaudio2.h>
// ビルド時に必要なライブラリをリンカーへ指定する。
#pragma comment(lib, "xaudio2.lib")
// ビルド時に必要なライブラリをリンカーへ指定する。
#pragma comment(lib, "ole32.lib")
// 関連する値や処理、状態の名前をひとつの型として定義する。
struct AudioSystem::Impl
// ここから処理・データのまとまりを開始する。
{
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    Microsoft::WRL::ComPtr<IXAudio2> engine;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    IXAudio2MasteringVoice *master = nullptr;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::array<IXAudio2SourceVoice *, 8> voices{};
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::array<std::vector<short>, 5> samples;
    // readyという名前の作業用データを用意する。右辺の値を初期値として設定する。
    bool ready = false, ownsCom = false;
    // Implを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    ~Impl()
    // ここから処理・データのまとまりを開始する。
    {
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (auto *voice : voices)
            // 条件 (voice) が成立すると、続く処理へ進む。
            if (voice)
                // DestroyVoiceを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                voice->DestroyVoice();
        // 条件 (master) が成立すると、続く処理へ進む。
        if (master)
            // DestroyVoiceを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            master->DestroyVoice();
        // 状態を開始時の値へ戻す。
        engine.Reset();
        // 条件 (ownsCom) が成立すると、続く処理へ進む。
        if (ownsCom)
            // CoUninitializeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            CoUninitialize();
        // ここまでで処理・データのまとまりを閉じる。
    }
    // ここまでで処理・データのまとまりを閉じる。
};
// AudioSystem::AudioSystemを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
AudioSystem::AudioSystem() : impl(std::make_unique<Impl>())
// ここから処理・データのまとまりを開始する。
{
    // impl->ownsComを、右辺の値へ更新する。
    impl->ownsCom = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    // 条件 (FAILED(XAudio2Create(impl->engine.GetAddressOf(), 0))) が成立すると、続く処理へ進む。
    if (FAILED(XAudio2Create(impl->engine.GetAddressOf(), 0)))
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // 条件 (FAILED(impl->engine->CreateMasteringVoice(&impl->master, 2, 44100))) が成立すると、続く処理へ進む。
    if (FAILED(impl->engine->CreateMasteringVoice(&impl->master, 2, 44100)))
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    WAVEFORMATEX format{};
    // format.wFormatTagを、右辺の値へ更新する。
    format.wFormatTag = WAVE_FORMAT_PCM;
    // format.nChannelsを、右辺の値へ更新する。
    format.nChannels = 1;
    // format.nSamplesPerSecを、右辺の値へ更新する。
    format.nSamplesPerSec = 44100;
    // format.wBitsPerSampleを、右辺の値へ更新する。
    format.wBitsPerSample = 16;
    // format.nBlockAlignを、右辺の値へ更新する。
    format.nBlockAlign = 2;
    // format.nAvgBytesPerSecを、右辺の値へ更新する。
    format.nAvgBytesPerSec = 88200;
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (auto &voice : impl->voices)
        // 条件 (FAILED(impl->engine->CreateSourceVoice(&voice, &format, XAUDIO2_VOICE_USEFILTER))) が成立すると、続く処理へ進む。
        if (FAILED(impl->engine->CreateSourceVoice(&voice, &format, XAUDIO2_VOICE_USEFILTER)))
            // この関数の残りの処理を行わず、呼び出し元へ戻る。
            return;
    // randomを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    std::mt19937 random(42);
    // noiseを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    std::uniform_real_distribution<float> noise(-1, 1);
    // 音声波形を最初に作り、再生中はこの配列を使い回す。毎フレームの確保を避ける。
    // サンプル数44100=1秒。sinは低音、noiseは擦れ、expは時間による減衰を作る。
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (int cue = 0; cue < 5; ++cue)
    // ここから処理・データのまとまりを開始する。
    {
        // countという名前の作業用データを用意する。右辺の値を初期値として設定する。
        int count = cue == 3 ? 35280 : cue == 2 ? 22050 : 8820;
        // dataという名前の作業用データを用意する。右辺の値を初期値として設定する。
        auto &data = impl->samples[cue];
        // 配列の要素数を指定した数へ変更する。
        data.resize(count);
        // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
        for (int i = 0; i < count; ++i)
        // ここから処理・データのまとまりを開始する。
        {
            // 2つの値の小さい方を選ぶ。
            float t = i / 44100.0f, attack = std::min(1.0f, t * 500);
            // waveという名前の作業用データを用意する。右辺の値を初期値として設定する。
            float wave = 0;
            // 敵の足音は低音の重さに中音を重ね、小さいスピーカーでも気づきやすくする。
            // 条件 (cue == 0) が成立すると、続く処理へ進む。
            if (cue == 0)
                // 角度から正弦を求め、向きを移動方向へ変換する。
                wave = (.55f * std::sin(6.283185f * 75 * t) + .25f * std::sin(6.283185f * 180 * t) +
                        // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                        .20f * noise(random)) *
                       // std::expを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                       std::exp(-t * 22);
            // 条件 (cue == 1) が成立すると、続く処理へ進む。
            if (cue == 1)
                // 角度から正弦を求め、向きを移動方向へ変換する。
                wave = (.5f * noise(random) + .35f * std::sin(6.283185f * 480 * t)) * std::exp(-t * 14);
            // 条件 (cue == 2) が成立すると、続く処理へ進む。
            if (cue == 2)
                // 角度から正弦を求め、向きを移動方向へ変換する。
                wave = (std::sin(6.283185f * (190 * t + 120 * t * t)) + .3f * noise(random)) *
                       // std::expを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
                       std::exp(-t * 7) * .6f;
            // 低い息遣いは敵の実際の位置から鳴る。足を止めた敵の気配も残す。
            // 条件 (cue == 3) が成立すると、続く処理へ進む。
            if (cue == 3)
                // waveを、右辺の値へ更新する。
                wave =
                    // 角度から正弦を求め、向きを移動方向へ変換する。
                    (.2f * std::sin(6.283185f * 48 * t) + .1f * noise(random)) * std::sin(3.14159f * t / .8f);
            // 自分の足音は少し高く短くして、敵の重い足音と区別する。
            // 条件 (cue == 4) が成立すると、続く処理へ進む。
            if (cue == 4)
                // 角度から正弦を求め、向きを移動方向へ変換する。
                wave = (.45f * std::sin(6.283185f * 130 * t) + .2f * noise(random)) * std::exp(-t * 30);
            // 値を指定した最小値から最大値の範囲へ収める。
            data[i] = static_cast<short>(std::clamp(wave * attack, -1.0f, 1.0f) * 22000);
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // impl->readyを、右辺の値へ更新する。
    impl->ready = true;
    // ここまでで処理・データのまとまりを閉じる。
}
// AudioSystemを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
AudioSystem::~AudioSystem() = default;
// AudioSystem::Available関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
bool AudioSystem::Available() const
// ここから処理・データのまとまりを開始する。
{
    // 計算した impl->ready を呼び出し元へ返す。
    return impl->ready;
    // ここまでで処理・データのまとまりを閉じる。
}
// AudioSystem::Stop関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void AudioSystem::Stop()
// ここから処理・データのまとまりを開始する。
{
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (auto *voice : impl->voices)
        // 条件 (voice) が成立すると、続く処理へ進む。
        if (voice)
        // ここから処理・データのまとまりを開始する。
        {
            // 再生中の音を停止する。
            voice->Stop();
            // FlushSourceBuffersを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
            voice->FlushSourceBuffers();
            // ここまでで処理・データのまとまりを閉じる。
        }
    // ここまでで処理・データのまとまりを閉じる。
}
// AudioSystem::Play関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
void AudioSystem::Play(Cue cue, DirectX::XMFLOAT3 source, DirectX::XMFLOAT3 listener, float yaw,
                       // 音源との間に壁があるかを用意する。後続の処理でこの値を利用する。
                       bool behindWall)
// ここから処理・データのまとまりを開始する。
{
    // 条件 (!impl->ready) が成立すると、続く処理へ進む。
    if (!impl->ready)
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // X方向の移動量を用意する。右辺の値を初期値として設定する。
    const float dx = source.x - listener.x, dz = source.z - listener.z;
    // gainという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float gain = AudioSettings::EnemyStepGain;
    // rangeという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float range = AudioSettings::EnemyStepRange;
    // 条件 (cue == Cue::Repair) が成立すると、続く処理へ進む。
    if (cue == Cue::Repair)
        // gainを、右辺の値へ更新する。
        gain = AudioSettings::RepairGain;
    // 条件 (cue == Cue::PlayerStep) が成立すると、続く処理へ進む。
    if (cue == Cue::PlayerStep)
        // gainを、右辺の値へ更新する。
        gain = AudioSettings::PlayerStepGain;
    // 条件 (cue == Cue::Presence) が成立すると、続く処理へ進む。
    if (cue == Cue::Presence)
    // ここから処理・データのまとまりを開始する。
    {
        // gainを、右辺の値へ更新する。
        gain = AudioSettings::PresenceGain;
        // rangeを、右辺の値へ更新する。
        range = AudioSettings::PresenceRange;
        // ここまでで処理・データのまとまりを閉じる。
    }
    // mixという名前の作業用データを用意する。右辺の値を初期値として設定する。
    auto mix = SpatialAudio::Calculate(dx, dz, yaw, range, gain, behindWall);
    // 発見時の通知音だけは、距離に依存しない中央の音として扱う。
    // 条件 (cue == Cue::Alert) が成立すると、続く処理へ進む。
    if (cue == Cue::Alert)
        // mixを、右辺の値へ更新する。
        mix = {0.30f, 0.70710678f, 0.70710678f};
    // 条件 (mix.volume <= 0.0f) が成立すると、続く処理へ進む。
    if (mix.volume <= 0.0f)
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    IXAudio2SourceVoice *selected = nullptr;
    // 指定した範囲・要素を順に取り出し、同じ処理を繰り返す。
    for (auto *voice : impl->voices)
    // ここから処理・データのまとまりを開始する。
    {
        // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
        XAUDIO2_VOICE_STATE state{};
        // GetStateを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        voice->GetState(&state);
        // 条件 (state.BuffersQueued == 0) が成立すると、続く処理へ進む。
        if (state.BuffersQueued == 0)
        // ここから処理・データのまとまりを開始する。
        {
            // selectedを、右辺の値へ更新する。
            selected = voice;
            // 現在の繰り返し、またはswitchの分岐から抜ける。
            break;
            // ここまでで処理・データのまとまりを閉じる。
        }
        // ここまでで処理・データのまとまりを閉じる。
    }
    // 条件 (!selected) が成立すると、続く処理へ進む。
    if (!selected)
        // この関数の残りの処理を行わず、呼び出し元へ戻る。
        return;
    // 左右の出力比率。右側の敵は右耳で大きく聞こえ、振り向くと定位も変わる。
    // matrixという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float matrix[] = {mix.left, mix.right};
    // SetOutputMatrixを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    selected->SetOutputMatrix(impl->master, 1, 2, matrix);
    // SetVolumeを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    selected->SetVolume(mix.volume);
    // 再利用したボイスに前の壁フィルターが残らないよう、毎回設定する。
    // 壁の有無は既存の遮蔽物判定を使用。反響や回折のシミュレーションではない。
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    XAUDIO2_FILTER_PARAMETERS filter{};
    // filter.Typeを、右辺の値へ更新する。
    filter.Type = LowPassFilter;
    // XAudio2のLowPassFilterが受け取る値はHzではなく、0～1の係数。
    // 上限はサンプルレート/6。SDKの変換式に合わせて範囲内に収める。
    // 値を指定した最小値から最大値の範囲へ収める。
    const float cutoff =
        std::clamp(behindWall && cue != Cue::Alert
                       ? AudioSettings::WallCutoffHz
                       // 直前から続く宣言・式の入力値を指定する。括弧でつながった行を一つの処理として読む。
                       : AudioSettings::ClearCutoffHz,
                   // 配列や構造体へ渡す初期値・表示文字列を指定する。並び順は宣言の順番に対応する。
                   0.0f, 7350.0f);
    // 角度から正弦を求め、向きを移動方向へ変換する。
    filter.Frequency = 2.0f * std::sin(3.14159265f * cutoff / 44100.0f);
    // filter.OneOverQを、右辺の値へ更新する。
    filter.OneOverQ = 1.0f;
    // SetFilterParametersを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    selected->SetFilterParameters(&filter);
    // dataという名前の作業用データを用意する。右辺の値を初期値として設定する。
    const auto &data = impl->samples[static_cast<int>(cue)];
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    XAUDIO2_BUFFER buffer{};
    // buffer.AudioBytesを、右辺の値へ更新する。
    buffer.AudioBytes = static_cast<UINT32>(data.size() * sizeof(short));
    // buffer.pAudioDataを、右辺の値へ更新する。
    buffer.pAudioData = reinterpret_cast<const BYTE *>(data.data());
    // buffer.Flagsを、右辺の値へ更新する。
    buffer.Flags = XAUDIO2_END_OF_STREAM;
    // 条件 (SUCCEEDED(selected->SubmitSourceBuffer(&buffer))) が成立すると、続く処理へ進む。
    if (SUCCEEDED(selected->SubmitSourceBuffer(&buffer)))
        // Startを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
        selected->Start();
    // ここまでで処理・データのまとまりを閉じる。
}
