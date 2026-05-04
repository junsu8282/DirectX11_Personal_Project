#include "Particle_Fire.h"

CParticle_Fire::CParticle_Fire(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CParticle_Fire::CParticle_Fire(const CParticle_Fire& rhs)
	: CGameObject{ rhs }
{
}

HRESULT CParticle_Fire::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CParticle_Fire::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (nullptr != pArg)
	{
		PARTICLE_FIRE_DESC* pParticleFireDesc = (PARTICLE_FIRE_DESC*)pArg;

		m_vPosition = pParticleFireDesc->vPosition;
		m_iSelectNum = pParticleFireDesc->iSelectNum;
		m_fMaxFrame = pParticleFireDesc->fMaxFrame;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	m_pTransformCom->Set_State(CTransform::STATE_POSITION, m_vPosition);

	if (0 == m_iSelectNum)
		m_fMaxFrame = 16.f;
	else if (1 == m_iSelectNum)
		m_fMaxFrame = 17.f;
	else if (2 == m_iSelectNum)
		m_fMaxFrame = 12.f;
	else
		m_fMaxFrame = 12.f;

	return S_OK;
}

_bool CParticle_Fire::Tick(_float fTimeDelta)
{
	m_pVIBufferCom->Update(fTimeDelta);

	m_fFrame += 10.f * fTimeDelta;

	if (m_fFrame >= m_fMaxFrame)
		m_fFrame = 0.f;

	//Compute_ViewZ();

	return OBJ_NOEVENT;
}

void CParticle_Fire::Late_Tick(_float fTimeDelta)
{
	//SetUp_BillBoard();

	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_BLEND, this);
}

HRESULT CParticle_Fire::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(0)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Buffers()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CParticle_Fire::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxInstance_Point"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (0 == m_iSelectNum)
	{
		if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_Fire_1"),
			TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
			return E_FAIL;
	}
	else if (1 == m_iSelectNum)
	{
		if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_Fire_2"),
			TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
			return E_FAIL;
	}
	else if (2 == m_iSelectNum)
	{
		if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_Fire_3"),
			TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
			return E_FAIL;
	}
	else
	{
		if (FAILED(__super::Add_Component(g_eLevel, TEXT("Prototype_Component_Texture_Fire_4"),
			TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
			return E_FAIL;
	}

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Instance_Point"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CParticle_Fire::Bind_ShaderResources()
{
	if (nullptr == m_pShaderCom)
		return E_FAIL;

	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_WorldMatrix")))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_Matrix("g_ViewMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_VIEW))))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_ProjMatrix", &m_pGameInstance->Get_Transform_Float4x4(CPipeLine::D3DTS_PROJ))))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vCamPosition", &m_pGameInstance->Get_CamPosition_Float4(), sizeof(_float4))))
		return E_FAIL;

	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", (_uint)m_fFrame)))
		return E_FAIL;

	//if (FAILED(m_pGameInstance->Bind_RTShaderResource(m_pShaderCom, TEXT("Target_Depth"), "g_DepthTexture")))
	//	return E_FAIL;

	return S_OK;
}

void CParticle_Fire::SetUp_BillBoard()
{
	_matrix		ViewMatrix;

	m_pCameraTransformCom = dynamic_cast<const CTransform*>(m_pGameInstance->Get_Component(g_eLevel, TEXT("Layer_Camera"), g_strTransformTag));

	ViewMatrix = m_pCameraTransformCom->Get_WorldMatrix();


	m_pTransformCom->Set_State(CTransform::STATE_RIGHT, ViewMatrix.r[CTransform::STATE_RIGHT]);
	m_pTransformCom->Set_State(CTransform::STATE_UP, ViewMatrix.r[CTransform::STATE_UP]);
	//m_pTransformCom->Set_State(CTransform::STATE_LOOK, ViewMatrix.r[CTransform::STATE_LOOK]);
}

CParticle_Fire* CParticle_Fire::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CParticle_Fire* pInstance = new CParticle_Fire(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CParticle_Fire"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CParticle_Fire::Clone(void* pArg)
{
	CParticle_Fire* pInstance = new CParticle_Fire(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CParticle_Fire"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CParticle_Fire::Free()
{
	__super::Free();

	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pShaderCom);
}
