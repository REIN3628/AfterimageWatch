// 【このファイルの役割】DirectXによる描画。
// 【読み方】直前の日本語コメントと、その次のコードをセットで読んでください。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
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
    // 4という名前の作業用データを用意する。後続の処理でこの値を利用する。
    float4 modelOffset;
    // 4という名前の作業用データを用意する。後続の処理でこの値を利用する。
    float4 atmosphere;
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
    // sineという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float sine=sin(modelOffset.w),cosine=cos(modelOffset.w);
    // 3という名前の作業用データを用意する。右辺の値を初期値として設定する。
    float3 p=float3(v.position.x*cosine+v.position.z*sine,v.position.y,-v.position.x*sine+v.position.z*cosine)+modelOffset.xyz;
    // o.positionを、右辺の値へ更新する。
    o.position=mul(float4(p,1),viewProjection);
    // o.worldを、右辺の値へ更新する。
    o.world=p; o.normal=float3(v.normal.x*cosine+v.normal.z*sine,v.normal.y,-v.normal.x*sine+v.normal.z*cosine); o.color=v.color; return o;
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
    float diffuse=(.25+.3*saturate(dot(normalize(i.normal),normalize(float3(.4,.9,-.3)))))*atmosphere.x;
    // カメラ方向の円錐光。影を生成する方式ではない簡易懐中電灯。
    // coneという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float cone=smoothstep(.80,.96,dot(ray,forwardLight.xyz));
    // incidenceという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float incidence=saturate(dot(normalize(i.normal),-ray));
    // 懐中電灯の点灯状態を用意する。右辺の値を初期値として設定する。
    float flashlight=cone*incidence*forwardLight.w*2.4/(1+distanceToEye*distanceToEye*.045);
    // 表示灯は懐中電灯で白飛びさせず、未修復/修復済みの色を保つ。
    // 3という名前の作業用データを用意する。右辺の値を初期値として設定する。
    float3 color=i.color.a>0 ? i.color.rgb*(.65+.3*i.color.a)*max(.12,atmosphere.x) : i.color.rgb*(diffuse+flashlight);
    // fogという名前の作業用データを用意する。右辺の値を初期値として設定する。
    float fog=1-exp(-distanceToEye*.025);
    // 色を、右辺の値へ更新する。
    color=lerp(color,float3(.018,.028,.04),fog);
    // 計算した float4(pow(saturate(color),1/2.2),1) を呼び出し元へ返す。
    return float4(pow(saturate(color),1/2.2),1);
// ここまでで処理・データのまとまりを閉じる。
}
)";
