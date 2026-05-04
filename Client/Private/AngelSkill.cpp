#include "AngelSkill.h"
#include "Player.h"

CAngelSkill::CAngelSkill(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CAngelSkill::CAngelSkill(const CAngelSkill& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CAngelSkill::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CAngelSkill::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		ANGELSKILL_DESC* pAngelSkillDesc = (ANGELSKILL_DESC*)pArg;

		m_fTexIndex = pAngelSkillDesc->fTexIndex;
		m_fSizeX = pAngelSkillDesc->fSizeX * 0.5f;
		m_fSizeY = pAngelSkillDesc->fSizeY * 0.5f;
		m_fX = pAngelSkillDesc->fX;
		m_fY = pAngelSkillDesc->fY;
		m_fRectX = pAngelSkillDesc->fRectX;
		m_fRectY = pAngelSkillDesc->fRectY;
		m_fFontX = pAngelSkillDesc->fFontX;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_fSpeed = 200.f;

	m_fModifySizeX = 0.f;
	m_fModifySizeY = 0.f;

	//m_fX = m_fSizeX * 0.5f;
	//m_fY = m_fSizeY * 0.5f + 145.f;

	m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		m_fX - m_fSizeX * 0.5f,
		-m_fY + m_fSizeY * 0.5f,
		0.f,
		1.f
	));

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));


	//m_fRand = (_float)dis1(gen) / TEXNUM;
	m_fTimeDelta += m_fTexIndex / TEXNUM;

	return S_OK;
}

_bool CAngelSkill::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	POINT		ptMouse;
	GetCursorPos(&ptMouse);
	ScreenToClient(g_hWnd, &ptMouse);

	RECT		rcRect;
	SetRect(&rcRect, g_iWinSizeX * 0.5f - m_fSizeX * 0.5f + m_fRectX,	// Left
		g_iWinSizeY * 0.5f - m_fSizeY * 0.5f + m_fRectY,		// Top
		g_iWinSizeX * 0.5f + m_fSizeX * 0.5f + m_fRectX,				// Right
		g_iWinSizeY * 0.5f + m_fSizeY * 0.5f + m_fRectY);		// Bottom

	if (m_fModifySizeX < m_fSizeX)
		m_fModifySizeX += fTimeDelta * m_fSpeed;

	if (m_fModifySizeY < m_fSizeY)
	{
		m_fModifySizeY += fTimeDelta * m_fSpeed;
		m_pTransformCom->Set_Scaled(m_fModifySizeX, m_fModifySizeY, 1.f);
	}

	if (true == PtInRect(&rcRect, ptMouse))
	{
		if (m_pGameInstance->Get_DIMouseState(DIMKS_LBUTTON, CInput_Device::KEY_PRESSING))
			m_isButton = true;
		else
			m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);

		if (true == m_isButton)
		{
			_float3 vScaled = m_pTransformCom->Get_Scaled();
			_float fScaledRatio = m_fSizeX * 0.95f;

			if (vScaled.x > fScaledRatio)
			{
				vScaled.x *= 0.99f;
				vScaled.y *= 0.99f;
				m_pTransformCom->Set_Scaled(vScaled.x, vScaled.y, vScaled.z);

				m_isButton = false;
				m_pGameInstance->StopSound(CSound::UI);
			}
			else
			{
				_float fTimeDelta = m_fTimeDelta;
				fTimeDelta = fmod(m_fTimeDelta, UVMAX);

				CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_pGameInstance->Get_Object(LEVEL_STATIC, TEXT("Layer_Player")));

				if (UVMAX / TEXNUM * 1.f > fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_ASPD);
				}
				else if (UVMAX / TEXNUM * 1.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_RECOVERHP);
				}

				CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Skill"));
				if (nullptr == pLayer)
				{
					MSG_BOX(TEXT("Failed to Get_Layer : CLayer to CAngelSkill"));
					return OBJ_NOEVENT;
				}

				size_t iNumSkill = pLayer->Get_ListSize();

				for (size_t i = 0; i < iNumSkill; i++)
				{
					CAngelSkill* pAngelSkill = dynamic_cast<CAngelSkill*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Skill"), (_uint)i));
					if (nullptr == pAngelSkill)
					{
						MSG_BOX(TEXT("Failed to Get_Object : CAngelSkill to CAngelSkill"));
						return OBJ_NOEVENT;
					}

					pAngelSkill->Set_Dead();
				}
			}
		}
	}

	return OBJ_NOEVENT;
}

void CAngelSkill::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CAngelSkill::Render()
{
	_float fTimeDelta = m_fTimeDelta;
	fTimeDelta = fmod(m_fTimeDelta, UVMAX);

	if (UVMAX / TEXNUM * 1.f > fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("공격 속도 부스트"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_7 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}
	else if (UVMAX / TEXNUM * 1.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("회복"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_2 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(1)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CAngelSkill::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Skill"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CAngelSkill::Bind_ShaderResources()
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

	if (FAILED(m_pShaderCom->Bind_RawValue("g_TimeDelta", &m_fTimeDelta, sizeof(_float))))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 1);

	return S_OK;
}

CAngelSkill* CAngelSkill::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CAngelSkill* pInstance = new CAngelSkill(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CAngelSkill"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CAngelSkill::Clone(void* pArg)
{
	CAngelSkill* pInstance = new CAngelSkill(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CAngelSkill"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CAngelSkill::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}
