#include "Freezing.h"

CFreezing::CFreezing(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CLandObject{ pDevice, pContext }
{
}

CFreezing::CFreezing(const CFreezing& rhs)
    : CLandObject{ rhs }
{
}

HRESULT CFreezing::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CFreezing::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (pArg != nullptr)
	{
		FREEZING_DESC* FreezingDesc = (FREEZING_DESC*)pArg;

		m_pTransformCom->Set_State(CTransform::STATE_POSITION, FreezingDesc->vPosition);
		m_pTransformCom->Set_Scaled(FreezingDesc->fScale, FreezingDesc->fScale - 0.5f, FreezingDesc->fScale);
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_vColor = XMVectorSet(1.f, 1.f, 1.f, 1.f);
	m_fAlpha = 1.f;

	return S_OK;
}

_bool CFreezing::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;

	m_fLifeTime += fTimeDelta;
	if (1.5f < m_fLifeTime)
		m_isDead = true;

	return OBJ_NOEVENT;
}

void CFreezing::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_GLOW, this);
}

HRESULT CFreezing::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	_uint iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", (_uint)i, aiTextureType_DIFFUSE)))
			return E_FAIL;

		/* 이 함수 내부에서 호출되는 Apply함수 호출 이전에 쉐이더 전역에 던져야할 모든 데이ㅏ터를 다 던져야한다. */
		if (FAILED(m_pShaderCom->Begin(1)))
			return E_FAIL;

		m_pModelCom->Render((_uint)i);
	}

	return S_OK;
}

HRESULT CFreezing::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxModel"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Model */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Model_Freezing"),
		TEXT("Com_Model"), (CComponent**)&m_pModelCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CFreezing::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	//if (FAILED(m_pShaderCom->Bind_RawValue("g_vColor", &m_vColor, sizeof(_vector))))
	//	return E_FAIL;
	//if (FAILED(m_pShaderCom->Bind_RawValue("g_fAlpha", &m_fAlpha, sizeof(_float))))
	//	return E_FAIL;

	return S_OK;
}

CFreezing* CFreezing::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CFreezing* pInstance = new CFreezing(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CFreezing"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CFreezing::Clone(void* pArg)
{
	CFreezing* pInstance = new CFreezing(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CFreezing"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CFreezing::Free()
{
	__super::Free();

	Safe_Release(m_pColliderCom);
}
