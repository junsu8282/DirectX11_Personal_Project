#include "BlendObject.h"

#include "GameInstance.h"

CBlendObject::CBlendObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CBlendObject::CBlendObject(const CBlendObject& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CBlendObject::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBlendObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;


	return S_OK;
}

_bool CBlendObject::Tick(_float fTimeDelta)
{
	return 0;
}

void CBlendObject::Late_Tick(_float fTimeDelta)
{
}

HRESULT CBlendObject::Render()
{
	return S_OK;
}

HRESULT CBlendObject::Compute_ViewZ()
{
	_vector			vPosition = m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);

	_matrix			ViewMatrix = m_pGameInstance->Get_Transform_Matrix(CPipeLine::D3DTS_VIEW);

	vPosition = XMVector3TransformCoord(vPosition, ViewMatrix);

	m_fViewZ = vPosition.m128_f32[2];

	return S_OK;
}

void CBlendObject::Compute_CamDistance()
{
	_vector vDir = m_pGameInstance->Get_CamPosition_Vector() - m_pTransformCom->Get_State_Vector(CTransform::STATE_POSITION);

	m_fCamDistance = XMVectorGetX(XMVector3Length(vDir));
}

void CBlendObject::Free()
{
	__super::Free();
}
