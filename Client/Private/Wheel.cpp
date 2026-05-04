#include "Wheel.h"
#include "Layer.h"

CWheel::CWheel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CLandObject{ pDevice, pContext }
{
}

CWheel::CWheel(const CWheel& rhs)
    : CLandObject{ rhs }
{
}

HRESULT CWheel::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CWheel::Initialize(void* pArg)
{
	if (pArg != nullptr)
	{
		LANDOBJECT_DESC* LandObjectDesc = (LANDOBJECT_DESC*)pArg;

		m_vPosition = LandObjectDesc->vPosition;
		m_vLook = LandObjectDesc->vLook;
		m_isDir = LandObjectDesc->isDir;
	}

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vPosition);


	if (false == m_isDir)
	{
		m_vSpinDir = XMVectorSet(0.f, 0.f, -1.f, 0.f);
		m_vForwardDir = XMVectorSet(1.f, 0.f, 0.f, 0.f);
	}
	else
	{
		m_vSpinDir = XMVectorSet(1.f, 0.f, 0.f, 0.f);
		m_vForwardDir = XMVectorSet(0.f, 0.f, -1.f, 0.f);
		m_pTransformCom->Look_At_Axis(m_vLook);
	}

	return S_OK;
}

_bool CWheel::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	_float4 vPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

	if (false == m_isDir)
	{
		if (WALL_RIGHT < vPos.x)
		{
			m_vSpinDir = XMVectorSet(0.f, 0.f, 1.f, 0.f);
			m_vForwardDir = XMVectorSet(-1.f, 0.f, 0.f, 0.f);
			m_pTransformCom->Look_At_Axis(-m_vLook);
		}
		else if (WALL_LEFT > vPos.x)
		{
			m_vSpinDir = XMVectorSet(0.f, 0.f, -1.f, 0.f);
			m_vForwardDir = XMVectorSet(1.f, 0.f, 0.f, 0.f);
			m_pTransformCom->Look_At_Axis(m_vLook);
		}
	}
	else
	{
		if (WALL_UP < vPos.z)
		{
			m_vSpinDir = XMVectorSet(-1.f, 0.f, 0.f, 0.f);
			m_vForwardDir = XMVectorSet(0.f, 0.f, -1.f, 0.f);
			m_pTransformCom->Look_At_Axis(-m_vLook);
		}
		else if (WALL_DOWN + 8.f > vPos.z)
		{
			m_vSpinDir = XMVectorSet(1.f, 0.f, 0.f, 0.f);
			m_vForwardDir = XMVectorSet(0.f, 0.f, 1.f, 0.f);
			m_pTransformCom->Look_At_Axis(m_vLook);
		}
	}

	m_pTransformCom->Turn(m_vSpinDir, fTimeDelta);
	m_pTransformCom->Go_Straight_Look(fTimeDelta, m_vForwardDir);

	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CWheel::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONBLEND, this);
}

HRESULT CWheel::Render()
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
#endif

	return S_OK;
}

HRESULT CWheel::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Model_Obstacle_Wheel"),
		TEXT("Com_Model"), (CComponent**)&m_pModelCom)))
		return E_FAIL;

	/* Com_Collider */
	CBounding_AABB::BOUNDING_AABB_DESC		ColliderDesc{};

	/* 로컬상의 정보를 셋팅한다. */
	ColliderDesc.vSize = _float3(0.7f, 1.f, 0.7f);
	ColliderDesc.vCenter = _float3(0.f, 0.f, 0.f);


	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Collider_AABB"),
		TEXT("Com_Collider"), (CComponent**)&m_pColliderCom, &ColliderDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CWheel::Bind_ShaderResources()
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

CWheel* CWheel::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CWheel* pInstance = new CWheel(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CWheel"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CWheel::Clone(void* pArg)
{
	CWheel* pInstance = new CWheel(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CWheel"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CWheel::Free()
{
	__super::Free();

	Safe_Release(m_pColliderCom);
}
