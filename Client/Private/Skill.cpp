
#include "Skill.h"
#include "Player.h"

CSkill::CSkill(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CSkill::CSkill(const CSkill& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CSkill::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CSkill::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		SKILL_DESC* pSkillDesc = (SKILL_DESC*)pArg;

		m_iTexIndex = pSkillDesc->iTexIndex;
		m_fSizeX = pSkillDesc->fSizeX * 0.5f;
		m_fSizeY = pSkillDesc->fSizeY * 0.5f;
		m_fX = pSkillDesc->fX;
		m_fY = pSkillDesc->fY;
		m_fRectX = pSkillDesc->fRectX;
		m_fRectY = pSkillDesc->fRectY;
		m_fFontX = pSkillDesc->fFontX;
		m_fDelayTime = pSkillDesc->fDelayTime;
		m_fRouletteCnt = pSkillDesc->fRouletteCnt;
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

	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<int> dis1(0, 9);

	m_fRand = (_float)dis1(gen) / TEXNUM;
	m_fTimeDelta += m_fRand;
	return S_OK;
}

_bool CSkill::Tick(_float fTimeDelta)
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

	m_fDelayTime += fTimeDelta;
	m_fSoundTime += fTimeDelta;
	if (0.1f < m_fSoundTime)
	{
		m_pGameInstance->StopSound(CSound::ROTATE_START);
		m_fSoundTime = 0.f;
	}
	if (UVMAX / TEXNUM * m_fRouletteCnt > m_fDelayTime)
	{
		//m_pGameInstance->StopSound(CSound::ROTATE);
		m_pGameInstance->PlaySoundW(TEXT("SkillRotating.wav"), CSound::ROTATE_START, 1.f);
		m_fTimeDelta += fTimeDelta;

		//if (1.f < m_fTimeDelta)
		//	m_fTimeDelta -= 1.f;
	}
	else if (true == PtInRect(&rcRect, ptMouse))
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

				if (UVMAX / TEXNUM * 1.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_ASPD);
				}
				else if (UVMAX / TEXNUM * 2.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_SIDEARROW);
				}
				else if (UVMAX / TEXNUM * 3.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_REFLECT);
				}
				else if (UVMAX / TEXNUM * 4.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_FORWARD);
				}
				else if (UVMAX / TEXNUM * 5.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_BACKWARD);
				}
				else if (UVMAX / TEXNUM * 6.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_MULTI);
				}
				else if (UVMAX / TEXNUM * 7.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_PENETRATE);
				}
				else if (UVMAX / TEXNUM * 8.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_DIGONAL);
				}
				else if (UVMAX / TEXNUM * 9.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_SHIELD);
				}
				else if (UVMAX / TEXNUM * 10.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_ORBIT);
				}
				else if (UVMAX / TEXNUM * 11.f > UVMAX - fTimeDelta)
				{
					pPlayer->Set_IsSkillAct(SK_RICOCHET);
				}

				CLayer* pLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Skill"));
				if (nullptr == pLayer)
					return OBJ_NOEVENT;

				size_t iNumSkill = pLayer->Get_ListSize();

				for (size_t i = 0; i < iNumSkill; i++)
				{
					CSkill* pSkill = dynamic_cast<CSkill*>(m_pGameInstance->Get_Object(g_eLevel, TEXT("Layer_Skill"), (_uint)i));
					if (nullptr == pSkill)
						return OBJ_NOEVENT;

					pSkill->Set_Dead();
				}
			}
		}
	}
	else
	{
		if (false == m_isSound)
		{
			m_pGameInstance->PlaySoundW(TEXT("SkillRotateEnd.wav"), CSound::ROTATE_END, 1.f);
			m_isSound = true;
		}
	}

	return OBJ_NOEVENT;
}

void CSkill::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CSkill::Render()
{
	_float fTimeDelta = m_fTimeDelta;
	fTimeDelta = fmod(m_fTimeDelta, UVMAX);

	if(UVMAX / TEXNUM * 1.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("공격 속도 부스트"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_7 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}
	else if (UVMAX / TEXNUM * 2.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("측면 화살 +1"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_41 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}
	else if (UVMAX / TEXNUM * 3.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("벽반사"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_3 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}
	else if (UVMAX / TEXNUM * 4.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("전방 화살 +1"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_41 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}
	else if (UVMAX / TEXNUM * 5.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("후방 화살 +1"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_41 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}
	else if (UVMAX / TEXNUM * 6.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("멀티샷"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_3 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}
	else if (UVMAX / TEXNUM * 7.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("관통샷"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_3 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}
	else if (UVMAX / TEXNUM * 8.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("사선 화살 +1"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_41 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}
	else if (UVMAX / TEXNUM * 9.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("쉴드 가드"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_4 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}
	else if (UVMAX / TEXNUM * 10.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("얼음의 원"));

		// 글씨
		m_pGameInstance->Render_Font(TEXT("Font_Size12"), m_szSkill, _float2(g_iWinSizeX * 0.5f - FONTX_4 + m_fFontX, g_iWinSizeY * 0.5f + FONTY), XMVectorSet(0.5822f, 0.7333f, 0.1608f, 1.f), 0.f);
	}
	else if (UVMAX / TEXNUM * 11.f > UVMAX - fTimeDelta)
	{
		wsprintf(m_szSkill, TEXT("반동"));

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

HRESULT CSkill::Add_Components()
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

HRESULT CSkill::Bind_ShaderResources()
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

	if (FAILED(m_pShaderCom->Bind_RawValue("g_fRand", &m_fRand, sizeof(_float))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_RawValue("g_TimeDelta", &m_fTimeDelta, sizeof(_float))))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

CSkill* CSkill::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CSkill* pInstance = new CSkill(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CSkill"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CSkill::Clone(void* pArg)
{
	CSkill* pInstance = new CSkill(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CSkill"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CSkill::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}
