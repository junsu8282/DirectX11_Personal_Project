#include "MonsterHpBar.h"
#include "DamageFont.h"

CMonsterHpBar::CMonsterHpBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CMonsterHpBar::CMonsterHpBar(const CMonsterHpBar& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CMonsterHpBar::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CMonsterHpBar::Initialize(void* pArg)
{
	//GAMEOBJECT_DESC* pMonsterHpDesc = (GAMEOBJECT_DESC*)pArg;

	//pMonsterHpDesc->fSpeedPerSec = 10.f;
	//pMonsterHpDesc->fRotationPerSec = XMConvertToRadians(90.f);

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	// 체력바 배경
	m_fSizeX = 14.f * 6.f;
	m_fSizeY = 24.f * 0.5f;

	// 체력바
	m_fHpSizeX = 9.f * 8.6f;	// 체력
	m_fMaxHpX = m_fHpSizeX;		// 최대 체력
	m_fUpdateHpX = m_fHpSizeX;	// 감소할 체력
	m_fHpSizeY = 18.f * 0.5f;

	// 감소바
	m_fReduceSizeX = 9.f * 8.6f;			// 감소
	m_fMaxReduceX = m_fReduceSizeX;			// 최대 감소
	m_fUpdateReduceX = m_fReduceSizeX;		// 감소할 감소바
	m_fReduceSizeY = 18.f * 0.5f;

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	return S_OK;
}

_bool CMonsterHpBar::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	m_fTimeDelta = fTimeDelta;

	_float4x4 ViewMatrix, ProjectionMatrix;

	XMStoreFloat4x4(&ViewMatrix, m_pGameInstance->Get_Transform_Matrix(CPipeLine::D3DTS_VIEW));
	XMStoreFloat4x4(&ProjectionMatrix, m_pGameInstance->Get_Transform_Matrix(CPipeLine::D3DTS_PROJ));

	_vector ProjSpacePos = XMVector3TransformCoord(m_vMonsterPos, XMLoadFloat4x4(&ViewMatrix) * XMLoadFloat4x4(&ProjectionMatrix));

	// w 나누기
	_float3 ndcPos;
	ndcPos.x = ProjSpacePos.m128_f32[0] / ProjSpacePos.m128_f32[3];
	ndcPos.y = ProjSpacePos.m128_f32[1] / ProjSpacePos.m128_f32[3];

	m_vScreenPos.x = (ndcPos.x + 1.0f) * 0.5f * g_iWinSizeX;
	m_vScreenPos.y = (1.0f - ndcPos.y) * 0.5f * g_iWinSizeY;
	m_vScreenPos.z = 0.0f;

	m_fX = m_vScreenPos.x;
	m_fY = m_vScreenPos.y - 80.f;

	m_fHpX = m_vScreenPos.x;
	m_fHpY = m_vScreenPos.y - 80.f;

	m_fReduceX = m_vScreenPos.x;
	m_fReduceY = m_vScreenPos.y - 80.f;

	return OBJ_NOEVENT;
}

void CMonsterHpBar::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CMonsterHpBar::Render()
{
	// 배경 텍스처
	m_pTextureCom = m_pTextureBgCom;
	if (FAILED(Render_Again(m_fSizeX, m_fSizeY, m_fX, m_fY)))
		return E_FAIL;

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

	// 체력 바
	if (true == m_isHitHp)
	{
		m_isHitHp = false;
		m_iMonsterHp--;
		m_fUpdateHpX -= m_fMaxHpX * 0.1f;
		m_fUpdateReduceX -= m_fMaxReduceX * 0.1f;
		m_isDecrease = true;
		m_isReduceDecrease = true;

		if (m_fHpSizeX > 0.f)
		{
			CDamageFont::DAMAGEFONT_DESC DamageFontDesc = {};
			DamageFontDesc.vPos = &m_vMonsterPos;
			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_UI"), TEXT("Prototype_GameObject_DamageFont"), &DamageFontDesc)))
				return E_FAIL;
		}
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

	return S_OK;
}

HRESULT CMonsterHpBar::Render_Again(_float fSizeX, _float fSizeY, _float fPosX, _float fPosY)
{
	m_pTransformCom->Set_Scaled(fSizeX, fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		fPosX - g_iWinSizeX * 0.5f,
		-fPosY + g_iWinSizeY * 0.5f,
		0.f,
		1.f
	));

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(9)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CMonsterHpBar::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_MonsterHpBg"),
		TEXT("Com_Texture1"), (CComponent**)&m_pTextureBgCom)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_MonsterHp"),
		TEXT("Com_Texture2"), (CComponent**)&m_pTextureHpCom)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_MonsterReduce"),
		TEXT("Com_Texture3"), (CComponent**)&m_pTextureReduceCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CMonsterHpBar::Bind_ShaderResources()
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

CMonsterHpBar* CMonsterHpBar::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CMonsterHpBar* pInstance = new CMonsterHpBar(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CMonsterHpBar"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CMonsterHpBar::Clone(void* pArg)
{
	CMonsterHpBar* pInstance = new CMonsterHpBar(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CMonsterHpBar"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CMonsterHpBar::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);

	Safe_Release(m_pTextureBgCom);
	Safe_Release(m_pTextureHpCom);
	Safe_Release(m_pTextureReduceCom);

	Safe_Release(m_pVIBufferCom);
}
