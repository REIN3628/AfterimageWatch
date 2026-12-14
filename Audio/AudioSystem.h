// 【このファイルの役割】効果音の生成と再生。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
#include <DirectXMath.h>
#include <memory>
// 音量・左右定位・遮蔽物による減衰。音素材は自前合成なので追加ダウンロード不要。
class AudioSystem
{
  public:
    enum class Cue
    {
        Footstep,
        Repair,
        Alert,
        Presence,
        PlayerStep,
        Scream // ジャンプスケアの悲鳴。距離に関係なく正面から大きく鳴る
    };
    AudioSystem();
    ~AudioSystem();
    bool Available() const;
    void Play(Cue, DirectX::XMFLOAT3 source, DirectX::XMFLOAT3 listener, float yaw, bool behindWall = false);
    void Stop();

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};
