// 【このファイルの役割】DirectXによる描画。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// HLSLはGPUで動くプログラム。VSは頂点位置、PSは画素の色を計算する。
// GPU用シェーダーのソース文字列。内部の計算はGPU上で動きます。
inline constexpr char StageShader[] = R"(
cbuffer Frame : register(b0) {
    row_major float4x4 viewProjection;
    float4 eye;
    float4 forwardLight;
    float4 modelOffset;
    float4 atmosphere;
};
struct Input { float3 position:POSITION; float3 normal:NORMAL; float4 color:COLOR; };
struct Output { float4 position:SV_POSITION; float3 world:TEXCOORD0; float3 normal:TEXCOORD1; float4 color:COLOR; };
Output VS(Input v) {
    Output o;
    float sine=sin(modelOffset.w),cosine=cos(modelOffset.w);
    float3 p=float3(v.position.x*cosine+v.position.z*sine,v.position.y,-v.position.x*sine+v.position.z*cosine)+modelOffset.xyz;
    o.position=mul(float4(p,1),viewProjection);
    o.world=p; o.normal=float3(v.normal.x*cosine+v.normal.z*sine,v.normal.y,-v.normal.x*sine+v.normal.z*cosine); o.color=v.color; return o;
}
float4 PS(Output i):SV_TARGET {
    float3 toSurface=i.world-eye.xyz;
    float distanceToEye=max(length(toSurface),.001);
    float3 ray=toSurface/distanceToEye;
    float diffuse=(.25+.3*saturate(dot(normalize(i.normal),normalize(float3(.4,.9,-.3)))))*atmosphere.x;
    // カメラ方向の円錐光。影を生成する方式ではない簡易懐中電灯。
    float cone=smoothstep(.80,.96,dot(ray,forwardLight.xyz));
    float incidence=saturate(dot(normalize(i.normal),-ray));
    float flashlight=cone*incidence*forwardLight.w*2.4/(1+distanceToEye*distanceToEye*.045);
    // 表示灯は懐中電灯で白飛びさせず、未修復/修復済みの色を保つ。
    float3 color=i.color.a>0 ? i.color.rgb*(.65+.3*i.color.a)*max(.12,atmosphere.x) : i.color.rgb*(diffuse+flashlight);
    // 距離に応じて暗闇へ溶かす atmosphere.y は ImGui から渡す距離
    float fog=smoothstep(atmosphere.y*.25,atmosphere.y,distanceToEye);
    color=lerp(color,float3(.001,.002,.003),fog);
    // Reinhard式で明部の白飛びを抑えてからディスプレイ向けにガンマ変換
    color=max(color*atmosphere.z,0);
    color=color/(1+color);
    return float4(pow(saturate(color),1/2.2),1);
}
)";
