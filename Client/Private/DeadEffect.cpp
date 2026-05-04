#include "DeadEffect.h"

CDeadEffect::CDeadEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CDeadEffect::CDeadEffect(const CDeadEffect& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CDeadEffect::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CDeadEffect::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		DEADEFFECT_DESC* pDeadEffect = (DEADEFFECT_DESC*)pArg;

		m_vPosition = pDeadEffect->vPosition;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	m_fSizeX = 128.f * 0.3f;
	m_fSizeY = 128.f * 0.3f;

	m_vColor = XMVectorSet(1.f, 1.f, 1.f, 1.f);
	m_fAlpha = 1.f;

	return S_OK;
}

_bool CDeadEffect::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	if (0.f > m_fAlpha)
		m_isDead = true;

	m_fAlpha -= fTimeDelta;

	// 월드 좌표 -> 뷰포트 좌표로
	_float4x4 ViewMatrix, ProjectionMatrix;

	XMStoreFloat4x4(&ViewMatrix, m_pGameInstance->Get_Transform_Matrix(CPipeLine::D3DTS_VIEW));
	XMStoreFloat4x4(&ProjectionMatrix, m_pGameInstance->Get_Transform_Matrix(CPipeLine::D3DTS_PROJ));

	_vector ProjSpacePos = XMVector3TransformCoord(m_vPosition, XMLoadFloat4x4(&ViewMatrix) * XMLoadFloat4x4(&ProjectionMatrix));

	// w 나누기
	_float3 ndcPos;
	ndcPos.x = ProjSpacePos.m128_f32[0] / ProjSpacePos.m128_f32[3];
	ndcPos.y = ProjSpacePos.m128_f32[1] / ProjSpacePos.m128_f32[3];

	m_vScreenPos.x = (ndcPos.x + 1.0f) * 0.5f * g_iWinSizeX;
	m_vScreenPos.y = (1.0f - ndcPos.y) * 0.5f * g_iWinSizeY;
	m_vScreenPos.z = 0.0f;

	m_fX = m_vScreenPos.x;
	m_fY = m_vScreenPos.y + m_fUpY;

	m_fUpY -= fTimeDelta * 100.f;

	m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
		m_fX - g_iWinSizeX * 0.5f,
		-m_fY + g_iWinSizeY * 0.5f,
		0.f,
		1.f
	));

	return OBJ_NOEVENT;
}

void CDeadEffect::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CDeadEffect::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(13)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CDeadEffect::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Effect_Dead"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CDeadEffect::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_ViewMatrix)))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_ProjMatrix)))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(_float))))
		return E_FAIL;


	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}


CDeadEffect* CDeadEffect::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CDeadEffect* pInstance = new CDeadEffect(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CDeadEffect"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CDeadEffect::Clone(void* pArg)
{
	CDeadEffect* pInstance = new CDeadEffect(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CDeadEffect"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CDeadEffect::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}
