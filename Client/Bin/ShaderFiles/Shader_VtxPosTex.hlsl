#include "Engine_Shader_Defines.hlsli"

/* 전역변수 : 쉐이더 외부에 있는 데이터를 쉐이더 안으로 받아온다. */
matrix g_WorldMatrix, g_ViewMatrix, g_ProjMatrix;

texture2D	g_Texture;
texture2D	g_DiffuseTexture;
texture2D	g_DepthTexture;
texture2D	g_MaskTexture;
float		g_TimeDelta;
float		g_fRand;
vector		g_vColor;
float		g_fAlpha;

struct VS_IN
{
	float3		vPosition : POSITION;
	float2		vTexcoord : TEXCOORD0;
};

struct VS_OUT
{
	float4		vPosition : SV_POSITION;
	float2		vTexcoord : TEXCOORD0;
};

/* 정점 쉐이더 */
VS_OUT VS_MAIN(VS_IN In)
{
	VS_OUT		Out = (VS_OUT)0;

	matrix		matWV, matWVP;

	matWV = mul(g_WorldMatrix, g_ViewMatrix);
	matWVP = mul(matWV, g_ProjMatrix);

	Out.vPosition = mul(vector(In.vPosition, 1.f), matWVP);
	Out.vTexcoord = In.vTexcoord;

	return Out;
}

struct VS_OUT_ALPHABLEND
{
	float4		vPosition : SV_POSITION;
	float2		vTexcoord : TEXCOORD0;
	float4		vProjPos : TEXCOORD1;
};


VS_OUT_ALPHABLEND VS_MAIN_ALPHABLEND(VS_IN In)
{
	VS_OUT_ALPHABLEND		Out = (VS_OUT_ALPHABLEND)0;

	matrix		matWV, matWVP;

	matWV = mul(g_WorldMatrix, g_ViewMatrix);
	matWVP = mul(matWV, g_ProjMatrix);

	Out.vPosition = mul(vector(In.vPosition, 1.f), matWVP);
	Out.vTexcoord = In.vTexcoord;
	Out.vProjPos = Out.vPosition;

	return Out;
}

struct PS_IN
{
	float4		vPosition : SV_POSITION;
	float2		vTexcoord : TEXCOORD0;
};

struct PS_OUT
{
	float4		vColor : SV_TARGET0;
};

PS_OUT PS_MAIN(PS_IN In)
{
	PS_OUT			Out = (PS_OUT)0;

	Out.vColor = g_Texture.Sample(LinearSampler, In.vTexcoord);

    if (0.5f >= Out.vColor.a)
        discard;
	
	return Out;
}

struct PS_IN_ALPHABLEND
{
	float4		vPosition : SV_POSITION;
	float2		vTexcoord : TEXCOORD0;
	float4		vProjPos : TEXCOORD1;
};

PS_OUT PS_MAIN_ALPHABLEND(PS_IN_ALPHABLEND In)
{
	PS_OUT			Out = (PS_OUT)0;

	Out.vColor = g_Texture.Sample(LinearSampler, In.vTexcoord);

	float2		vTexcoord = (float2)0.f;

	vTexcoord.x = (In.vProjPos.x / In.vProjPos.w) * 0.5f + 0.5f;
	vTexcoord.y = (In.vProjPos.y / In.vProjPos.w) * -0.5f + 0.5f;

	float4		vDepthDesc = g_DepthTexture.Sample(PointSampler, vTexcoord);
	float		fOldViewZ = vDepthDesc.y * 1000.f;

	Out.vColor.a = Out.vColor.a * saturate(fOldViewZ - In.vProjPos.w);

	return Out;
}

PS_OUT PS_UV(PS_IN In)
{
	PS_OUT			Out = (PS_OUT)0;

    float2 modifiedTexcoord = float2(In.vTexcoord.x, In.vTexcoord.y * float(1.f / 10.f));
    //modifiedTexcoord.y += g_fRand;
	modifiedTexcoord.y -= g_TimeDelta;

	Out.vColor = g_Texture.Sample(LinearSampler, modifiedTexcoord);

	if (0.5f >= Out.vColor.a)
		discard;

	return Out;
}

PS_OUT PS_LEVELUI(PS_IN In)
{
    PS_OUT Out = (PS_OUT) 0;

    float2 modifiedTexcoord = float2(In.vTexcoord.x, In.vTexcoord.y);
	
    if (modifiedTexcoord.x < 0.03f)
	 modifiedTexcoord.x *= 15.f;
    else if (modifiedTexcoord.x >= 0.03f && modifiedTexcoord.x < 0.97f)
        modifiedTexcoord.x = (modifiedTexcoord.x / 9.4f + 0.03f * 15.f);
    else if (modifiedTexcoord.x >= 0.97f)
        modifiedTexcoord.x *= 15.f;
	
    Out.vColor = g_Texture.Sample(LinearSampler, modifiedTexcoord);

    if (0.1f >= Out.vColor.a)
        discard;

    return Out;
}

PS_OUT PS_AREA(PS_IN In)
{
	PS_OUT			Out = (PS_OUT)0;

    Out.vColor = g_Texture.Sample(LinearSampler, In.vTexcoord) * g_vColor;

    if (g_fAlpha >= Out.vColor.a)
		discard;

	return Out;
}

PS_OUT PS_TRAIL(PS_IN In)
{
    PS_OUT Out = (PS_OUT) 0;

    Out.vColor = g_Texture.Sample(LinearSampler, In.vTexcoord) * g_vColor;

    Out.vColor.a *= g_fAlpha;
	
    return Out;
}

PS_OUT PS_FOOTSTEP(PS_IN In)
{
	PS_OUT Out = (PS_OUT)0;

    Out.vColor = g_Texture.Sample(LinearSampler, In.vTexcoord) * g_vColor;

    if (0.3f >= Out.vColor.a)
        discard;
	
	Out.vColor.a -= g_TimeDelta;


	return Out;
}

PS_OUT PS_LEVELUP(PS_IN In)
{
	PS_OUT Out = (PS_OUT)0;

	Out.vColor = g_Texture.Sample(LinearSampler, In.vTexcoord) * g_vColor;

	if (0.6f >= Out.vColor.a)
		discard;

	Out.vColor.a = -4.f * pow(g_fAlpha - 0.5f, 2.f) + 1.f;

	return Out;
}

PS_OUT PS_PLAYERHPUI(PS_IN In)
{
    PS_OUT Out = (PS_OUT) 0;

    float2 modifiedTexcoord = float2(In.vTexcoord.x, In.vTexcoord.y);
	
    if (modifiedTexcoord.x < 0.09f)
        modifiedTexcoord.x *= 5.f;
    else if (modifiedTexcoord.x >= 0.09f && modifiedTexcoord.x < 0.91f)
        modifiedTexcoord.x = (modifiedTexcoord.x / 8.2f + 0.09f * 5.f);
    else if (modifiedTexcoord.x >= 0.91f)
        modifiedTexcoord.x *= 5.f;
	
    Out.vColor = g_Texture.Sample(LinearSampler, modifiedTexcoord);

    //if (0.5f >= Out.vColor.a)
    //    discard;

    return Out;
}

PS_OUT PS_MONSTERHPUI(PS_IN In)
{
    PS_OUT Out = (PS_OUT) 0;

    float2 modifiedTexcoord = float2(In.vTexcoord.x, In.vTexcoord.y);
	
    if (modifiedTexcoord.x < 0.09f)
        modifiedTexcoord.x *= 6.f;
    else if (modifiedTexcoord.x >= 0.09f && modifiedTexcoord.x < 0.91f)
        modifiedTexcoord.x = (modifiedTexcoord.x / 8.2f + 0.09f * 6.f);
    else if (modifiedTexcoord.x >= 0.91f)
        modifiedTexcoord.x *= 6.f;
	
    Out.vColor = g_Texture.Sample(LinearSampler, modifiedTexcoord);

    //if (0.5f >= Out.vColor.a)
    //    discard;

    return Out;
}

PS_OUT PS_DEFAULT_ALPHA(PS_IN In)
{
	PS_OUT			Out = (PS_OUT)0;

	Out.vColor = g_Texture.Sample(LinearSampler, In.vTexcoord);

	if (0.5f >= Out.vColor.a)
		discard;

	return Out;
}

PS_OUT PS_MASK(PS_IN In)
{
	PS_OUT			Out = (PS_OUT)0;

	vector vSourDiffuse = g_DiffuseTexture.Sample(LinearSampler, In.vTexcoord);

	float2 modifiedTexcoord = float2(In.vTexcoord.x * 3.f, In.vTexcoord.y);

    modifiedTexcoord.y += sin(modifiedTexcoord.x * 30.f + g_TimeDelta * 5.f) * 0.05f;

	vector vMask = g_MaskTexture.Sample(LinearSampler, modifiedTexcoord) * vector(1.f, 0.8627f, 0.451f, 0.7f);

	vector vDiffuse = vSourDiffuse * vMask;

	Out.vColor = vDiffuse;

    if (0.1f >= Out.vColor.a)
        discard;
	
	return Out;
}

PS_OUT PS_ATTACKSPEED(PS_IN In)
{
    PS_OUT Out = (PS_OUT) 0;

    Out.vColor = g_Texture.Sample(LinearSampler, In.vTexcoord) * g_vColor;

    if (0.1f >= Out.vColor.a)
        discard;

    return Out;
}

PS_OUT PS_DEAD(PS_IN In)
{
	PS_OUT Out = (PS_OUT)0;

	Out.vColor = g_Texture.Sample(LinearSampler, In.vTexcoord);

	if (0.1f >= Out.vColor.a)
		discard;

	Out.vColor.a *= g_fAlpha;

	return Out;
}

technique11 DefaultTechnique
{
	pass Default
	{
		SetRasterizerState(RS_Default);
		SetDepthStencilState(DSS_Default, 0);
		SetBlendState(BS_Default, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

		VertexShader = compile vs_5_0 VS_MAIN();
		GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
		HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
		DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
		PixelShader = compile ps_5_0 PS_MAIN();
	}

	pass UV
	{
		SetRasterizerState(RS_Default);
		SetDepthStencilState(DSS_Default, 0);
		SetBlendState(BS_Default, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

		VertexShader = compile vs_5_0 VS_MAIN();
		GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
		HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
		DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
		PixelShader = compile ps_5_0 PS_UV();
	}

    pass LevelUI
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
        HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
        DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
        PixelShader = compile ps_5_0 PS_LEVELUI();
    }

	pass Area
	{
		SetRasterizerState(RS_Default);
		SetDepthStencilState(DSS_Default, 0);
		SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

		VertexShader = compile vs_5_0 VS_MAIN();
		GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
		HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
		DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
		PixelShader = compile ps_5_0 PS_AREA();
	}

    pass Trail
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
        HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
        DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
        PixelShader = compile ps_5_0 PS_TRAIL();
    }

	pass Blend
	{
		SetRasterizerState(RS_Default);
		SetDepthStencilState(DSS_Default, 0);
		SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

		VertexShader = compile vs_5_0 VS_MAIN_ALPHABLEND();
		GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
		HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
		DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
		PixelShader = compile ps_5_0 PS_MAIN_ALPHABLEND();
	}

	pass FootStep
	{
		SetRasterizerState(RS_Default);
		SetDepthStencilState(DSS_Default, 0);
		SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

		VertexShader = compile vs_5_0 VS_MAIN();
		GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
		HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
		DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
		PixelShader = compile ps_5_0 PS_FOOTSTEP();
	}

	pass LevelUp
	{
		SetRasterizerState(RS_Default);
		SetDepthStencilState(DSS_Default, 0);
		SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

		VertexShader = compile vs_5_0 VS_MAIN();
		GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
		HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
		DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
		PixelShader = compile ps_5_0 PS_LEVELUP();
	}

    pass PlayerHpUI
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
        HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
        DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
        PixelShader = compile ps_5_0 PS_MONSTERHPUI();
    }

    pass MonsterHpUI
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
        HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
        DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
        PixelShader = compile ps_5_0 PS_MONSTERHPUI();
    }

	pass Default_Alpha
	{
		SetRasterizerState(RS_Default);
		SetDepthStencilState(DSS_Default, 0);
		SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

		VertexShader = compile vs_5_0 VS_MAIN();
		GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
		HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
		DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
		PixelShader = compile ps_5_0 PS_DEFAULT_ALPHA();
	}

	pass Mask
	{
		SetRasterizerState(RS_Default);
		SetDepthStencilState(DSS_Default, 0);
		SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

		VertexShader = compile vs_5_0 VS_MAIN();
		GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
		HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
		DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
		PixelShader = compile ps_5_0 PS_MASK();
	}

    pass AttackSpeed
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
        HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
        DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
        PixelShader = compile ps_5_0 PS_ATTACKSPEED();
    }

	pass Dead
	{
		SetRasterizerState(RS_Default);
		SetDepthStencilState(DSS_Default, 0);
		SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

		VertexShader = compile vs_5_0 VS_MAIN();
		GeometryShader = /*compile gs_5_0 GS_MAIN()*/NULL;
		HullShader = /*compile hs_5_0 HS_MAIN()*/NULL;
		DomainShader = /*compile ds_5_0 DS_MAIN()*/NULL;
		PixelShader = compile ps_5_0 PS_DEAD();
	}
}