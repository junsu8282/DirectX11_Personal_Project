#include "Water.h"
#include "Layer.h"
CWater::CWater(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CLandObject{ pDevice, pContext }
{
}

CWater::CWater(const CWater& rhs)
	: CLandObject{ rhs }
{
}

HRESULT CWater::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CWater::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (pArg != nullptr)
	{
		WATER_DESC* WaterDesc = (WATER_DESC*)pArg;

		_float4x4 WorldMatrix;
		XMStoreFloat4x4(&WorldMatrix, WaterDesc->WorldMatrix);
		m_pTransformCom->Set_WorldMatrix(WorldMatrix);
		m_iTextureIndex = WaterDesc->iTextureIndex;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	// load할때는 주석을 거시오
	//m_pTransformCom->Turn(XMVectorSet(1.f, 0.f, 0.f, 0.f), 1.f);

	return S_OK;
}

_bool CWater::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void CWater::Late_Tick(_float fTimeDelta)
{
	//AABB_Collision();

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONBLEND, this);
}

HRESULT CWater::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
	if (FAILED(m_pShaderCom->Begin(0)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CWater::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Obstacle_Water"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	/* 로컬상의 정보를 셋팅한다. */
	//m_pTransformCom->Get_Scaled();
	//if (!m_strComponentTag.compare(L"Prototype_Component_Model_Object_StripGrass"))
	//{
	//	/* Com_Collider */
	//	CBounding_AABB::BOUNDING_AABB_DESC		ColliderDesc{};

	//	if(1 == m_iGrassCnt || 2 == m_iGrassCnt)
	//		ColliderDesc.vSize = _float3(1.f, 1.f, 27.f);
	//	else if(3 == m_iGrassCnt || 4 == m_iGrassCnt)
	//		ColliderDesc.vSize = _float3(24.f, 1.f, 1.f);
	//	else if(5 == m_iGrassCnt)
	//		ColliderDesc.vSize = _float3(25.f, 1.f, 1.f);

	//	ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vSize.y * 0.5f, 0.f);

	//	if (FAILED(__super::Add_Component(LEVEL_GAMEPLAY, TEXT("Prototype_Component_Collider_AABB"),
	//		TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
	//		return E_FAIL;
	//}

	return S_OK;
}

HRESULT CWater::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", m_iTextureIndex);

	return S_OK;
}

CWater* CWater::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CWater* pInstance = new CWater(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CWater"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CWater::Clone(void* pArg)
{
	CWater* pInstance = new CWater(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CWater"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CWater::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}
