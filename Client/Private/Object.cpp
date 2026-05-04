#include "Object.h"

CObject::CObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CLandObject{ pDevice, pContext }
{
}

CObject::CObject(const CObject& rhs)
	: CLandObject{ rhs }
{
}

HRESULT CObject::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(&pArg)))
		return E_FAIL;

	if (pArg != nullptr)
	{
		OBJECT_DESC* ObjectDesc = (OBJECT_DESC*)pArg;

		ObjectDesc->fSpeedPerSec = 10.f;
		ObjectDesc->fRotationPerSec = XMConvertToRadians(90.0f);

		_float4x4 WorldMatrix;
		XMStoreFloat4x4(&WorldMatrix, ObjectDesc->WorldMatrix);
		m_pTransformCom->Set_WorldMatrix(WorldMatrix);
		m_strComponentTag = ObjectDesc->strComponentTag;
		m_iGrassCnt = ObjectDesc->iGrassCnt;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	return S_OK;
}

_bool CObject::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	//if (!m_strComponentTag.compare(L"Prototype_Component_Model_Object_StripGrass"))
	//	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CObject::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONBLEND, this);
}

HRESULT CObject::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	_uint iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", (_uint)i, aiTextureType_DIFFUSE)))
			return E_FAIL;

		/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;

		m_pModelCom->Render((_uint)i);
	}

//#ifdef _DEBUG
//	if (!m_strComponentTag.compare(L"Prototype_Component_Model_Object_StripGrass"))
//		m_pColliderCom->Render();
//#endif

	return S_OK;
}

HRESULT CObject::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, m_strComponentTag,
		TEXT("Com_Model"), (CComponent**)&m_pModelCom)))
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

HRESULT CObject::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	return S_OK;
}

CObject* CObject::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CObject* pInstance = new CObject(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CObject"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CObject::Clone(void* pArg)
{
	CObject* pInstance = new CObject(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CObject"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CObject::Free()
{
	__super::Free();

	Safe_Release(m_pColliderCom);
}
