#include "Box.h"
#include "Layer.h"

CBox::CBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CLandObject{ pDevice, pContext }
{
}

CBox::CBox(const CBox& rhs)
	: CLandObject{ rhs }
{
}

HRESULT CBox::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBox::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(&pArg)))
		return E_FAIL;

	if (pArg != nullptr)
	{
		BOX_DESC* BoxDesc = (BOX_DESC*)pArg;

		BoxDesc->fSpeedPerSec = 10.f;
		BoxDesc->fRotationPerSec = XMConvertToRadians(90.0f);

		_float4x4 WorldMatrix;
		XMStoreFloat4x4(&WorldMatrix, BoxDesc->WorldMatrix);
		m_pTransformCom->Set_WorldMatrix(WorldMatrix);
		m_strComponentTag = BoxDesc->strComponentTag;
		m_fSize = BoxDesc->fSize;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	return S_OK;
}

_bool CBox::Tick(_float fTimeDelta)
{
	if (m_isDead)
	{
		if (!m_strComponentTag.compare(L"Prototype_Component_Model_Obstacle_BrokeBox"))
		{
			CBox::BOX_DESC Box_Desc = {};
			Box_Desc.WorldMatrix = m_pTransformCom->Get_WorldMatrix();

			Box_Desc.strComponentTag = TEXT("Prototype_Component_Model_Obstacle_BrokenBox");

			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Box"), TEXT("Prototype_GameObject_Obstacle_Box"), &Box_Desc)))
			{
				MSG_BOX(TEXT("Failed to Add_Box : CBox"));
				return OBJ_NOEVENT;
			}

			return OBJ_DEAD;
		}
		else if (!m_strComponentTag.compare(L"Prototype_Component_Model_Obstacle_BrokenBox"))
		{
			CBox::BOX_DESC Box_Desc = {};
			Box_Desc.WorldMatrix = m_pTransformCom->Get_WorldMatrix();

			Box_Desc.strComponentTag = TEXT("Prototype_Component_Model_Obstacle_BrokenBox2");

			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Box"), TEXT("Prototype_GameObject_Obstacle_Box"), &Box_Desc)))
			{
				MSG_BOX(TEXT("Failed to Add_Box : CBox"));
				return OBJ_NOEVENT;
			}

			return OBJ_DEAD;
		}
		else if (!m_strComponentTag.compare(L"Prototype_Component_Model_Obstacle_BrokenBox2"))
		{
			CBox::BOX_DESC Box_Desc = {};
			Box_Desc.WorldMatrix = m_pTransformCom->Get_WorldMatrix();

			Box_Desc.strComponentTag = TEXT("Prototype_Component_Model_Obstacle_BrokenBox3");

			if (FAILED(m_pGameInstance->Add_Clone(g_eLevel, TEXT("Layer_Box"), TEXT("Prototype_GameObject_Obstacle_Box"), &Box_Desc)))
			{
				MSG_BOX(TEXT("Failed to Add_Box : CBox"));
				return OBJ_NOEVENT;
			}

			return OBJ_DEAD;
		}
		else if (!m_strComponentTag.compare(L"Prototype_Component_Model_Obstacle_BrokenBox3"))
			return OBJ_DEAD;
		else if (!m_strComponentTag.compare(L"Prototype_Component_Model_Obstacle_Barrel"))
		{
			CLayer* pBoxLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"));
			if (nullptr == pBoxLayer)
				return OBJ_NOEVENT;
			size_t iNumBox = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"))->Get_ListSize();

			for (size_t i = 0; i < iNumBox; i++)
			{
				CCollider* pCollider = dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(LEVEL_STAGE10, TEXT("Layer_Box"), TEXT("Com_Collider"), (_uint)i));
				if (nullptr != pCollider)
				{
					if (m_pColliderBarrelCom->Intersect(pCollider))
					{
						dynamic_cast<CBox*>(m_pGameInstance->Get_Object(LEVEL_STAGE10, TEXT("Layer_Box"), (_uint)i))->Set_Dead();
						return OBJ_DEAD;
					}
				}
			}
		}
		//{
			//CLayer* pBoxLayer = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"));
			//if (nullptr == pBoxLayer)
			//	return OBJ_NOEVENT;
			//size_t iNumBox = m_pGameInstance->Get_Layer(g_eLevel, TEXT("Layer_Box"))->Get_ListSize();

		//	for (size_t i = 0; i < iNumBox; i++)
		//	{
		//		CCollider* pCollider = dynamic_cast<CCollider*>(m_pGameInstance->Get_Component(LEVEL_STATIC, TEXT("Layer_Box"), TEXT("Com_Collider_Barrel"), i));
		//		if (nullptr == pCollider)
		//			return OBJ_NOEVENT;

		//		if (m_pColliderCom->Intersect(pCollider))
		//			return OBJ_DEAD;
		//	}
		//}
		else
			OBJ_NOEVENT;
	}

	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	if (!m_strComponentTag.compare(L"Prototype_Component_Model_Obstacle_Barrel"))
		m_pColliderBarrelCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CBox::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONBLEND, this);
}

HRESULT CBox::Render()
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

#ifdef _DEBUG
	m_pColliderCom->Render();
	if (!m_strComponentTag.compare(L"Prototype_Component_Model_Obstacle_Barrel"))
		m_pColliderBarrelCom->Render();
#endif

	return S_OK;
}

HRESULT CBox::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, m_strComponentTag,
		TEXT("Com_Model"), (CComponent**)&m_pModelCom)))
		return E_FAIL;

	/* Com_Collider */
	CBounding_AABB::BOUNDING_AABB_DESC		ColliderDesc{};

	/* 로컬상의 정보를 셋팅한다. */
	ColliderDesc.vSize = _float3(1.f, 1.f, 1.f);
	ColliderDesc.vCenter = _float3(0.f, ColliderDesc.vSize.y * 0.5f, 0.f);

	if (!m_strComponentTag.compare(L"Prototype_Component_Model_Obstacle_Barrel"))
	{
		if (FAILED(__super::Add_Component(LEVEL_STAGE10, TEXT("Prototype_Component_Collider_AABB"),
			TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
			return E_FAIL;
	}
	else
	{
		if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Collider_AABB"),
			TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
			return E_FAIL;
	}

	if (!m_strComponentTag.compare(L"Prototype_Component_Model_Obstacle_Barrel"))
	{
		/* Com_Collider_Barrel */
		CBounding_AABB::BOUNDING_AABB_DESC		ColliderBarrelDesc{};

		/* 로컬상의 정보를 셋팅한다. */
		ColliderBarrelDesc.vSize = _float3(2.f, 2.f, 2.f);
		ColliderBarrelDesc.vCenter = _float3(0.f, ColliderBarrelDesc.vSize.y * 0.5f, 0.f);


		if (FAILED(__super::Add_Component(LEVEL_STAGE10, TEXT("Prototype_Component_Collider_AABB"),
			TEXT("Com_Collider_Barrel"), (CComponent**)&m_pColliderBarrelCom, &ColliderBarrelDesc)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CBox::Bind_ShaderResources()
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

CBox* CBox::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CBox* pInstance = new CBox(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CBox"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CBox::Clone(void* pArg)
{
	CBox* pInstance = new CBox(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CBox"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CBox::Free()
{
	__super::Free();

	Safe_Release(m_pColliderCom);

	if (!m_strComponentTag.compare(L"Prototype_Component_Model_Obstacle_Barrel"))
		Safe_Release(m_pColliderBarrelCom);
}
