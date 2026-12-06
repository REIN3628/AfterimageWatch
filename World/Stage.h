// 【このファイルの役割】ステージの配置と衝突。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// ステージの「設計図」。DirectXを知らなくても、このファイルで部屋と家具を変更できる。
// 単位はm。X=左右、Y=上下、Z=奥行き。箱のpositionは中心、sizeは幅・高さ・奥行き。
// このファイルで使用する宣言を <DirectXMath.h> から読み込む。
#include <DirectXMath.h>
// このファイルで使用する宣言を <algorithm> から読み込む。
#include <algorithm>
// このファイルで使用する宣言を <array> から読み込む。
#include <array>
// このファイルで使用する宣言を <cmath> から読み込む。
#include <cmath>
// このファイルで使用する宣言を <vector> から読み込む。
#include <vector>

// 関連する値や処理、状態の名前をひとつの型として定義する。
struct StageBox
// ここから処理・データのまとまりを開始する。
{
    // 位置を用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 position, size, color;
    // emissionという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float emission = 0; // 0は通常の面。1は光源風に明るく描画する面。
    // solidという名前の作業用データを用意する。右辺の値を初期値として設定する。
    bool solid = true; // falseなら装飾であり、移動を妨げない。
    // ここまでで処理・データのまとまりを閉じる。
};

// 関連する値や処理、状態の名前をひとつの型として定義する。
class Stage
// ここから処理・データのまとまりを開始する。
{
    // クラスの外から呼び出せる関数・変更できる値を宣言する。
  public:
    // Widthという名前の作業用データを用意する。右辺の値を初期値として設定する。
    static constexpr int Width = 42, Depth = 41;
    // Tileという名前の作業用データを用意する。右辺の値を初期値として設定する。
    static constexpr float Tile = 1.5f;
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::array<std::array<bool, Width>, Depth> walkable{};
    // この宣言・式をここで確定する。直前の行から続く場合は、その入力値や型の一部になる。
    std::vector<StageBox> boxes;

    // Stageを呼び出すための引数や宣言を指定する。引数は括弧内の順番で渡される。
    Stage();

    // Spawnという名前の作業用データを用意する。後続の処理でこの値を利用する。
    DirectX::XMFLOAT3 Spawn() const
    // ここから処理・データのまとまりを開始する。
    {
        // 計算した {15, 1.65f, 5.25f} を呼び出し元へ返す。
        return {15, 1.65f, 5.25f};
        // ここまでで処理・データのまとまりを閉じる。
    }

    // プレイヤーを半径30cmの円として箱と衝突判定。平らな1階建て専用。
    // CanStand関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool CanStand(float x, float z) const;

    // クラスの内部だけで使用する値・補助処理を宣言する。
  private:
    // Room関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Room(int x0, int z0, int x1, int z1);
    // IsFloor関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    bool IsFloor(int x, int z) const;
    // Add関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void Add(DirectX::XMFLOAT3 p, DirectX::XMFLOAT3 size, DirectX::XMFLOAT3 color, bool solid = true,
             // emissionという名前の作業用データを用意する。右辺の値を初期値として設定する。
             float emission = 0);
    // BuildStructure関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void BuildStructure();
    // BuildFurniture関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void BuildFurniture();

    // BuildAnnexFurniture関数を定義・宣言する。括弧内は受け取る値、名前の前は戻り値の型。
    void BuildAnnexFurniture();
    // ここまでで処理・データのまとまりを閉じる。
};
