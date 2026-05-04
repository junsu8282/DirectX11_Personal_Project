#include "TrailRenderer.h"
#include "Arrow.h"

CTrailRenderer::CTrailRenderer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CBlendObject{ pDevice, pContext }
{
}

CTrailRenderer::CTrailRenderer(const CTrailRenderer& rhs)
	: CBlendObject{ rhs }
{
}

void CTrailRenderer::Set_Trail(_fvector vPos, _fvector vLook, _float3 fColorRGB, _float fAlpha)
{
	m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	_vector vvLook = XMVectorSet(0.f, -1.f, 0.f, 0.f);
	_vector vRight = vLook;
	_vector vUp = XMVector3Cross(vvLook, vRight);

	_float3		vScaled = m_pTransformCom->Get_Scaled();

	m_pTransformCom->Set_State(CTransform::STATE_RIGHT, XMVector3Normalize(vRight) * vScaled.x);
	m_pTransformCom->Set_State(CTransform::STATE_UP, XMVector3Normalize(vUp) * vScaled.y);
	m_pTransformCom->Set_State(CTransform::STATE_LOOK, XMVector3Normalize(vvLook) * vScaled.z);

	m_isDead = false;
	m_fLifeTime = 0.f;
	m_fAlpha = fAlpha;
	m_vColor = XMVectorSet(fColorRGB.x, fColorRGB.y, fColorRGB.z, 1.f);
}

HRESULT CTrailRenderer::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CTrailRenderer::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		TRAIL_DESC* pTrail_Desc = (TRAIL_DESC*)(pArg);

		m_fMaxLifeTime = pTrail_Desc->fMaxLifeTime;
		m_pTransformCom->Set_Scaled(pTrail_Desc->vScale.x, pTrail_Desc->vScale.y, pTrail_Desc->vScale.z);
		m_strComponentTag = pTrail_Desc->strComponentTag;
	}
	else
	{
		m_fMaxLifeTime = 0.1f;
		m_pTransformCom->Set_Scaled(3.f, 0.25f, 1.f);
		m_strComponentTag = TEXT("Prototype_Component_Texture_Arrow_Trail");
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_vColor = XMVectorSet(1.f, 1.f, 1.f, 1.f);

	m_isDead = true;

	return S_OK;
}

_bool CTrailRenderer::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_NOEVENT;

	//CTransform* pArrow = dynamic_cast<CTransform*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Arrow"), g_strTransformTag));
	//if (nullptr == pArrow)
	//	return OBJ_NOEVENT;

	//m_pTransformCom->Set_State(CTransform::STATE_POSITION, pArrow->Get_State_Vector(CTransform::STATE_POSITION));
	//m_pTransformCom->Look_At_Axis(pArrow->Get_State_Vector(CTransform::STATE_LOOK));

	if (m_fMaxLifeTime > m_fLifeTime)
		m_fLifeTime += fTimeDelta;
	else
		m_isDead = true;

	//Compute_ViewZ();

	return OBJ_NOEVENT;
}

void CTrailRenderer::Late_Tick(_float fTimeDelta)
{
	if (m_isDead)
		return;

	//SetUp_BillBoard();

	if(!m_strComponentTag.compare(L"Prototype_Component_Texture_Arrow_Trail") || !m_strComponentTag.compare(L"Prototype_Component_Texture_Orbit_Trail"))
		m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_BLEND, this);
	else
		m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_GLOW, this);
}

HRESULT CTrailRenderer::Render()
{
	if (m_isDead)
		return S_OK;

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(4)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CTrailRenderer::Add_Components()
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

HRESULT CTrailRenderer::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vColor", &m_vColor, sizeof(_vector))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(_float))))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0);

	return S_OK;
}

void CTrailRenderer::SetUp_BillBoard()
{
	_matrix		ViewMatrix;

	m_pCameraTransformCom = dynamic_cast<const CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Camera"), g_strTransformTag));

	ViewMatrix = m_pCameraTransformCom->Get_WorldMatrix();


	//m_pTransformCom->Set_State(CTransform::STATE_RIGHT, ViewMatrix.r[CTransform::STATE_RIGHT]);
	m_pTransformCom->Set_State(CTransform::STATE_UP, ViewMatrix.r[CTransform::STATE_UP]);
	//m_pTransformCom->Set_State(CTransform::STATE_LOOK, ViewMatrix.r[CTransform::STATE_LOOK]);
}

CTrailRenderer* CTrailRenderer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CTrailRenderer* pInstance = new CTrailRenderer(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CTrailRenderer"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CTrailRenderer::Clone(void* pArg)
{
	CTrailRenderer* pInstance = new CTrailRenderer(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CTrailRenderer"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CTrailRenderer::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}
