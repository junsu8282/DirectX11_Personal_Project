#include "BossHpBar.h"

CBossHpBar::CBossHpBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CBossHpBar::CBossHpBar(const CBossHpBar& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CBossHpBar::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBossHpBar::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	// 체력바 배경
	m_fSizeX = 23.f;
	m_fSizeY = 42.f * 0.7f;
	m_fX = 0.f;
	m_fY = 67.f;

	// 체력바
	m_fHpSizeX = 13.f;	// 체력
	m_fMaxHpX = 13.f * 26.f;		// 최대 체력
	m_fUpdateHpX = 13.f * 26.f;	// 감소할 체력
	m_fHpSizeY = 33.f * 0.7f;
	m_fHpX = 0.f;
	m_fHpY = 67.f;

	// 감소바
	m_fReduceSizeX = 13.f;			// 감소
	m_fMaxReduceX = 13.f * 26.f;			// 최대 감소
	m_fUpdateReduceX = m_fReduceSizeX;		// 감소할 감소바
	m_fReduceSizeY = 33.f * 0.7f;
	m_fReduceX = 0.f;
	m_fReduceY = 67.f;

	// 아이콘
	m_fIconSizeX = 121.f * 0.4f;
	m_fIconSizeY = 86.f * 0.4f;
	m_fIconX = 0.f;
	m_fIconY = 50.f;

	m_fSpeed = 5.f;

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	return S_OK;
}

_bool CBossHpBar::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	m_fTimeDelta = fTimeDelta;

	//if (23 * 15.f > m_fSizeX)
	//{
	//	m_fSizeX += m_fSpeed;
	//	m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	//}

	//if (13.f * 26.f > m_fReduceSizeX)
	//{
	//	m_fReduceSizeX += m_fSpeed;
	//	m_pTransformCom->Set_Scaled(m_fReduceSizeX, m_fSizeY, 1.f);
	//}

	//if (13.f * 26.f > m_fHpSizeX)
	//{
	//	m_fHpSizeX += m_fSpeed;
	//	m_pTransformCom->Set_Scaled(m_fHpSizeX, m_fSizeY, 1.f);
	//}

	return OBJ_NOEVENT;
}

void CBossHpBar::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CBossHpBar::Render()
{
	if (23 * 15.f > m_fSizeX)
	{
		m_fSizeX += m_fSpeed;
		m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	}

	// 배경 텍스처
	m_pTextureCom = m_pTextureBgCom;
	if (FAILED(Render_Again(m_fSizeX, m_fSizeY, m_fX, m_fY)))
		return E_FAIL;

	if (23 * 15.f > m_fSizeX)
	{
		m_fSizeX += m_fSpeed;
		m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	}

	// 감소바 텍스처
	m_pTextureCom = m_pTextureReduceCom;
	if (true == m_isDecrease)
	{
		if (FAILED(Render_Again(m_fReduceSizeX, m_fReduceSizeY, m_fReduceX - m_fUpdateReducePosX, m_fReduceY)))
			return E_FAIL;
	}
	else
	{
		if (FAILED(Render_Again(m_fReduceSizeX, m_fReduceSizeY, m_fReduceX - m_fUpdateReducePosX, m_fReduceY)))
			return E_FAIL;
	}

	if (false == m_isReduceSize)
	{
		if (13.f * 26.f > m_fReduceSizeX)
		{
			m_fReduceSizeX += m_fSpeed;
			m_pTransformCom->Set_Scaled(m_fReduceSizeX, m_fSizeY, 1.f);
		}
		else
			m_isReduceSize = true;
	}

	// 체력 바
	if (true == m_isHitHp)
	{
		m_isHitHp = false;
		m_iMonsterHp--;
		m_fUpdateHpX -= m_fMaxHpX * 0.01f;
		m_fUpdateReduceX -= m_fMaxReduceX * 0.1f;
		m_isDecrease = true;
		m_isReduceDecrease = true;
	}

	if (0.f < m_fHpSizeX)
	{
		if (m_fUpdateHpX / m_fHpSizeX < m_fHpSizeX / m_fHpSizeX)
		{
			m_fHpSizeX -= m_fTimeDelta * 40.f;
			m_fUpdateHpPosX = (m_fMaxHpX - m_fHpSizeX) * 0.5f;
		}
		else
			m_isDecrease = false;
	}
	else
	{
		m_fHpSizeX = 0.f;
		m_fUpdateHpPosX = 0.f;
		m_fUpdateHpX = 0.f;
		m_isDecrease = false;
	}

	// 감소 바
	if (m_isReduceDecrease == true)
	{
		m_fDelayTime += m_fTimeDelta;
		if (1.f < m_fDelayTime)
		{
			if (m_fUpdateHpX / m_fReduceSizeX < m_fReduceSizeX / m_fReduceSizeX)
			{
				m_fReduceSizeX -= m_fTimeDelta * 50.f;
				m_fUpdateReducePosX = (m_fMaxReduceX - m_fReduceSizeX) * 0.5f;
			}
			else
			{
				m_isReduceDecrease = false;
				m_fDelayTime = 0.f;
			}
		}
	}

	// 체력바 텍스처
	m_pTextureCom = m_pTextureHpCom;
	if (true == m_isDecrease)
	{
		if (FAILED(Render_Again(m_fHpSizeX, m_fHpSizeY, m_fHpX - m_fUpdateHpPosX, m_fHpY)))
			return E_FAIL;
	}
	else
	{
		if (FAILED(Render_Again(m_fHpSizeX, m_fHpSizeY, m_fHpX - m_fUpdateHpPosX, m_fHpY)))
			return E_FAIL;
	}

	if(false == m_isHpSize)
	{
		if (13.f * 26.f > m_fHpSizeX)
		{
			m_fHpSizeX += m_fSpeed;
			m_pTransformCom->Set_Scaled(m_fHpSizeX, m_fSizeY, 1.f);
		}
		else
			m_isHpSize = true;
	}

	// 아이콘 텍스처
	m_pTextureCom = m_pTextureIconCom;
	if (FAILED(Render_Again(m_fIconSizeX, m_fIconSizeY, m_fIconX, m_fIconY, 0)))
		return E_FAIL;

	return S_OK;
}

HRESULT CBossHpBar::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_BossHpBg"),
		TEXT("Com_Texture1"), (CComponent**)&m_pTextureBgCom)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_BossHp"),
		TEXT("Com_Texture2"), (CComponent**)&m_pTextureHpCom)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_BossReduce"),
		TEXT("Com_Texture3"), (CComponent**)&m_pTextureReduceCom)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_BossIcon"),
		TEXT("Com_Texture4"), (CComponent**)&m_pTextureIconCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CBossHpBar::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_ViewMatrix)))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_ProjMatrix)))
		return E_FAIL;

	//if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(_float))))
	//	return E_FAIL;
	//if (FAILED(m_pShaderCom->Bind_RawValue("g_vColor", &m_vColor, sizeof(_vector))))
	//	return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

HRESULT CBossHpBar::Render_Again(_float fSizeX, _float fSizeY, _float fPosX, _float fPosY, _uint iPass)
{
	m_pTransformCom->Set_Scaled(fSizeX, fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		fPosX,
		-fPosY + g_iWinSizeY * 0.5f,
		0.f,
		1.f
	));

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(iPass)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

CBossHpBar* CBossHpBar::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CBossHpBar* pInstance = new CBossHpBar(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CBossHpBar"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CBossHpBar::Clone(void* pArg)
{
	CBossHpBar* pInstance = new CBossHpBar(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CBossHpBar"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CBossHpBar::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);

	Safe_Release(m_pTextureBgCom);
	Safe_Release(m_pTextureHpCom);
	Safe_Release(m_pTextureReduceCom);
	Safe_Release(m_pTextureIconCom);

	Safe_Release(m_pVIBufferCom);
}
