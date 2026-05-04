#include "LandingEffect.h"

CLandingEffect::CLandingEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CBlendObject{ pDevice, pContext }
{
}

CLandingEffect::CLandingEffect(const CLandingEffect& rhs)
	: CBlendObject{ rhs }
{
}

HRESULT CLandingEffect::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CLandingEffect::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		LANDINGEFFECT_DESC* pLandingEffect_Desc = (LANDINGEFFECT_DESC*)pArg;

		m_vPosition = pLandingEffect_Desc->vPosition;
		m_fDistance = pLandingEffect_Desc->fDistance;
		m_fAngle = pLandingEffect_Desc->fAngle;
		m_vColor = pLandingEffect_Desc->vColor;
		m_strComponentTag = pLandingEffect_Desc->strComponentTag;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_RandomNumber = mt19937_64(m_RandomDevice());
	uniform_real_distribution<_float>	RangeScale(0.7f, 1.5f);

	if (m_strComponentTag.compare(L"Prototype_Component_Texture_Dust"))
		m_fScale = RangeScale(m_RandomNumber);
	else
		m_fScale = 3.f;
	m_fSpeed = 1.f;

	//m_vColor = XMVectorSet(1.f, 0.9608f, 0.8078f, 1.f);
	m_pTransformCom->Turn(XMVectorSet(1.f, 0.f, 0.f, 0.f), 1.f);

	m_vPosition.m128_f32[0] = m_vPosition.m128_f32[0] + (m_fDistance * sin(XMConvertToRadians(m_fAngle)));
	m_vPosition.m128_f32[2] = m_vPosition.m128_f32[2] - (m_fDistance * cos(XMConvertToRadians(m_fAngle)));
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vPosition);

	m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), RangeScale(m_RandomNumber));

	return S_OK;
}

_bool CLandingEffect::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	m_fTimeDelta += fTimeDelta * m_fSpeed;

	if (0.5f > m_fTimeDelta)
		m_fDistance *= 0.9f;
	else
		m_fDistance = 0.f;

	if (0.f < m_fScale)
	{
		m_fScale -= fTimeDelta * m_fSpeed;

		m_vPosition.m128_f32[0] = m_vPosition.m128_f32[0] + (m_fDistance * sin(XMConvertToRadians(m_fAngle)));
		m_vPosition.m128_f32[2] = m_vPosition.m128_f32[2] - (m_fDistance * cos(XMConvertToRadians(m_fAngle)));

		m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vPosition);

		m_pTransformCom->Set_Scaled(m_fScale, m_fScale, m_fScale);
	}
	else
		m_isDead = true;

	Compute_ViewZ();

	return OBJ_NOEVENT;
}

void CLandingEffect::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONLIGHT, this);
}

HRESULT CLandingEffect::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(6)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CLandingEffect::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, m_strComponentTag,
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLandingEffect::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_TimeDelta", &m_fTimeDelta, sizeof(_float))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_RawValue("g_vColor", &m_vColor, sizeof(_vector))))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

CLandingEffect* CLandingEffect::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CLandingEffect* pInstance = new CLandingEffect(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CLandingEffect"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CLandingEffect::Clone(void* pArg)
{
	CLandingEffect* pInstance = new CLandingEffect(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CLandingEffect"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CLandingEffect::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}
