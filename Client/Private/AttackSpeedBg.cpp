#include "AttackSpeedBg.h"

CAttackSpeedBg::CAttackSpeedBg(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CAttackSpeedBg::CAttackSpeedBg(const CAttackSpeedBg& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CAttackSpeedBg::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CAttackSpeedBg::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	XMStoreFloat4x4(&m_ViewMatrix, XMMatrixIdentity());

	XMStoreFloat4x4(&m_ProjMatrix, XMMatrixOrthographicLH(g_iWinSizeX, g_iWinSizeY, 0.f, 1.f));

	m_fSizeX = 128.f * 0.9f;
	m_fSizeY = 128.f * 0.9f;

	m_fRed = 1.f;
	m_fGreen = 0.f;
	m_fBlue = 0.f;

	m_vColor = XMVectorSet(m_fRed, m_fGreen, m_fBlue, 1.f);
	m_fAlpha = 1.f;

	return S_OK;
}

_bool CAttackSpeedBg::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	// 월드 좌표 -> 뷰포트 좌표로
	CTransform* pPlayerTransform = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Player"), g_strTransformTag));
	_vector pPlayerPos = pPlayerTransform->Get_State_Vector(CTransform::STATE_POSITION);

	_float4x4 ViewMatrix, ProjectionMatrix;

	XMStoreFloat4x4(&ViewMatrix, m_pGameInstance->Get_Transform_Matrix(CPipeLine::D3DTS_VIEW));
	XMStoreFloat4x4(&ProjectionMatrix, m_pGameInstance->Get_Transform_Matrix(CPipeLine::D3DTS_PROJ));

	_vector ProjSpacePos = XMVector3TransformCoord(pPlayerPos, XMLoadFloat4x4(&ViewMatrix) * XMLoadFloat4x4(&ProjectionMatrix));

	// w 나누기
	_float3 ndcPos;
	ndcPos.x = ProjSpacePos.m128_f32[0] / ProjSpacePos.m128_f32[3];
	ndcPos.y = ProjSpacePos.m128_f32[1] / ProjSpacePos.m128_f32[3];

	m_vScreenPos.x = (ndcPos.x + 1.0f) * 0.5f * g_iWinSizeX;
	m_vScreenPos.y = (1.0f - ndcPos.y) * 0.5f * g_iWinSizeY;
	m_vScreenPos.z = 0.0f;

	m_fX = m_vScreenPos.x;
	m_fY = m_vScreenPos.y;

	m_pTransformCom->Turn(XMVectorSet(0.f, 0.f, 1.f, 0.f), fTimeDelta * 2.f);

	if (128.f * 0.5f < m_fSizeX)
	{
		m_fSizeX -= fTimeDelta * 30.f;
		m_fSizeY -= fTimeDelta * 30.f;

		m_pTransformCom->Set_Scaled(m_fSizeX, m_fSizeY, 1.f);
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, XMVectorSet(
			m_fX - g_iWinSizeX * 0.5f,
			-m_fY + g_iWinSizeY * 0.5f,
			0.f,
			1.f
		));
	}

	m_fRed -= fTimeDelta * 0.5f;
	m_fGreen += fTimeDelta;
	m_fBlue += fTimeDelta;
	m_fAlpha -= fTimeDelta;
	m_vColor = XMVectorSet(m_fRed, m_fGreen, m_fBlue, m_fAlpha);

	if (0.f > m_fRed)
		m_isDead = true;

	return OBJ_NOEVENT;
}

void CAttackSpeedBg::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_UI, this);
}

HRESULT CAttackSpeedBg::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(12)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CAttackSpeedBg::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Effect_AttackSpeedBg"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CAttackSpeedBg::Bind_ShaderResources()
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
	if (FAILED(m_pShaderCom->Bind_RawValue("g_vColor", &m_vColor, sizeof(_vector))))
		return E_FAIL;


	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

CAttackSpeedBg* CAttackSpeedBg::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CAttackSpeedBg* pInstance = new CAttackSpeedBg(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CAttackSpeedBg"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CAttackSpeedBg::Clone(void* pArg)
{
	CAttackSpeedBg* pInstance = new CAttackSpeedBg(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CAttackSpeedBg"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CAttackSpeedBg::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}
