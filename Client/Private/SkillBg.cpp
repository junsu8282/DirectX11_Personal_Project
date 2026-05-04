#include "SkillBg.h"
#include "Skill.h"
#include "AngelSkill.h"
#include "SkillButton.h"
#include "AngelButton.h"
#include "Player.h"

CSkillBg::CSkillBg(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CSkillBg::CSkillBg(const CSkillBg& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CSkillBg::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CSkillBg::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(&pArg)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_fSizeX = 360;
	m_fSizeY = 852;
	m_fX = 360 * 0.5f;
	m_fY = 852 * 0.5f;

	m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		m_fX - 360 * 0.5f,
		-m_fY + 852 * 0.5f,
		0.f,
		1.f
	));

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));


	if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_UI"), TEXT("Prototype_GameObject_Miscellaneous"))))
		return E_FAIL;
	
	if (LEVEL_STAGE5 == g_eLevel)
	{
		// 사운드
		m_pGameInstance->PlaySoundW(TEXT("EventUI_Show.wav"), CSound::UI, 1.f);

		CAngelButton::ANGELBUTTON_DESC AngelButtonDesc = {};
		AngelButtonDesc.fTexIndex = 11.f;
		AngelButtonDesc.fX = -30.f;
		AngelButtonDesc.fY = 190.f;
		AngelButtonDesc.fRectX = -71.f;
		AngelButtonDesc.fRectY = 145.f;
		AngelButtonDesc.fFontX = -71.f;
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Button"), TEXT("Prototype_GameObject_AngelButton"), &AngelButtonDesc)))
			return E_FAIL;

		AngelButtonDesc.fTexIndex = 10.f;
		AngelButtonDesc.fX = 121.f;
		AngelButtonDesc.fRectX = 80.f;
		AngelButtonDesc.fFontX = 80.f;
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Button"), TEXT("Prototype_GameObject_AngelButton"), &AngelButtonDesc)))
			return E_FAIL;
	}
	else
	{
		CSkillButton::SKILLBUTTON_DESC SkillButtonDesc = {};
		SkillButtonDesc.fX = -60.f;
		SkillButtonDesc.fY = 190.f;
		SkillButtonDesc.fRectX = -101.f;
		SkillButtonDesc.fRectY = 145.f;
		SkillButtonDesc.fFontX = -101.f;
		SkillButtonDesc.fRouletteCnt = 20.f;
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Button"), TEXT("Prototype_GameObject_SkillButton"), &SkillButtonDesc)))
			return E_FAIL;

		SkillButtonDesc.fX = 41.f;
		SkillButtonDesc.fRectX = 0.f;
		SkillButtonDesc.fFontX = 0.f;
		SkillButtonDesc.fRouletteCnt = 25.f;
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Button"), TEXT("Prototype_GameObject_SkillButton"), &SkillButtonDesc)))
			return E_FAIL;

		SkillButtonDesc.fX = 141.f;
		SkillButtonDesc.fRectX = 101.f;
		SkillButtonDesc.fFontX = 101.f;
		SkillButtonDesc.fRouletteCnt = 30.f;
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Button"), TEXT("Prototype_GameObject_SkillButton"), &SkillButtonDesc)))
			return E_FAIL;
	}

	return S_OK;
}

_bool CSkillBg::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	if (LEVEL_STAGE5 == g_eLevel)
	{
		CAngelSkill* pAngelSkill = dynamic_cast<CAngelSkill*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Skill")));
		if (nullptr == pAngelSkill)
		{
			MSG_BOX(TEXT("Failed to Get_Object : CAngelSkill to CSkillBg"));
			return OBJ_NOEVENT;
		}

		if (true == pAngelSkill->Get_Dead())
		{
			Set_Dead();

			CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
			if (nullptr == pPlayer)
			{
				MSG_BOX(TEXT("Failed to Get_Object : CPlayer to CSkillBg"));
				return OBJ_NOEVENT;
			}

			pPlayer->Set_NonKeyInput(false);
		}
	}
	else
	{
		CSkill* pSkill = dynamic_cast<CSkill*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Skill")));
		if (nullptr == pSkill)
		{
			MSG_BOX(TEXT("Failed to Get_Object : CSkill to CSkillBg"));
			return OBJ_NOEVENT;
		}

		if (true == pSkill->Get_Dead())
		{
			Set_Dead();

			CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
			if (nullptr == pPlayer)
			{
				MSG_BOX(TEXT("Failed to Get_Object : CPlayer to CSkillBg"));
				return OBJ_NOEVENT;
			}

			pPlayer->Set_NonKeyInput(false);
		}
	}

	return OBJ_NOEVENT;
}

void CSkillBg::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CSkillBg::Render()
{
	if(LEVEL_GAMEPLAY != g_eLevel)
	{
		if (LEVEL_STAGE5 == g_eLevel)
			wsprintf(m_szFont, TEXT("축복을 선택하세요!"));
		else
			wsprintf(m_szFont, TEXT("새로운 능력을 선택하세요!"));
	}

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(10)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	if (LEVEL_STAGE5 == g_eLevel)
		m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 100.f, g_iWinSizeY * 0.5f), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);
	else
		m_pGameInstance->Render_Font(TEXT("Font_Size18"), m_szFont, _float2(g_iWinSizeX * 0.5f - 130.f, g_iWinSizeY * 0.5f), XMVectorSet(1.f, 1.f, 1.f, 1.f), 0.f);

	return S_OK;
}

HRESULT CSkillBg::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_SkillBg"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CSkillBg::Bind_ShaderResources()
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

CSkillBg* CSkillBg::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CSkillBg* pInstance = new CSkillBg(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CSkillBg"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CSkillBg::Clone(void* pArg)
{
	CSkillBg* pInstance = new CSkillBg(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CSkillBg"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CSkillBg::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}
