#include "Gear.h"

CGear::CGear(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CLandObject{ pDevice, pContext }
{
}

CGear::CGear(const CGear& rhs)
	: CLandObject{ rhs }
{
}

HRESULT CGear::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CGear::Initialize(void* pArg)
{
	GAMEOBJECT_DESC		GameObjectDesc{};

	GameObjectDesc.fSpeedPerSec = 10.f;
	GameObjectDesc.fRotationPerSec = XMConvertToRadians(90.0f);

	if (FAILED(__super::Initialize(&GameObjectDesc)))
		return E_FAIL;

	if (pArg != nullptr)
	{
		GEAR_DESC* GearDesc = (GEAR_DESC*)pArg;

		_float4x4 WorldMatrix;
		XMStoreFloat4x4(&WorldMatrix, GearDesc->WorldMatrix);
		m_pTransformCom->Set_WorldMatrix(WorldMatrix);
		m_iTextureIndex = GearDesc->iTextureIndex;
	}

	if (FAILED(Add_Components()))
		return E_FAIL;

	// load할때는 timedelta 0 save할때는 1
	m_pTransformCom->Turn(XMVectorSet(1.f, 0.f, 0.f, 0.f), 0.f);

	_float4 vPos = m_pTransformCom->Get_State_Float4(CTransform::STATE_POSITION);

	// load할때는 주석 걸어야함
	if (0 == m_iTextureIndex || 3 == m_iTextureIndex || 6 == m_iTextureIndex)
	{
		m_pTransformCom->Set_Scaled(1.f, 0.57f, 1.f);
		//vPos.z -= 0.025f;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	}
	else if (1 == m_iTextureIndex || 2 == m_iTextureIndex || 5 == m_iTextureIndex)
	{
		m_pTransformCom->Set_Scaled(0.51f, 1.f, 1.f);
		//vPos.x += 0.005f;
		m_pTransformCom->Set_State(CTransform::STATE_POSITION, vPos);
	}

	return S_OK;
}

_bool CGear::Tick(_float fTimeDelta)
{
	if (m_isDead)
		return OBJ_DEAD;
	//if (!m_strComponentTag.compare(L"Prototype_Component_Model_Object_StripGrass"))
	//	m_pColliderCom->Tick(m_pTransformCom->Get_WorldMatrix());

	return OBJ_NOEVENT;
}

void CGear::Late_Tick(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(CRenderer::RENDER_NONLIGHT, this);
}

HRESULT CGear::Render()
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

HRESULT CGear::Add_Components()
{
	/* For.Com_Shader */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Shader_VtxPosTex"),
		TEXT("Com_Shader"), (CComponent**)&m_pShaderCom)))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_Texture_Obstacle_Gear"),
		TEXT("Com_Texture"), (CComponent**)&m_pTextureCom)))
		return E_FAIL;

	/* For.Com_VIBuffer */
	if (FAILED(__super::Add_Component(LEVEL_STATIC, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), (CComponent**)&m_pVIBufferCom)))
		return E_FAIL;

	return S_OK;
}

HRESULT CGear::Bind_ShaderResources()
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

CGear* CGear::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CGear* pInstance = new CGear(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed To Created : CGear"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CGear::Clone(void* pArg)
{
	CGear* pInstance = new CGear(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed To Cloned : CGear"));

		Safe_Release(pInstance);
	}

	return pInstance;
}

void CGear::Free()
{
	__super::Free();

	Safe_Release(m_pShaderCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
}
