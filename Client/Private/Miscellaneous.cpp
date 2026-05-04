#include "Miscellaneous.h"
#include "Skill.h"
#include "AngelSkill.h"
#include "LevelUI.h"

CMiscellaneous::CMiscellaneous(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CMiscellaneous::CMiscellaneous(const CMiscellaneous& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CMiscellaneous::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CMiscellaneous::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_fFontY = 86.f;
	m_fSpeed = 190.f;

	m_fSizeX = 340.f;
	m_fSizeY = 77.f * 0.8f;
	m_fX = 0.f;
	m_fY = 80.f;

	m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		m_fX,
		m_fY,
		0.f,
		1.f
	));

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	return S_OK;
}

_bool CMiscellaneous::Tick(_float fTimeDelta)
{
	m_fTimeDelta = fTimeDelta;

	if (m_isDead)
		return OBJ_DEAD;

	if (150.f > m_fY)
	{
		m_fY += fTimeDelta * m_fSpeed;

		m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
			m_fX,
			m_fY,
			0.f,
			1.f
		));
	}

	if (LEVEL_STAGE5 == g_eLevel)
	{
		CAngelSkill* pAngelSkill = dynamic_cast<CAngelSkill*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Skill")));
		if (nullptr == pAngelSkill)
		{
			MSG_BOX(TEXT("Failed to Get_Object : CAngelSkill to CMiscellaneous"));
			return OBJ_NOEVENT;
		}

		if (true == pAngelSkill->Get_Dead())
			Set_Dead();
	}
	else
	{
		CSkill* pSkill = dynamic_cast<CSkill*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Skill")));
		if (nullptr == pSkill)
		{
			MSG_BOX(TEXT("Failed to Get_Object : CAngelSkill to CMiscellaneous"));
			return OBJ_NOEVENT;
		}

		if (true == pSkill->Get_Dead())
			Set_Dead();
	}

	return OBJ_NOEVENT;
}

void CMiscellaneous::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CMiscellaneous::Render()
{
	CLevelUI* pLevelUI = dynamic_cast<CLevelUI*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_LevelUI")));
	if (nullptr == pLevelUI)
		return E_FAIL;

	if(LEVEL_GAMEPLAY == g_eLevel)
		wsprintf(m_szFont, TEXT("시작 능력을 선택하세요!"));
	else
	{
		if (LEVEL_STAGE5 != g_eLevel)
			wsprintf(m_szFont, TEXT("%d레벨로 업그레이드!"), pLevelUI->Get_Level());
		else
			wsprintf(m_szFont, TEXT("천사를 발견했어요!"));
	}

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(0)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	if (LEVEL_GAMEPLAY == g_eLevel)
	{
		if (156.f > m_fFontY)
		{
			m_fFontY += m_fTimeDelta * m_fSpeed;
			// 그림자
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 114.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 115.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 116.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			//테두리
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 114.f, g_iWinSizeY * 0.5f - m_fFontY - 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 116.f, g_iWinSizeY * 0.5f - m_fFontY - 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 114.f, g_iWinSizeY * 0.5f - m_fFontY - 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 116.f, g_iWinSizeY * 0.5f - m_fFontY - 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			// 글씨
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 115.f, g_iWinSizeY * 0.5f - m_fFontY - 3.f), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
		}
		else
		{
			// 그림자
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 114.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 115.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 116.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			//테두리
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 114.f, g_iWinSizeY * 0.5f - m_fFontY - 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 116.f, g_iWinSizeY * 0.5f - m_fFontY - 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 114.f, g_iWinSizeY * 0.5f - m_fFontY - 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 116.f, g_iWinSizeY * 0.5f - m_fFontY - 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			// 글씨
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 115.f, g_iWinSizeY * 0.5f - m_fFontY - 3.f), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
		}
	}
	else
	{
		if (156.f > m_fFontY)
		{
			m_fFontY += m_fTimeDelta * m_fSpeed;
			// 그림자
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 99.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 100.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 101.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			//테두리
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 99.f, g_iWinSizeY * 0.5f - m_fFontY - 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 101.f, g_iWinSizeY * 0.5f - m_fFontY - 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 99.f, g_iWinSizeY * 0.5f - m_fFontY - 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 101.f, g_iWinSizeY * 0.5f - m_fFontY - 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			// 글씨
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 100.f, g_iWinSizeY * 0.5f - m_fFontY - 3.f), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
		}
		else
		{
			// 그림자
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 99.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 100.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 101.f, g_iWinSizeY * 0.5f - m_fFontY), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			//테두리
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 99.f, g_iWinSizeY * 0.5f - m_fFontY - 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 101.f, g_iWinSizeY * 0.5f - m_fFontY - 4.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 99.f, g_iWinSizeY * 0.5f - m_fFontY - 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 101.f, g_iWinSizeY * 0.5f - m_fFontY - 2.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), 0.f);
			// 글씨
			m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 100.f, g_iWinSizeY * 0.5f - m_fFontY - 3.f), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
		}
	}

	return S_OK;
}

HRESULT CMiscellaneous::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	if (LEVEL_STAGE5 == g_eLevel)
	{
		/* For.Com_Texture */
		if (FAILED(__super::Add_Component(LEVEL_STAGE5, TEXT("Prototype_Component_Texture_Banner"),
			TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
			return E_FAIL;
	}
	else
	{
		/* For.Com_Texture */
		if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Miscellaneous"),
			TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
			return E_FAIL;
	}

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CMiscellaneous::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	//if (FAILED(m_pShaderCom->Bind_Matrix("g_WorldMatrix", &m_WorldMatrix)))
	//	return E_FAIL;
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_ViewMatrix)))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_ProjMatrix)))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

CMiscellaneous* CMiscellaneous::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CMiscellaneous* pInstance = new CMiscellaneous(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CMiscellaneous"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CMiscellaneous::Clone(void* pArg)
{
	CMiscellaneous* pInstance = new CMiscellaneous(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CMiscellaneous"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CMiscellaneous::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}
