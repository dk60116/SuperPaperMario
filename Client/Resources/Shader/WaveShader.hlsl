float2 g_CenterPos; // 중심 좌표 (0~1)
float g_fTotalTimeDelta; // 누적 시간
float g_Radian, g_fDeadTime;
texture g_Texture;
matrix g_WorldMatrix, g_ViewMatrix, g_ProjMatrix;

sampler DiffuseSampler = sampler_state
{
    Texture = <g_Texture>;
    MinFilter = LINEAR;
    MagFilter = LINEAR;
    MipFilter = LINEAR;
};

struct VS_IN
{
    float4 vPosition : POSITION;
    float2 vTexcoord : TEXCOORD0;
};

struct VS_OUT
{
    float4 vPosition : POSITION;
    float2 vTexcoord : TEXCOORD0;
};

VS_OUT VS_MAIN(VS_IN In)
{
   
    VS_OUT Out;
    
    float4 LocalPos = In.vPosition;

    float4 vPosition = mul(LocalPos, g_WorldMatrix);
    vPosition = mul(vPosition, g_ViewMatrix);
    vPosition = mul(vPosition, g_ProjMatrix);
    
    Out.vPosition = vPosition;
    Out.vTexcoord = In.vTexcoord;
    return Out;
}

struct PS_OUT
{
    float4 vColor : COLOR0;
};

PS_OUT PS_MAIN(VS_OUT In)
{
    PS_OUT Out;
    
    float2 uv = In.vTexcoord;

    float2 dir = uv - g_CenterPos;
    float dist = length(dir) / g_CenterPos;
    if (dist < 1.0)
    {
        uv = g_CenterPos + normalize(dir) * pow(dist, 2) * 0.8;
    }
    
    //// 수직 웨이브 효과
    //if(g_fTotalTimeDelta > 1)
    //    uv.y += sin(uv.x * 30 + (g_fTotalTimeDelta - 1) * 5.f) * 0.2;

    Out.vColor = tex2D(DiffuseSampler, uv);
    return Out;
}

technique Technique0
{
    pass Pass0
    {
        VertexShader = compile vs_2_0 VS_MAIN();
        PixelShader = compile ps_2_0 PS_MAIN();
    }
}