// 【このファイルの役割】画面全体の後処理（ポストエフェクト）のシェーダー。
// 同じヘッダーが複数回読み込まれても定義が重複しないようにする。
#pragma once
// 3D空間をいったん画面と同じ大きさの画像（シーンテクスチャ）へ描き、
// その画像を画面いっぱいの三角形に貼り直すときに、ここで色や位置を加工する。
// HUDや文字はこの後に描くので、文字は歪まず読みやすいまま残る。
//
// 効果の一覧（強さは開発用調整パネル F1 から変更できる。0で無効）
//   ビネット      : 画面の四隅を暗くする。恐怖度が上がると暗い範囲が広がり、70%以上で鼓動のように脈打つ
//   フィルムグレイン: 細かいノイズ。暗い部分ほど強く、のっぺりした暗闇に質感を出す
//   色収差        : 画面の外側ほど赤と青がずれる。恐怖度30%から強くなる
//   恐怖の歪み    : 恐怖度60%以上で画面がわずかに波打ち、色が抜けていく
//   監視カメラ    : 監視モニター中だけ、ブラウン管のような樽型の歪みと緑がかった色、流れる帯
//   ジャンプスケア : 幽霊の顔と伸びてくる手を、画像を使わず数式だけで描く（約0.9秒）
inline constexpr char PostShader[] = R"(
cbuffer Post : register(b0) {
    float4 screen;   // x=幅 y=高さ z=経過時間（秒） w=恐怖度（0〜1）
    float4 amount;   // x=ビネット y=グレイン z=色収差 w=恐怖の歪み
    float4 camera;   // x=監視カメラ効果の強さ（0なら通常の視点）
    float4 scare;    // x=ジャンプスケアの進行（0〜1） y=1なら表示中
};
Texture2D scene : register(t0);
SamplerState linearClamp : register(s0);
struct Output { float4 position:SV_POSITION; float2 uv:TEXCOORD0; };

// 頂点バッファを使わず、頂点番号0,1,2だけで画面全体を覆う大きな三角形を作る。
Output VS(uint id:SV_VertexID) {
    Output o;
    float2 uv=float2((id<<1)&2,id&2);
    o.uv=uv;
    o.position=float4(uv*float2(2,-2)+float2(-1,1),0,1);
    return o;
}

// 画素の位置から0〜1の疑似乱数を作る。時間を混ぜて毎フレーム模様を変える。
float Hash(float2 p) {
    p=frac(p*float2(443.897,441.423));
    p+=dot(p,p.yx+19.19);
    return frac((p.x+p.y)*p.x);
}

// ---- ジャンプスケア用の図形 ------------------------------------------------
// 0〜1のなめらかな乱数。髪の毛のうねりや肌のムラに使う。
float Noise2(float2 p) {
    float2 c=floor(p), f=frac(p), u=f*f*(3-2*f);
    float a=frac(sin(dot(c,float2(127.1,311.7)))*43758.5453);
    float b=frac(sin(dot(c+float2(1,0),float2(127.1,311.7)))*43758.5453);
    float d=frac(sin(dot(c+float2(0,1),float2(127.1,311.7)))*43758.5453);
    float e=frac(sin(dot(c+float2(1,1),float2(127.1,311.7)))*43758.5453);
    return lerp(lerp(a,b,u.x),lerp(d,e,u.x),u.y);
}
// 楕円の内側で1未満になる距離。顔・目・口の形に使う。
float Ell(float2 q,float2 c,float2 r) { return length((q-c)/r); }
// 線分までの距離。指の形に使う。
float Seg(float2 p,float2 a,float2 b) {
    float2 pa=p-a, ba=b-a;
    return length(pa-ba*saturate(dot(pa,ba)/dot(ba,ba)));
}
// 幽霊の顔と長い黒髪。alphaは描く量（0なら背景のまま）。
float3 Ghost(float2 q,float t,out float alpha) {
    // 輪郭：叫んで顎が下がった細長い顔。ノイズで輪郭を少し崩す
    float jaw=smoothstep(0,.35,q.y)*.35;
    float fd=Ell(float2(q.x*(1+jaw),q.y),float2(0,.02),float2(.19,.34))+(Noise2(q*5+float2(2,0))-.5)*.08;
    float faceA=1-smoothstep(.93,1,fd);
    // 左上からの強い光で陰影を付けた青白い肌
    float light=saturate(.75-.6*q.x-.3*q.y);
    float3 sk=float3(.62,.65,.72)*saturate(1.1-.6*fd*fd)*(.55+.55*light);
    sk*=.85+.15*Noise2(q*30+float2(3,0));
    // 深く落ちくぼんだ目元と、小さな瞳の見開いた目
    float so=min(Ell(q,float2(-.08,-.085),float2(.075,.06)),Ell(q,float2(.085,-.08),float2(.075,.06)));
    sk*=lerp(.10,1,smoothstep(.25,1.2,so));
    float ey=min(Ell(q,float2(-.08,-.083),float2(.034,.024)),Ell(q,float2(.085,-.078),float2(.034,.024)));
    sk=lerp(sk,float3(.70,.68,.64)*(1-.35*smoothstep(.3,.95,ey)),1-smoothstep(.75,1,ey));
    float pu=min(length(q-float2(-.078,-.081)),length(q-float2(.087,-.076)));
    sk=lerp(sk,float3(0,0,0),1-smoothstep(.005,.009,pu));
    // こけた頬と鼻の影
    float ch=min(Ell(q,float2(-.12,.06),float2(.05,.09)),Ell(q,float2(.12,.06),float2(.05,.09)));
    sk*=lerp(.6,1,smoothstep(.3,1.2,ch));
    sk*=lerp(.55,1,smoothstep(.4,1.3,Ell(q,float2(0,.02),float2(.02,.05))));
    // 叫ぶ口：縦に大きく開き、形が細かく震える
    float m=Ell(q,float2(0,.19),float2(.06+.012*sin(t*45),.12))+(Noise2(q*12)-.5)*.25;
    sk*=lerp(.35,1,smoothstep(1,1.6,m));
    sk=lerp(sk,float3(.02,.01,.01)*(1+2*saturate(1-m))*.5,1-smoothstep(.8,1,m));
    // 黒髪：顔の後ろの大きな塊と、顔の前に垂れる毛束。隙間から片目だけが見える
    float3 hairCol=float3(.012,.012,.016);
    float rag=.15*Noise2(float2(q.x*10,3.3));
    float mass=1-smoothstep(.88-rag,1-rag,Ell(q,float2(0,.15),float2(.62,.95)));
    float wx=q.x+.03*sin(q.y*6+Noise2(float2(q.x*5,q.y*2))*5);
    float eyeBand=(q.y+.08)/.08; // 目の高さで髪の隙間を少し広げる（負の値をpowに渡さないよう掛け算で2乗）
    float gap=.08+.04*Noise2(float2(7,q.y*6))+.04*exp(-eyeBand*eyeBand);
    float centre=-.035+.02*sin(q.y*5);
    float side=smoothstep(gap-.03,gap+.05,abs(wx-centre));
    float fringe=1-smoothstep(-.30,-.17,q.y+.05*Noise2(float2(q.x*20,0)));
    float strands=smoothstep(.5,.66,Noise2(float2(wx*110,q.y*1.1)))*.9+smoothstep(.55,.7,Noise2(float2(wx*45+9,q.y*.7)))*.7;
    float over=saturate(max(side,fringe)+strands*saturate(.25+side)*.8);
    over=max(over,(1-smoothstep(.02,.07,abs(wx-.10)))*smoothstep(-.25,0,q.y)*.85*smoothstep(.4,.6,Noise2(float2(wx*60,q.y))));
    float3 col=lerp(sk,hairCol,over*faceA);
    col=lerp(col,hairCol,mass*(1-faceA));
    col+=smoothstep(.75,.95,Noise2(float2(wx*150,q.y*2.5)))*.06*saturate(mass)*(over*faceA+(1-faceA));
    alpha=max(faceA,mass);
    return col;
}
// カメラの目の前まで伸びてくる手。近すぎてピントが合わないので輪郭をぼかす。
float3 Hand(float2 q,out float alpha) {
    float2 p=q+float2(.55,-.38);
    float s=Seg(p,float2(-.12,-.12),float2(-.30,-.42))-.045;
    s=min(s,Seg(p,float2(-.02,-.15),float2(-.05,-.52))-.045);
    s=min(s,Seg(p,float2(.08,-.13),float2(.16,-.48))-.045);
    s=min(s,Seg(p,float2(.15,-.08),float2(.30,-.36))-.045);
    s=min(s,Seg(p,float2(.17,.03),float2(.36,-.08))-.045);
    float dd=min(s/.1,Ell(p,float2(0,0),float2(.19,.16))-1);
    alpha=(1-smoothstep(-.6,.35,dd))*.95;
    return float3(.55,.56,.62)*(.75+.25*saturate(-dd));
}
// --------------------------------------------------------------------------

float4 PS(Output i):SV_TARGET {
    float time=screen.z, fear=saturate(screen.w), cam=camera.x;
    float2 uv=i.uv;

    // 監視カメラ：中心から離れるほど外側へ膨らませ、ブラウン管の丸い画面に見せる。
    if(cam>0) {
        float2 c=uv*2-1;
        c*=1+dot(c,c)*.07*cam;
        uv=c*.5+.5;
    }

    // 恐怖の歪み：60%を超えると画面がゆっくり波打つ。
    float dread=saturate((fear-.6)/.4)*amount.w;
    uv.x+=sin(uv.y*23+time*3.1)*.0028*dread;
    uv.y+=sin(uv.x*17-time*2.3)*.0018*dread;

    // 色収差：中心からの方向へ赤を外側、青を内側にずらして読み込む。
    float2 fromCenter=uv-.5;
    float shift=(.002+.012*saturate((fear-.3)/.7))*amount.z+.006*cam;
    float3 color;
    color.r=scene.Sample(linearClamp,uv+fromCenter*shift).r;
    color.g=scene.Sample(linearClamp,uv).g;
    color.b=scene.Sample(linearClamp,uv-fromCenter*shift).b;

    // 恐怖で色が抜けていく。白黒に近づくほど不安な画面になる。
    float gray=dot(color,float3(.299,.587,.114));
    color=lerp(color,gray.xxx,.5*saturate((fear-.5)/.5)*amount.w);

    // 監視カメラ：緑がかった単色寄りの映像と、下から上へゆっくり流れる明るい帯。
    if(cam>0) {
        color=lerp(color,gray*float3(.80,1.06,.93),.6*cam);
        float band=frac(i.uv.y-time*.07);
        color*=1+.08*cam*smoothstep(.0,.03,band)*(1-smoothstep(.03,.09,band));
    }

    // ジャンプスケア：周りを暗くし、幽霊の顔が画面いっぱいまで迫る。最初の数フレームは白く光らせる
    if(scare.y>0) {
        float p=saturate(scare.x), ease=1-pow(1-p,4);
        float aspectS=screen.x/max(screen.y,1);
        float2 shake=float2(sin(p*90),sin(p*77+1))*float2(.015,.012)*(1-p*.5);
        float2 c=(i.uv-.5)*float2(aspectS,1)-shake;
        float s=lerp(.7,2.0,ease);
        float3 bg=color*.15;
        // 赤・緑・青を少しずつずらして描き、強い色収差にする
        float2 ab=c*.012;
        float aR,aG,aB;
        float3 gR=Ghost((c+ab)/s+float2(0,.06),p,aR);
        float3 gG=Ghost(c/s+float2(0,.06),p,aG);
        float3 gB=Ghost((c-ab)/s+float2(0,.06),p,aB);
        float3 g=float3(lerp(bg.r,gR.r,aR),lerp(bg.g,gG.g,aG),lerp(bg.b,gB.b,aB));
        float ha;
        float3 h=Hand(c/lerp(.9,1.7,ease),ha);
        g=lerp(g,h,ha);
        g=lerp(g,float3(.85,.88,.9),(1-smoothstep(0,.06,p))*.6);
        color=lerp(g,color,smoothstep(.88,1,p));
        gray=dot(color,float3(.299,.587,.114));
        cam=max(cam,.35*(1-smoothstep(.88,1,p)));
    }

    // ビネット：画面の縦横比を考えた中心からの距離で、外側ほど暗くする。
    float aspect=screen.x/max(screen.y,1);
    float d=length((i.uv-.5)*float2(aspect,1));
    float inner=lerp(.45,.22,fear), outer=lerp(1.15,.80,fear);
    float pulse=1+.35*pow(saturate(sin(time*7.4)),8)*saturate((fear-.7)/.3); // 鼓動
    float darkness=amount.x*(.35+.5*fear)*pulse+.25*cam;
    color*=1-saturate(darkness*smoothstep(inner,outer,d));

    // フィルムグレイン：暗い部分ほど強く。監視カメラ映像ではさらに粗くする。
    float noise=Hash(i.position.xy+frac(time*7.13)*917)-.5;
    float grain=(.035+.035*fear)*amount.y+.05*cam;
    color+=noise*grain*(1-saturate(gray)*.7);

    // 監視カメラで膨らませた結果、画像の外を読む部分は黒い縁にする。
    if(cam>0 && (uv.x<0 || uv.x>1 || uv.y<0 || uv.y>1)) color=0;
    return float4(saturate(color),1);
}
)";
