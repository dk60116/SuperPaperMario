// === 전역 변수 ===
float g_fTimeAcc;
float g_fSpread;
float g_fDuration;

texture g_Texture;
sampler2D g_Sampler = sampler_state
{
    Texture = <g_Texture>;
    MinFilter = LINEAR;
    MagFilter = LINEAR;
    MipFilter = LINEAR;
    AddressU = CLAMP;
    AddressV = CLAMP;
};

// === 행렬 ===
float4x4 g_WorldMatrix;
float4x4 g_ViewMatrix;
float4x4 g_ProjMatrix;

// === 구조체 정의 ===
struct VS_IN
{
    float3 vPosition : POSITION;
    float2 vTexcoord : TEXCOORD0;
};

struct VS_OUT
{
    float4 vPosition : POSITION;
    float2 vTexcoord : TEXCOORD0;
};

// === Vertex Shader ===
VS_OUT VS_MAIN(VS_IN In)
{
    VS_OUT Out = (VS_OUT) 0;

    float4 worldPos = mul(float4(In.vPosition, 1.0f), g_WorldMatrix);
    float4 viewPos = mul(worldPos, g_ViewMatrix);
    Out.vPosition = mul(viewPos, g_ProjMatrix);

    Out.vTexcoord = In.vTexcoord;
    return Out;
}

// === Pixel Shader ===
float4 PS_MAIN(VS_OUT In) : COLOR
{
    float2 uv = In.vTexcoord;
    float fProgress = saturate(g_fTimeAcc / g_fDuration);

    // 왼쪽 아래에서 오른쪽 위로 말리는 기준 (대각선 기준)
    float fDiag = uv.x + (1.0 - uv.y); // (0,1) → (1,0)

    if (fDiag < fProgress)
    {
        // 잘린 픽셀을 오른쪽 위로 날려버림
        float2 flyOffset = float2(0.3, -0.3) * (fProgress - fDiag);
        float2 flyUV = uv + flyOffset;

        // 안정성 확보
        flyUV = clamp(flyUV, 0.0, 1.0);

        return tex2D(g_Sampler, flyUV);
    }
    else
    {
        return tex2D(g_Sampler, uv);
    }
}

// === Technique ===
technique DefaultTechnique
{
    pass P0
    {
        Lighting = FALSE;
        CullMode = NONE;
        ZEnable = TRUE;

        VertexShader = compile vs_2_0 VS_MAIN();
        PixelShader = compile ps_2_0 PS_MAIN();
    }
}