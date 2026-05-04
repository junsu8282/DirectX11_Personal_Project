#include "Body_Player.h"

#include "Player.h"

CBody_Player::CBody_Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject{ pDevice, pContext }
{
}

CBody_Player::CBody_Player(const CBody_Player& rhs)
	: CPartObject{ rhs }
{
}

HRESULT CBody_Player::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBody_Player::Initialize(void* pArg)
{
	BODY_DESC* pPartObjectDesc = (BODY_DESC*)pArg;

	pPartObjectDesc->fSpeedPerSec = 10.f;
	pPartObjectDesc->fRotationPerSec = XMConvertToRadians(90.f);

	m_pState = pPartObjectDesc->pState;
	m_pPass = pPartObjectDesc->pPass;

	if (FAILED(__super::Initialize(pPartObjectDesc)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_pModelCom->Set_Animation(0, true);
	m_pModelCom->Set_TickPerSecondWeight(3, 0.3f);
	m_pModelCom->Set_TickPerSecondWeight(4, 0.3f);
	return S_OK;
}

_bool CBody_Player::Tick(_float fTimeDelta)
{
	CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));
	if (nullptr == pPlayer)
	{
		MSG_BOX(TEXT("Failed to Get_Object : CPlayer to CBody_Player"));
		return OBJ_NOEVENT;
	}

	if (true == pPlayer->Get_IsDeath())
	{
		m_pModelCom->LinearSet_Animation(1, false);

		if (m_pModelCom->isFinished())
		{
			pPlayer->Set_NonKeyInput(true);

			if (0 == m_iDeath)
			{
				if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_ZBackGround"), TEXT("Prototype_GameObject_GameOverBg"))))
				{
					MSG_BOX(TEXT("Failed to Cloned : CGameOverBg to CBody_Player"));
					return OBJ_NOEVENT;
				}
			}

			m_iDeath++;

			return OBJ_NOEVENT;
		}
	}

	if (true == pPlayer->Get_IsSkillAct(SK_ASPD))
	{
		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_AttackSpeedBg"))))
		{
			MSG_BOX(TEXT("Failed to Cloned : CAttackSpeedBg to CBody_Player"));
			return OBJ_NOEVENT;
		}

		if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Effect"), TEXT("Prototype_GameObject_AttackSpeed"))))
		{
			MSG_BOX(TEXT("Failed to Cloned : CAttackSpeed to CBody_Player"));
			return OBJ_NOEVENT;
		}

		m_pModelCom->Set_TickPerSecondWeight(3, 1.f);
		m_pModelCom->Set_TickPerSecondWeight(4, 1.f);

		pPlayer->Set_IsSkillAct(SK_ASPD, false);
	}

	if (*m_pState & CPlayer::STATE_IDLE)
	{
		m_pModelCom->LinearSet_Animation(0, true);
	}

	else if (*m_pState & CPlayer::STATE_RUN)
	{
		m_pModelCom->LinearSet_Animation(9, true);
	}
	else if (*m_pState & CPlayer::STATE_PRE_ATT)
	{
		m_pModelCom->Set_Animation(3, false);
		m_pModelCom->isStarted();

		m_isAttack = true;
	}
	else if(true == m_isAttack)
	{
		if (true == m_pModelCom->isFinished())
		{
			// 멀티 샷
			if(pPlayer->Get_IsSkillAct(SK_MULTI))
				m_isMulti = true;

			if(*m_pState & CPlayer::STATE_END_ATT)
				m_isShoot = true;

			m_pModelCom->Set_Animation(4, false);
			m_pModelCom->isStarted();

			m_isAttack = false;
		}
	}
	else if (true == m_isMulti)
	{
		if (false == m_pModelCom->isSelectFinished(4))
		{
			if (m_pModelCom->Get_Duration() * 0.5f < m_pModelCom->Get_TrackPosition())
			{
				m_isMulti = false;
				m_isShoot = true;
			}
		}
	}
	else if (m_pModelCom->isSelectFinished(4))
	{
		if (false == pPlayer->Get_IsAttack())
			pPlayer->Set_IsAuto(true);
	}
	else
	{
		if (m_pModelCom->isFinished())
		{
			m_pModelCom->Set_Animation(0, true);
		}
	}

	XMStoreFloat4x4(&m_WorldMatrix, m_pTransformCom->Get_WorldMatrix() * XMLoadFloat4x4(m_pParentMatrix));
		
	return OBJ_NOEVENT;
}

void CBody_Player::Late_Tick(_float fTimeDelta)
{
	m_pModelCom->Linear_Animation(fTimeDelta);

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONBLEND, this);
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_SHADOW, this);
}

HRESULT CBody_Player::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	_uint iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", (_uint)i, aiTextureType_DIFFUSE)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_BoneMatrices(m_pShaderCom, "g_BoneMatrices", (_uint)i)))
			return E_FAIL;

		/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
		if (FAILED(m_pShaderCom->Begin(*m_pPass)))
			return E_FAIL;

		m_pModelCom->Render((_uint)i);
	}

	return S_OK;
}

HRESULT CBody_Player::Render_LightDepth()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_WorldMatrix", &m_WorldMatrix)))
		return E_FAIL;

	_float4x4		ViewMatrix, ProjMatrix;

	XMStoreFloat4x4(&ViewMatrix, XMMatrixLookAtLH(XMVectorSet(-1.f, 30.f, 10.f, 1.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), XMVectorSet(0.f, 1.f, 0.f, 0.f)));
	XMStoreFloat4x4(&ProjMatrix, XMMatrixPerspectiveFovLH(XMConvertToRadians(120.0f), (_float)g_iWinSizeX / g_iWinSizeY, 0.1f, 2000.f));

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &ViewMatrix)))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &ProjMatrix)))
		return E_FAIL;


	_uint iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", i, aiTextureType_DIFFUSE)))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_BoneMatrices(m_pShaderCom, "g_BoneMatrices", i)))
			return E_FAIL;

		/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
		if (FAILED(m_pShaderCom->Begin(4)))
			return E_FAIL;

		m_pModelCom->Render(i);
	}

	return S_OK;
}

HRESULT CBody_Player::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxAnimModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Model_Player"),
		TEXT("Com_Model"), (CComponent**)&m_pModelCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CBody_Player::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	/*if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;	*/

	if (FAILED(m_pShaderCom->Bind_Matrix("g_WorldMatrix", &m_WorldMatrix)))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	return S_OK;
}

CBody_Player* CBody_Player::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CBody_Player* pInstance = new CBody_Player(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CBody_Player"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CBody_Player::Clone(void* pArg)
{
	CBody_Player* pInstance = new CBody_Player(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CBody_Player"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CBody_Player::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pModelCom);
}
