matrix g_WorldMatrix, g_ViewMatrix, g_ProjMatrix;
float3 g_TargetWorldPos, g_CenterPos;
float g_fTimeDelta, g_fTotalTimeDelta;
float g_Radian;

//텍스쳐는 디바이스에서 자동 설정
texture g_DiffuseTexture;

sampler DiffuseSampler = sampler_state
{
    Texture = (g_DiffuseTexture);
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

    if(g_fTotalTimeDelta > 2)
    {
        float3 RotatePos = vPosition - g_CenterPos;

        if(g_WorldMatrix[1][2] > -0.2 && g_WorldMatrix[2][0] < 0.2)
        {
            //2D
            //회전 위치 중심 구하기.

            float NewX = cos(g_Radian) * RotatePos.x - sin(g_Radian) * RotatePos.y;
            vPosition.x = g_CenterPos.x + NewX;

            float NewY = sin(g_Radian) * RotatePos.x + cos(g_Radian) * RotatePos.y;
            vPosition.y = g_CenterPos.y + NewY;

            vPosition.xy= lerp(vPosition.xy,g_TargetWorldPos.xy,(g_fTotalTimeDelta - 2) / 1.5);
        }
        else
        {
            //3D
            //회전 위치 중심 구하기.

            float NewZ = cos(g_Radian) * RotatePos.z - sin(g_Radian) * RotatePos.y;
            vPosition.z = g_CenterPos.z + NewZ;

            float NewY = sin(g_Radian) * RotatePos.z + cos(g_Radian) * RotatePos.y;
            vPosition.y = g_CenterPos.y + NewY;

            vPosition.yz = lerp(vPosition.yz,g_TargetWorldPos.yz,(g_fTotalTimeDelta - 2) / 1.5);        
        }
    }

    vPosition = mul(vPosition, g_ViewMatrix);
    vPosition = mul(vPosition, g_ProjMatrix);
    
    Out.vPosition = vPosition;
    Out.vTexcoord = In.vTexcoord;
    
    return Out;
}

struct PS_IN
{
    float4 vPosition : POSITION;
    float2 vTexcoord : TEXCOORD0;
};

struct PS_OUT
{
    float4 vColor : COLOR0;
};


/* PS : PixelShader */ 
/* 픽셀의 색 결정 */
PS_OUT PS_MAIN(PS_IN In)
{
    PS_OUT Out;
    // 나타나는 정도 (0~1)
	float progressy = saturate(g_fTotalTimeDelta * 10);
	float progressx = saturate(g_fTotalTimeDelta * 12);

    // 현재 위치가 progress보다 아래면 그린다 / 위면 버린다
	clip(In.vTexcoord.y - (1.0 - progressy));
	//clip(In.vTexcoord.y - progressy);
	clip(progressx - In.vTexcoord.x);
    
    Out.vColor = tex2D(DiffuseSampler, In.vTexcoord);
    
    if(Out.vColor.a < 0.1)
        discard;

    if(g_fTotalTimeDelta > 2)
    {
        Out.vColor.a = lerp(Out.vColor.a, 0, (g_fTotalTimeDelta - 2)/1.3);
    }

    // 투명도 조절
        
    return Out;
}



technique DefaultTechnique
{
    pass DefaultPass
    {
        VertexShader = compile vs_3_0 VS_MAIN();
        PixelShader = compile ps_3_0 PS_MAIN();
    }

    //pass DefaultPass1
    //{
    //    VertexShader = compile vs_3_0 VS_MAIN();
    //    PixelShader = compile ps_3_0 PS_MAIN();
    //}

    //pass DefaultPass2
    //{
    //    VertexShader = compile vs_3_0 VS_MAIN();
    //    PixelShader = compile ps_3_0 PS_MAIN();
    //}
}